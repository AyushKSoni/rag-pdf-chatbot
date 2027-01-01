from __future__ import annotations

import hashlib
import json
import logging
import os
import shutil
import threading
from pathlib import Path
from typing import Any, Optional

from langchain_community.vectorstores import FAISS
from langchain_core.documents import Document
from langchain_core.output_parsers import StrOutputParser
from langchain_core.prompts import ChatPromptTemplate
from langchain_huggingface import HuggingFaceEmbeddings
from langchain_ollama import ChatOllama
from langchain_text_splitters import RecursiveCharacterTextSplitter
from pypdf import PdfReader

logger = logging.getLogger(__name__)

BASE_DIR = Path(__file__).resolve().parent
UPLOADS_DIR = BASE_DIR.parent / "uploads"
INDEX_DIR = BASE_DIR / "faiss_index"
STAGING_DIR = BASE_DIR / ".faiss_index_tmp"
METADATA_FILE = "metadata.json"

DEFAULT_PDF_NAME = os.getenv(
    "DEFAULT_PDF_NAME",
    "sample_dental_clinic_menu_rates_timings.pdf",
)
EMBEDDING_MODEL = os.getenv("EMBEDDING_MODEL", "all-MiniLM-L6-v2")
OLLAMA_MODEL = os.getenv("OLLAMA_MODEL", "llama3.2:3b ")
OLLAMA_BASE_URL = os.getenv("OLLAMA_BASE_URL", "http://127.0.0.1:11434")
CHUNK_SIZE = int(os.getenv("CHUNK_SIZE", "1000"))
CHUNK_OVERLAP = int(os.getenv("CHUNK_OVERLAP", "200"))
TOP_K = int(os.getenv("TOP_K", "3"))

SYSTEM_PROMPT = """You are a precise document assistant.
Answer the user's question using ONLY the provided context excerpts.
If the answer is not stated in the context, say clearly: "I couldn't find that information in the uploaded PDF."
Keep answers concise, accurate, and preserve exact numbers, prices, timings, and names."""

PROMPT = ChatPromptTemplate.from_messages(
    [
        ("system", SYSTEM_PROMPT),
        ("human", "Context:\n{context}\n\nQuestion: {question}"),
    ]
)


