from __future__ import annotations

import logging
import os
import re
from contextlib import asynccontextmanager
from pathlib import Path
from uuid import uuid4
from typing import Optional
from fastapi import FastAPI, File, HTTPException, Query, Request, UploadFile
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
from starlette.concurrency import run_in_threadpool

from backend.pdf_loader import RAGService, UPLOADS_DIR

logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s | %(levelname)s | %(name)s | %(message)s",
)
logger = logging.getLogger(__name__)

MAX_UPLOAD_MB = int(os.getenv("MAX_UPLOAD_MB", "20"))
MAX_UPLOAD_BYTES = MAX_UPLOAD_MB * 1024 * 1024

DEFAULT_ORIGINS = (
    "http://127.0.0.1:5500,http://localhost:5500,"
    "http://127.0.0.1:3000,http://localhost:3000,null"
)
ALLOWED_ORIGINS = [
    origin.strip()
    for origin in os.getenv("CORS_ORIGINS", DEFAULT_ORIGINS).split(",")
    if origin.strip()
]


class HealthResponse(BaseModel):
    status: str
    index_ready: bool
    active_document: Optional[str]
    pages: Optional[int]
    chunks: Optional[int]
    embedding_model: str
    llm_model: str

class SourceItem(BaseModel):
    source: str
    page: int
    snippet: str


class AskResponse(BaseModel):
    answer: str
    sources: list[SourceItem]


class UploadResponse(BaseModel):
    message: str
    filename: str
    pages: int
    chunks: int


@asynccontextmanager
async def lifespan(app: FastAPI):
    app.state.rag = RAGService()
    yield


app = FastAPI(
    title="Local PDF RAG Chatbot API",
    version="1.0.0",
    lifespan=lifespan,
)

app.add_middleware(
    CORSMiddleware,
    allow_origins=ALLOWED_ORIGINS,
    allow_credentials=False,
    allow_methods=["GET", "POST", "OPTIONS"],
    allow_headers=["Content-Type"],
)


def _get_rag(request: Request) -> RAGService:
    return request.app.state.rag


def _sanitize_filename(filename: str) -> str:
    base = Path(filename).name
    cleaned = re.sub(r"[^A-Za-z0-9._ -]", "_", base).strip()
    return cleaned or "uploaded.pdf"


@app.get("/")
def root() -> dict[str, str]:
    return {
        "name": "Local PDF RAG Chatbot API",
        "docs": "/docs",
        "health": "/health",
    }


@app.get("/health", response_model=HealthResponse)
def health(request: Request) -> HealthResponse:
    status = _get_rag(request).get_status()
    return HealthResponse(status="ok", **status)


@app.get("/ask", response_model=AskResponse)
def ask_question(
    request: Request,
    query: str = Query(..., min_length=1, max_length=1000, description="Question about the active PDF"),
) -> AskResponse:
    clean_query = query.strip()
    if not clean_query:
        raise HTTPException(status_code=400, detail="Query cannot be empty.")

    rag = _get_rag(request)
    if not rag.is_ready:
        raise HTTPException(
            status_code=400,
            detail="No PDF is indexed yet. Upload a PDF first.",
        )

    try:
        result = rag.ask(clean_query)
        return AskResponse(**result)
    except ValueError as exc:
        raise HTTPException(status_code=400, detail=str(exc)) from exc
    except Exception as exc:
        logger.exception("Failed to answer query.")
        raise HTTPException(
            status_code=500,
            detail="Failed to generate an answer. Make sure Ollama is running and the configured model is pulled.",
        ) from exc


@app.post("/upload", response_model=UploadResponse)
async def upload_pdf(request: Request, file: UploadFile = File(...)) -> UploadResponse:
    safe_name = _sanitize_filename(file.filename or "")
    if not safe_name.lower().endswith(".pdf"):
        raise HTTPException(status_code=400, detail="Only PDF files are supported.")

    UPLOADS_DIR.mkdir(parents=True, exist_ok=True)
    tmp_path = UPLOADS_DIR / f"tmp_{uuid4().hex}.pdf"
    bytes_written = 0
    header = b""

    try:
        with tmp_path.open("wb") as out:
            while True:
                chunk = await file.read(1024 * 1024)
                if not chunk:
                    break
                if not header:
                    header = chunk[:5]
                    if not header.startswith(b"%PDF"):
                        raise HTTPException(
                            status_code=400,
                            detail="The uploaded file does not appear to be a valid PDF.",
                        )
                bytes_written += len(chunk)
                if bytes_written > MAX_UPLOAD_BYTES:
                    raise HTTPException(
                        status_code=413,
                        detail=f"PDF exceeds the {MAX_UPLOAD_MB} MB upload limit.",
                    )
                out.write(chunk)

        if bytes_written == 0:
            raise HTTPException(status_code=400, detail="Uploaded file is empty.")

        rag = _get_rag(request)
        meta = await run_in_threadpool(rag.index_pdf, tmp_path, safe_name)

        return UploadResponse(
            message=f"Indexed '{meta['filename']}' ({meta['pages']} pages, {meta['chunks']} chunks).",
            filename=meta["filename"],
            pages=meta["pages"],
            chunks=meta["chunks"],
        )
    except HTTPException:
        raise
    except ValueError as exc:
        raise HTTPException(status_code=400, detail=str(exc)) from exc
    except Exception as exc:
        logger.exception("Failed to index uploaded PDF.")
        raise HTTPException(
            status_code=500,
            detail="Failed to process and index the uploaded PDF.",
        ) from exc
    finally:
        await file.close()
        if tmp_path.exists():
            tmp_path.unlink(missing_ok=True)