def _compute_sha256(file_path: Path) -> str:
    digest = hashlib.sha256()
    with file_path.open("rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            digest.update(chunk)
    return digest.hexdigest()


def _format_snippet(text: str, max_len: int = 180) -> str:
    cleaned = " ".join(text.split())
    if len(cleaned) <= max_len:
        return cleaned
    return cleaned[: max_len - 3].rstrip() + "..."


def _load_pdf_documents(pdf_path: Path, display_name: str) -> tuple[list[Document], int]:
    if not pdf_path.exists():
        raise FileNotFoundError(f"PDF not found: {pdf_path}")

    reader = PdfReader(str(pdf_path))
    total_pages = len(reader.pages)
    documents: list[Document] = []

    for page_num, page in enumerate(reader.pages, start=1):
        text = (page.extract_text() or "").strip()
        if not text:
            continue
        documents.append(
            Document(
                page_content=text,
                metadata={"source": display_name, "page": page_num},
            )
        )

    if not documents:
        raise ValueError(
            "No extractable text found in this PDF. Scanned image-only PDFs require OCR first."
        )
    return documents, total_pages


class RAGService:
    """Thread-safe local PDF RAG pipeline backed by FAISS, HuggingFace embeddings, and Ollama."""

    def __init__(self) -> None:
        self._lock = threading.Lock()
        self._embeddings: Optional[HuggingFaceEmbeddings] = None
        self._vector_store: Optional[FAISS] = None
        self._active_meta: dict[str, Any] = {}

        self._llm = ChatOllama(
            model=OLLAMA_MODEL,
            base_url=OLLAMA_BASE_URL,
            temperature=0.1,
        )
        self._chain = PROMPT | self._llm | StrOutputParser()
        self._splitter = RecursiveCharacterTextSplitter(
            chunk_size=CHUNK_SIZE,
            chunk_overlap=CHUNK_OVERLAP,
        )

        UPLOADS_DIR.mkdir(parents=True, exist_ok=True)
        self._init_index()

    def _get_embeddings(self) -> HuggingFaceEmbeddings:
        if self._embeddings is None:
            logger.info("Loading embedding model: %s", EMBEDDING_MODEL)
            self._embeddings = HuggingFaceEmbeddings(
                model_name=EMBEDDING_MODEL,
                model_kwargs={"device": "cpu"},
                encode_kwargs={"normalize_embeddings": True},
            )
        return self._embeddings

    def _find_default_pdf(self) -> Optional[Path]:
        preferred = UPLOADS_DIR / DEFAULT_PDF_NAME
        if preferred.exists():
            return preferred
        pdfs = sorted(UPLOADS_DIR.glob("*.pdf"))
        return pdfs[0] if pdfs else None

    def _read_metadata(self, directory: Path) -> dict[str, Any]:
        meta_path = directory / METADATA_FILE
        if not meta_path.exists():
            return {}
        try:
            return json.loads(meta_path.read_text(encoding="utf-8"))
        except (OSError, json.JSONDecodeError):
            return {}

    def _init_index(self) -> None:
        faiss_file = INDEX_DIR / "index.faiss"
        pkl_file = INDEX_DIR / "index.pkl"

        if faiss_file.exists() and pkl_file.exists():
            meta = self._read_metadata(INDEX_DIR)
            saved_model = meta.get("embedding_model")
            if saved_model and saved_model != EMBEDDING_MODEL:
                logger.warning(
                    "Saved index used '%s' but EMBEDDING_MODEL is '%s'. Rebuilding if PDF exists.",
                    saved_model,
                    EMBEDDING_MODEL,
                )
            else:
                logger.info("Loading existing FAISS index from %s", INDEX_DIR)
                self._vector_store = FAISS.load_local(
                    str(INDEX_DIR),
                    self._get_embeddings(),
                    allow_dangerous_deserialization=True,
                )
                self._active_meta = meta
                return

        default_pdf = self._find_default_pdf()
        if default_pdf is None:
            logger.warning(
                "No existing FAISS index or PDF found in %s. Upload a PDF via POST /upload.",
                UPLOADS_DIR,
            )
            return

        logger.info("Building initial FAISS index from %s", default_pdf.name)
        self.index_pdf(default_pdf, original_name=default_pdf.name)

    @property
    def is_ready(self) -> bool:
        with self._lock:
            return self._vector_store is not None

    def get_status(self) -> dict[str, Any]:
        with self._lock:
            return {
                "index_ready": self._vector_store is not None,
                "active_document": self._active_meta.get("filename"),
                "pages": self._active_meta.get("pages"),
                "chunks": self._active_meta.get("chunks"),
                "embedding_model": EMBEDDING_MODEL,
                "llm_model": OLLAMA_MODEL,
            }

    def index_pdf(
        self, pdf_path: Path, original_name: Optional[str] = None
    ) -> dict[str, Any]:
        display_name = original_name or pdf_path.name
        documents, total_pages = _load_pdf_documents(pdf_path, display_name)
        chunks = self._splitter.split_documents(documents)
        if not chunks:
            raise ValueError("PDF text could not be split into usable chunks.")

        logger.info("Embedding %d chunks from '%s'...", len(chunks), display_name)
        embeddings = self._get_embeddings()
        new_store = FAISS.from_documents(chunks, embeddings)

        metadata = {
            "filename": display_name,
            "sha256": _compute_sha256(pdf_path),
            "pages": total_pages,
            "chunks": len(chunks),
            "embedding_model": EMBEDDING_MODEL,
        }

        # Stage the index first so a failed write never corrupts the active index.
        with self._lock:
            if STAGING_DIR.exists():
                shutil.rmtree(STAGING_DIR)
            try:
                new_store.save_local(str(STAGING_DIR))
                (STAGING_DIR / METADATA_FILE).write_text(
                    json.dumps(metadata, indent=2),
                    encoding="utf-8",
                )
                if INDEX_DIR.exists():
                    shutil.rmtree(INDEX_DIR)
                shutil.move(str(STAGING_DIR), str(INDEX_DIR))
                self._vector_store = new_store
                self._active_meta = metadata
            finally:
                if STAGING_DIR.exists():
                    shutil.rmtree(STAGING_DIR, ignore_errors=True)

        logger.info(
            "Indexed '%s' (%d pages, %d chunks).",
            display_name,
            total_pages,
            len(chunks),
        )
        return metadata

    def ask(self, question: str) -> dict[str, Any]:
        clean_question = question.strip()
        if not clean_question:
            raise ValueError("Question cannot be empty.")

        with self._lock:
            store = self._vector_store

        if store is None:
            raise RuntimeError("No PDF is indexed yet. Upload a PDF first.")

        retrieved = store.similarity_search(clean_question, k=TOP_K)
        if not retrieved:
            return {
                "answer": "I couldn't find relevant sections in the uploaded PDF.",
                "sources": [],
            }

        context_parts = []
        sources = []
        for doc in retrieved:
            source_name = doc.metadata.get("source", "document.pdf")
            page_num = int(doc.metadata.get("page", 1))
            context_parts.append(
                f"[Source: {source_name}, Page {page_num}]\n{doc.page_content}"
            )
            sources.append(
                {
                    "source": source_name,
                    "page": page_num,
                    "snippet": _format_snippet(doc.page_content),
                }
            )

        answer = self._chain.invoke(
            {
                "context": "\n\n---\n\n".join(context_parts),
                "question": clean_question,
            }
        )
        return {
            "answer": answer.strip(),
            "sources": sources,
        }