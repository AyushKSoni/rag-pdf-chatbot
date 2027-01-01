[1mdiff --git a/.gitignore b/.gitignore[m
[1mindex 5ad9b6e..e8b84c5 100644[m
[1m--- a/.gitignore[m
[1m+++ b/.gitignore[m
[36m@@ -2,11 +2,4 @@[m [mvenv/[m
 __pycache__/[m
 *.pyc[m
 uploads/[m
[31m-.env[m
[31m-*.env[m
[31m-faiss_index/[m
[31m-backend/faiss_index/[m
[31m-backend/.faiss_index_tmp/[m
[31m-tempCodeRunnerFile.py[m
[31m-.vscode/[m
[31m-*.log[m
\ No newline at end of file[m
[32m+[m[32m.env[m
\ No newline at end of file[m
[1mdiff --git a/README.md b/README.md[m
[1mindex 0ea0e81..c644b72 100644[m
[1m--- a/README.md[m
[1m+++ b/README.md[m
[36m@@ -1,105 +1,98 @@[m
[31m-# Local PDF RAG Chatbot[m
[31m-[m
[31m-A privacy-first Retrieval-Augmented Generation (RAG) web app and CLI that lets you upload any text-based PDF and ask grounded questions with **1-indexed page citations**—running 100% locally with **FastAPI**, **FAISS**, **HuggingFace embeddings**, and **Ollama**.[m
[31m-[m
[31m-## Key Features[m
[31m-- **Local & Private Inference:** Embeddings (`all-MiniLM-L6-v2`) and LLM answers run locally via Ollama—no external API keys or cloud uploads required.[m
[31m-- **Dynamic PDF Upload (`POST /upload`):** Upload new PDFs from the browser or API to atomically stage, validate (`%PDF` header + size limit), and swap the active FAISS index without corrupting the previous index.[m
[31m-- **Grounded Answers with Citations:** Prompts the LLM to answer strictly from retrieved context and displays expandable page-level excerpts (`Page N`) under each response.[m
[31m-- **Clean Architecture & Safety:** Thread-safe index swapping, FastAPI `lifespan` startup loading, Pydantic response schemas, non-blocking threadpool execution for sync embedding/LLM work, and XSS-safe DOM rendering (`textContent`).[m
[31m-- **Dual Interfaces:** Lightweight HTML/CSS/JS web client + interactive CLI (`python -m backend.chat_loop`).[m
[31m-[m
[31m-## Architecture[m
[31m-```text[m
[31m-PDF Upload / Local File[m
[31m-        │[m
[31m-        ▼[m
[31m-  pypdf Page Reader ──► RecursiveCharacterTextSplitter (1000 / 200 overlap)[m
[31m-        │[m
[31m-        ▼[m
[31m-HuggingFaceEmbeddings (all-MiniLM-L6-v2, normalized CPU vectors)[m
[31m-        │[m
[31m-        ▼[m
[31m-   FAISS Vector Store (staged atomic write -> backend/faiss_index/)[m
[31m-        │[m
[31m-        ▼[m
[31m-Top-K Retrieval ──► ChatPromptTemplate ──► Ollama LLM ──► Answer + Page Citations[m
[31m-```[m
[31m-[m
[31m-## Tech Stack[m
[31m-- **Backend:** Python, FastAPI, Uvicorn, Pydantic[m
[31m-- **RAG Pipeline:** `langchain-core`, `langchain-huggingface`, `langchain-ollama`, `langchain-text-splitters`, `langchain-community` (`0.4.2`, pinned for `FAISS`), `faiss-cpu`, `pypdf`, `sentence-transformers`[m
[31m-- **Frontend:** Vanilla HTML, CSS, JavaScript[m
[31m-[m
[31m-## Prerequisites[m
[31m-- Python 3.11+[m
[31m-- [Ollama](https://ollama.com/) installed and running locally[m
[31m-- Pull a local chat model (choose based on available RAM):[m
[31m-  ```bash[m
[31m-  ollama pull llama3        # default (best on 16 GB RAM)[m
[31m-  # Lighter alternatives for 8 GB RAM laptops:[m
[31m-  # ollama pull qwen2.5:3b[m
[31m-  # ollama pull phi3[m
[31m-  ```[m
[31m-[m
[31m-## Setup & Run (from project root)[m
[31m-[m
[31m-1. **Create & activate virtual environment**[m
[31m-   - Windows (Git Bash):[m
[31m-     ```bash[m
[31m-     python -m venv venv[m
[31m-     source venv/Scripts/activate[m
[31m-     ```[m
[31m-   - macOS / Linux:[m
[31m-     ```bash[m
[31m-     python3 -m venv venv[m
[31m-     source venv/bin/activate[m
[31m-     ```[m
[31m-[m
[31m-2. **Install dependencies**[m
[31m-   ```bash[m
[31m-   pip install -r requirements.txt[m
[31m-   ```[m
[31m-[m
[31m-3. **Start the FastAPI backend**[m
[31m-   ```bash[m
[31m-   uvicorn backend.main:app --reload[m
[31m-   ```[m
[31m-   Interactive API docs are available at `http://127.0.0.1:8000/docs`.[m
[31m-[m
[31m-4. **Serve the frontend** (in a second terminal)[m
[31m-   ```bash[m
[31m-   python -m http.server 5500 -d frontend[m
[31m-   ```[m
[31m-   Open `http://127.0.0.1:5500` in your browser, upload a PDF (or query a PDF already placed in `uploads/`), and chat.[m
[31m-[m
[31m-5. **Optional: Run the CLI loop**[m
[31m-   ```bash[m
[31m-   python -m backend.chat_loop[m
[31m-   ```[m
[31m-[m
[31m-## API Endpoints[m
[31m-[m
[31m-| Method | Endpoint | Description |[m
[31m-| :--- | :--- | :--- |[m
[31m-| `GET` | `/health` | Service status, active document metadata, and model config |[m
[31m-| `GET` | `/ask?query=...` | Retrieve top-K chunks and return grounded answer + page citations |[m
[31m-| `POST` | `/upload` | Upload a PDF (`multipart/form-data`, max 20 MB) and rebuild FAISS index |[m
[31m-[m
[31m-## Environment Variables[m
[31m-[m
[31m-| Variable | Default | Purpose |[m
[31m-| :--- | :--- | :--- |[m
[31m-| `OLLAMA_MODEL` | `llama3` | Local Ollama model name |[m
[31m-| `OLLAMA_BASE_URL` | `http://127.0.0.1:11434` | Ollama server URL |[m
[31m-| `EMBEDDING_MODEL` | `all-MiniLM-L6-v2` | Sentence-Transformers embedding model |[m
[31m-| `DEFAULT_PDF_NAME` | `sample_dental_clinic_menu_rates_timings.pdf` | Initial PDF loaded from `uploads/` if no index exists |[m
[31m-| `CHUNK_SIZE` / `CHUNK_OVERLAP` | `1000` / `200` | Text splitter settings |[m
[31m-| `TOP_K` | `3` | Number of chunks retrieved per query |[m
[31m-| `MAX_UPLOAD_MB` | `20` | Upload file size cap |[m
[31m-| `CORS_ORIGINS` | `localhost/127.0.0.1` ports `5500`, `3000`, `null` | Allowed frontend origins |[m
[31m-[m
[31m-## Troubleshooting[m
[31m-- **Ollama connection error:** Verify Ollama is running (`ollama list`) and the model matching `OLLAMA_MODEL` is downloaded.[m
[31m-- **"No extractable text found":** The PDF is likely scanned images. Run OCR before uploading.[m
[31m-- **Slow file sync / locks on Windows:** Avoid keeping `venv/` and `backend/faiss_index/` inside a synced OneDrive folder; move the repo to a plain path like `C:\dev\RAG-chat-bot`.[m
\ No newline at end of file[m
[32m+[m[32m# 📄 RAG Chatbot using LLaMA[m
[32m+[m
[32m+[m[32mA simple Retrieval-Augmented Generation (RAG) based chatbot that can answer questions from uploaded PDF documents using LLaMA and vector search.[m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## 🚀 Features[m
[32m+[m
[32m+[m[32m- Upload PDF documents[m
[32m+[m[32m- Ask questions in natural language[m
[32m+[m[32m- Context-aware answers from document content[m
[32m+[m[32m- Retrieval-Augmented Generation (RAG) pipeline[m
[32m+[m[32m- LLaMA-powered response generation[m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## 🧠 How It Works[m
[32m+[m
[32m+[m[32m1. **PDF Upload**[m[41m  [m
[32m+[m[32m   User uploads a PDF document.[m
[32m+[m
[32m+[m[32m2. **Text Processing**[m[41m  [m
[32m+[m[32m   Document is split into smaller chunks.[m
[32m+[m
[32m+[m[32m3. **Embedding Generation**[m[41m  [m
[32m+[m[32m   Each chunk is converted into vector embeddings.[m
[32m+[m
[32m+[m[32m4. **Vector Search (Retrieval)**[m[41m  [m
[32m+[m[32m   User query is matched with relevant chunks using similarity search.[m
[32m+[m
[32m+[m[32m5. **Answer Generation**[m[41m  [m
[32m+[m[32m   Retrieved context is passed to LLaMA to generate a final response.[m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## 🛠 Tech Stack[m
[32m+[m
[32m+[m[32m- Python[m
[32m+[m[32m- LLaMA (LLM)[m
[32m+[m[32m- FAISS / Pinecone (Vector Database)[m
[32m+[m[32m- NLP preprocessing[m
[32m+[m[32m- Backend: (Flask / FastAPI / Node.js - add yours here)[m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## 📸 Demo[m
[32m+[m
[32m+[m[32mAdd screenshots here:[m
[32m+[m
[32m+[m[32m- PDF upload interface[m[41m  [m
[32m+[m[32m- Question & answer output[m[41m  [m
[32m+[m[32m- Retrieval results (optional)[m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## 📌 Example Use Case[m
[32m+[m
[32m+[m[32m> Upload a research paper or notes and ask questions like:[m
[32m+[m[32m- "What is the main idea of this document?"[m
[32m+[m[32m- "Explain section 3"[m
[32m+[m[32m- "Summarize the conclusion"[m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## 🔄 Future Improvements[m
[32m+[m
[32m+[m[32m- Multi-document support[m[41m  [m
[32m+[m[32m- Better retrieval accuracy[m[41m  [m
[32m+[m[32m- Chat history memory[m[41m  [m
[32m+[m[32m- UI improvements[m[41m  [m
[32m+[m[32m- Faster inference optimization[m[41m  [m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## 📂 Project Structure (optional)[m
[32m+[m[32m/backend[m
[32m+[m[32m├── app.py[m
[32m+[m[32m├── rag_pipeline.py[m
[32m+[m[32m├── embeddings.py[m
[32m+[m[32m├── utils.py[m
[32m+[m
[32m+[m[32m/frontend[m
[32m+[m[32m├── index.html[m
[32m+[m[32m├── script.js[m
[32m+[m[32m├── style.css[m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## 👨‍💻 Author[m
[32m+[m
[32m+[m[32mAyush Kumar Soni[m[41m  [m
[32m+[m[32mGitHub: [AyushKSoni](https://github.com/AyushKSoni)[m
[32m+[m
[32m+[m[32m---[m
[32m+[m
[32m+[m[32m## ⭐ If you like this project[m
[32m+[m
[32m+[m[32mGive it a star ⭐ and feel free to fork or improve it![m
[1mdiff --git a/backend/chat_loop.py b/backend/chat_loop.py[m
[1mindex 23c32ff..b345bde 100644[m
[1m--- a/backend/chat_loop.py[m
[1m+++ b/backend/chat_loop.py[m
[36m@@ -1,47 +1,21 @@[m
[31m-from __future__ import annotations[m
 [m
[31m-from backend.pdf_loader import RAGService[m
[32m+[m[32mfrom pdf_loader import build_qa_chain[m
 [m
[32m+[m[32mqa_chain = build_qa_chain()[m
 [m
[31m-def main() -> None:[m
[31m-    rag = RAGService()[m
[31m-    status = rag.get_status()[m
[32m+[m[32mquery = ""[m
 [m
[31m-    if not status["index_ready"]:[m
[31m-        print([m
[31m-            "No PDF index found. Place a PDF in the 'uploads/' folder "[m
[31m-            "or upload one through the API (POST /upload), then try again."[m
[31m-        )[m
[31m-        return[m
[32m+[m[32mwhile query.lower() != "exit":[m
[32m+[m[32m    query = input("Enter your question related to the pdf: ")[m
 [m
[31m-    print(f"Active PDF: {status['active_document'] or 'Existing FAISS index'}")[m
[31m-    print(f"Model: {status['llm_model']} | Type 'exit' to quit.\n")[m
[32m+[m[32m    if query.lower() == "exit":[m
[32m+[m[32m        break[m
 [m
[31m-    while True:[m
[31m-        try:[m
[31m-            query = input("Ask about the PDF: ").strip()[m
[31m-        except (EOFError, KeyboardInterrupt):[m
[31m-            print("\nExiting.")[m
[31m-            break[m
[32m+[m[32m    response = qa_chain.invoke({"query" :query} )   # store result[m
 [m
[31m-        if not query:[m
[31m-            continue[m
[31m-        if query.lower() in {"exit", "quit"}:[m
[31m-            print("Exiting.")[m
[31m-            break[m
[32m+[m[32m    print("\nAnswer:\n", response)[m
[32m+[m[32m    print("\nSources")[m
[32m+[m[32m    for doc in response["source_documents"]:[m
[32m+[m[32m        print(f"page : {doc.metadata.get('page' , 'N/A')}")[m
 [m
[31m-        try:[m
[31m-            response = rag.ask(query)[m
[31m-        except Exception as exc:[m
[31m-            print(f"\nError: {exc}\nEnsure Ollama is running and the model is pulled.\n")[m
[31m-            continue[m
[31m-[m
[31m-        print(f"\nAnswer:\n{response['answer']}\n")[m
[31m-        print("Sources:")[m
[31m-        for src in response["sources"]:[m
[31m-            print(f"  - Page {src['page']} ({src['source']}): {src['snippet']}")[m
[31m-        print()[m
[31m-[m
[31m-[m
[31m-if __name__ == "__main__":[m
[31m-    main()[m
\ No newline at end of file[m
[32m+[m[32mprint("Exiting the program.")[m
\ No newline at end of file[m
[1mdiff --git a/backend/main.py b/backend/main.py[m
[1mindex f1efc0e..ee23666 100644[m
[1m--- a/backend/main.py[m
[1m+++ b/backend/main.py[m
[36m@@ -1,196 +1,57 @@[m
[31m-from __future__ import annotations[m
[31m-[m
[31m-import logging[m
[31m-import os[m
[31m-import re[m
[31m-from contextlib import asynccontextmanager[m
[31m-from pathlib import Path[m
[31m-from uuid import uuid4[m
[31m-from typing import Optional[m
[31m-from fastapi import FastAPI, File, HTTPException, Query, Request, UploadFile[m
[32m+[m[32mfrom fastapi import FastAPI[m
 from fastapi.middleware.cors import CORSMiddleware[m
[31m-from pydantic import BaseModel[m
[31m-from starlette.concurrency import run_in_threadpool[m
[31m-[m
[31m-from backend.pdf_loader import RAGService, UPLOADS_DIR[m
[31m-[m
[31m-logging.basicConfig([m
[31m-    level=logging.INFO,[m
[31m-    format="%(asctime)s | %(levelname)s | %(name)s | %(message)s",[m
[31m-)[m
[31m-logger = logging.getLogger(__name__)[m
[31m-[m
[31m-MAX_UPLOAD_MB = int(os.getenv("MAX_UPLOAD_MB", "20"))[m
[31m-MAX_UPLOAD_BYTES = MAX_UPLOAD_MB * 1024 * 1024[m
[31m-[m
[31m-DEFAULT_ORIGINS = ([m
[31m-    "http://127.0.0.1:5500,http://localhost:5500,"[m
[31m-    "http://127.0.0.1:3000,http://localhost:3000,null"[m
[31m-)[m
[31m-ALLOWED_ORIGINS = [[m
[31m-    origin.strip()[m
[31m-    for origin in os.getenv("CORS_ORIGINS", DEFAULT_ORIGINS).split(",")[m
[31m-    if origin.strip()[m
[31m-][m
[31m-[m
[31m-[m
[31m-class HealthResponse(BaseModel):[m
[31m-    status: str[m
[31m-    index_ready: bool[m
[31m-    active_document: Optional[str][m
[31m-    pages: Optional[int][m
[31m-    chunks: Optional[int][m
[31m-    embedding_model: str[m
[31m-    llm_model: str[m
[31m-[m
[31m-class SourceItem(BaseModel):[m
[31m-    source: str[m
[31m-    page: int[m
[31m-    snippet: str[m
[31m-[m
[31m-[m
[31m-class AskResponse(BaseModel):[m
[31m-    answer: str[m
[31m-    sources: list[SourceItem][m
[31m-[m
[32m+[m[32mfrom backend.pdf_loader import build_qa_chain[m
[32m+[m[32mapp = FastAPI()[m
 [m
[31m-class UploadResponse(BaseModel):[m
[31m-    message: str[m
[31m-    filename: str[m
[31m-    pages: int[m
[31m-    chunks: int[m
[31m-[m
[31m-[m
[31m-@asynccontextmanager[m
[31m-async def lifespan(app: FastAPI):[m
[31m-    app.state.rag = RAGService()[m
[31m-    yield[m
[31m-[m
[31m-[m
[31m-app = FastAPI([m
[31m-    title="Local PDF RAG Chatbot API",[m
[31m-    version="1.0.0",[m
[31m-    lifespan=lifespan,[m
[31m-)[m
 [m
 app.add_middleware([m
     CORSMiddleware,[m
[31m-    allow_origins=ALLOWED_ORIGINS,[m
[31m-    allow_credentials=False,[m
[31m-    allow_methods=["GET", "POST", "OPTIONS"],[m
[31m-    allow_headers=["Content-Type"],[m
[32m+[m[32m    allow_origins=["*"],[m[41m  [m
[32m+[m[32m    allow_credentials=True,[m
[32m+[m[32m    allow_methods=["*"],[m
[32m+[m[32m    allow_headers=["*"],[m
 )[m
 [m
[32m+[m[32m# Load RAG pipeline once (important)[m
[32m+[m[32mqa_chain = build_qa_chain()[m
 [m
[31m-def _get_rag(request: Request) -> RAGService:[m
[31m-    return request.app.state.rag[m
 [m
 [m
[31m-def _sanitize_filename(filename: str) -> str:[m
[31m-    base = Path(filename).name[m
[31m-    cleaned = re.sub(r"[^A-Za-z0-9._ -]", "_", base).strip()[m
[31m-    return cleaned or "uploaded.pdf"[m
 [m
 [m
[31m-@app.get("/")[m
[31m-def root() -> dict[str, str]:[m
[31m-    return {[m
[31m-        "name": "Local PDF RAG Chatbot API",[m
[31m-        "docs": "/docs",[m
[31m-        "health": "/health",[m
[31m-    }[m
 [m
 [m
[31m-@app.get("/health", response_model=HealthResponse)[m
[31m-def health(request: Request) -> HealthResponse:[m
[31m-    status = _get_rag(request).get_status()[m
[31m-    return HealthResponse(status="ok", **status)[m
 [m
[32m+[m[32m# @app.get("/")[m
[32m+[m[32m# def home():[m
[32m+[m[32m#     return {"message": "RAG PDF Chatbot API is running"}[m
 [m
[31m-@app.get("/ask", response_model=AskResponse)[m
[31m-def ask_question([m
[31m-    request: Request,[m
[31m-    query: str = Query(..., min_length=1, max_length=1000, description="Question about the active PDF"),[m
[31m-) -> AskResponse:[m
[31m-    clean_query = query.strip()[m
[31m-    if not clean_query:[m
[31m-        raise HTTPException(status_code=400, detail="Query cannot be empty.")[m
 [m
[31m-    rag = _get_rag(request)[m
[31m-    if not rag.is_ready:[m
[31m-        raise HTTPException([m
[31m-            status_code=400,[m
[31m-            detail="No PDF is indexed yet. Upload a PDF first.",[m
[31m-        )[m
[32m+[m[32m# @app.get("/ask")[m
[32m+[m[32m# def ask_question(query: str):[m
[32m+[m[32m#     response = qa_chain.invoke({"query": query})[m
[32m+[m[32m#     return {[m
[32m+[m[32m#         "answer": response["result"],[m
[32m+[m[32m#         "sources": [[m
[32m+[m[32m#             doc.metadata.get("source", "unknown")[m
[32m+[m[32m#             for doc in response["source_documents"][m
[32m+[m[32m#         ][m
[32m+[m[32m#     }[m
 [m
[32m+[m[32m@app.get("/ask")[m
[32m+[m[32masync def ask_question(query: str):  # Added 'async'[m
     try:[m
[31m-        result = rag.ask(clean_query)[m
[31m-        return AskResponse(**result)[m
[31m-    except ValueError as exc:[m
[31m-        raise HTTPException(status_code=400, detail=str(exc)) from exc[m
[31m-    except Exception as exc:[m
[31m-        logger.exception("Failed to answer query.")[m
[31m-        raise HTTPException([m
[31m-            status_code=500,[m
[31m-            detail="Failed to generate an answer. Make sure Ollama is running and the configured model is pulled.",[m
[31m-        ) from exc[m
[31m-[m
[31m-[m
[31m-@app.post("/upload", response_model=UploadResponse)[m
[31m-async def upload_pdf(request: Request, file: UploadFile = File(...)) -> UploadResponse:[m
[31m-    safe_name = _sanitize_filename(file.filename or "")[m
[31m-    if not safe_name.lower().endswith(".pdf"):[m
[31m-        raise HTTPException(status_code=400, detail="Only PDF files are supported.")[m
[31m-[m
[31m-    UPLOADS_DIR.mkdir(parents=True, exist_ok=True)[m
[31m-    tmp_path = UPLOADS_DIR / f"tmp_{uuid4().hex}.pdf"[m
[31m-    bytes_written = 0[m
[31m-    header = b""[m
[31m-[m
[31m-    try:[m
[31m-        with tmp_path.open("wb") as out:[m
[31m-            while True:[m
[31m-                chunk = await file.read(1024 * 1024)[m
[31m-                if not chunk:[m
[31m-                    break[m
[31m-                if not header:[m
[31m-                    header = chunk[:5][m
[31m-                    if not header.startswith(b"%PDF"):[m
[31m-                        raise HTTPException([m
[31m-                            status_code=400,[m
[31m-                            detail="The uploaded file does not appear to be a valid PDF.",[m
[31m-                        )[m
[31m-                bytes_written += len(chunk)[m
[31m-                if bytes_written > MAX_UPLOAD_BYTES:[m
[31m-                    raise HTTPException([m
[31m-                        status_code=413,[m
[31m-                        detail=f"PDF exceeds the {MAX_UPLOAD_MB} MB upload limit.",[m
[31m-                    )[m
[31m-                out.write(chunk)[m
[31m-[m
[31m-        if bytes_written == 0:[m
[31m-            raise HTTPException(status_code=400, detail="Uploaded file is empty.")[m
[31m-[m
[31m-        rag = _get_rag(request)[m
[31m-        meta = await run_in_threadpool(rag.index_pdf, tmp_path, safe_name)[m
[31m-[m
[31m-        return UploadResponse([m
[31m-            message=f"Indexed '{meta['filename']}' ({meta['pages']} pages, {meta['chunks']} chunks).",[m
[31m-            filename=meta["filename"],[m
[31m-            pages=meta["pages"],[m
[31m-            chunks=meta["chunks"],[m
[31m-        )[m
[31m-    except HTTPException:[m
[31m-        raise[m
[31m-    except ValueError as exc:[m
[31m-        raise HTTPException(status_code=400, detail=str(exc)) from exc[m
[31m-    except Exception as exc:[m
[31m-        logger.exception("Failed to index uploaded PDF.")[m
[31m-        raise HTTPException([m
[31m-            status_code=500,[m
[31m-            detail="Failed to process and index the uploaded PDF.",[m
[31m-        ) from exc[m
[31m-    finally:[m
[31m-        await file.close()[m
[31m-        if tmp_path.exists():[m
[31m-            tmp_path.unlink(missing_ok=True)[m
\ No newline at end of file[m
[32m+[m[32m        # Use 'await' and 'ainvoke' for async execution[m
[32m+[m[32m        response = await qa_chain.ainvoke({"query": query})[m[41m [m
[32m+[m[41m        [m
[32m+[m[32m        return {[m
[32m+[m[32m            "answer": response["result"],[m
[32m+[m[32m            "sources": [[m
[32m+[m[32m                doc.metadata.get("source", "unknown")[m[41m [m
[32m+[m[32m                for doc in response["source_documents"][m
[32m+[m[32m            ][m
[32m+[m[32m        }[m
[32m+[m[32m    except Exception as e:[m
[32m+[m[32m        # This will show you the ACTUAL error in the Swagger response[m
[32m+[m[32m        return {"error": str(e)}[m
[41m+    [m
\ No newline at end of file[m
[1mdiff --git a/backend/pdf-loader.py b/backend/pdf-loader.py[m
[1mnew file mode 100644[m
[1mindex 0000000..ed0cddc[m
[1m--- /dev/null[m
[1m+++ b/backend/pdf-loader.py[m
[36m@@ -0,0 +1,10 @@[m
[32m+[m[32m# print("Hello, World!")[m
[32m+[m[32m# from longchain_comunity.document_loaders import PyPDFLoader[m
[32m+[m
[32m+[m[32m# loader = PyPDFLoader("./uploads/DA_2026_Syllabus.pdf")[m
[32m+[m
[32m+[m
[32m+[m[32m# documents   = loader.load()[m
[32m+[m[32m# print(f"Loaded {len(documents)} pages")[m
[32m+[m
[32m+[m[32m# print(documents[0].page_content[:100])[m
\ No newline at end of file[m
[1mdiff --git a/backend/pdf_loader.py b/backend/pdf_loader.py[m
[1mindex 0b46558..3d9db23 100644[m
[1m--- a/backend/pdf_loader.py[m
[1m+++ b/backend/pdf_loader.py[m
[36m@@ -1,284 +1,110 @@[m
[31m-from __future__ import annotations[m
[31m-[m
[31m-import hashlib[m
[31m-import json[m
[31m-import logging[m
 import os[m
[31m-import shutil[m
[31m-import threading[m
[31m-from pathlib import Path[m
[31m-from typing import Any, Optional[m
 [m
[32m+[m[32mfrom langchain_community import embeddings[m
[32m+[m[32mfrom langchain_community.embeddings import HuggingFaceEmbeddings[m
 from langchain_community.vectorstores import FAISS[m
[31m-from langchain_core.documents import Document[m
[31m-from langchain_core.output_parsers import StrOutputParser[m
[31m-from langchain_core.prompts import ChatPromptTemplate[m
[31m-from langchain_huggingface import HuggingFaceEmbeddings[m
[31m-from langchain_ollama import ChatOllama[m
[31m-from langchain_text_splitters import RecursiveCharacterTextSplitter[m
[31m-from pypdf import PdfReader[m
[31m-[m
[31m-logger = logging.getLogger(__name__)[m
[31m-[m
[31m-BASE_DIR = Path(__file__).resolve().parent[m
[31m-UPLOADS_DIR = BASE_DIR.parent / "uploads"[m
[31m-INDEX_DIR = BASE_DIR / "faiss_index"[m
[31m-STAGING_DIR = BASE_DIR / ".faiss_index_tmp"[m
[31m-METADATA_FILE = "metadata.json"[m
[31m-[m
[31m-DEFAULT_PDF_NAME = os.getenv([m
[31m-    "DEFAULT_PDF_NAME",[m
[31m-    "sample_dental_clinic_menu_rates_timings.pdf",[m
[31m-)[m
[31m-EMBEDDING_MODEL = os.getenv("EMBEDDING_MODEL", "all-MiniLM-L6-v2")[m
[31m-OLLAMA_MODEL = os.getenv("OLLAMA_MODEL", "llama3.2:3b ")[m
[31m-OLLAMA_BASE_URL = os.getenv("OLLAMA_BASE_URL", "http://127.0.0.1:11434")[m
[31m-CHUNK_SIZE = int(os.getenv("CHUNK_SIZE", "1000"))[m
[31m-CHUNK_OVERLAP = int(os.getenv("CHUNK_OVERLAP", "200"))[m
[31m-TOP_K = int(os.getenv("TOP_K", "3"))[m
[31m-[m
[31m-SYSTEM_PROMPT = """You are a precise document assistant.[m
[31m-Answer the user's question using ONLY the provided context excerpts.[m
[31m-If the answer is not stated in the context, say clearly: "I couldn't find that information in the uploaded PDF."[m
[31m-Keep answers concise, accurate, and preserve exact numbers, prices, timings, and names."""[m
[31m-[m
[31m-PROMPT = ChatPromptTemplate.from_messages([m
[31m-    [[m
[31m-        ("system", SYSTEM_PROMPT),[m
[31m-        ("human", "Context:\n{context}\n\nQuestion: {question}"),[m
[31m-    ][m
[31m-)[m
[31m-[m
[31m-[m
[31m-def _compute_sha256(file_path: Path) -> str:[m
[31m-    digest = hashlib.sha256()[m
[31m-    with file_path.open("rb") as f:[m
[31m-        for chunk in iter(lambda: f.read(65536), b""):[m
[31m-            digest.update(chunk)[m
[31m-    return digest.hexdigest()[m
[31m-[m
[31m-[m
[31m-def _format_snippet(text: str, max_len: int = 180) -> str:[m
[31m-    cleaned = " ".join(text.split())[m
[31m-    if len(cleaned) <= max_len:[m
[31m-        return cleaned[m
[31m-    return cleaned[: max_len - 3].rstrip() + "..."[m
[31m-[m
[31m-[m
[31m-def _load_pdf_documents(pdf_path: Path, display_name: str) -> tuple[list[Document], int]:[m
[31m-    if not pdf_path.exists():[m
[31m-        raise FileNotFoundError(f"PDF not found: {pdf_path}")[m
[31m-[m
[31m-    reader = PdfReader(str(pdf_path))[m
[31m-    total_pages = len(reader.pages)[m
[31m-    documents: list[Document] = [][m
[31m-[m
[31m-    for page_num, page in enumerate(reader.pages, start=1):[m
[31m-        text = (page.extract_text() or "").strip()[m
[31m-        if not text:[m
[31m-            continue[m
[31m-        documents.append([m
[31m-            Document([m
[31m-                page_content=text,[m
[31m-                metadata={"source": display_name, "page": page_num},[m
[31m-            )[m
[31m-        )[m
[31m-[m
[31m-    if not documents:[m
[31m-        raise ValueError([m
[31m-            "No extractable text found in this PDF. Scanned image-only PDFs require OCR first."[m
[31m-        )[m
[31m-    return documents, total_pages[m
[31m-[m
[31m-[m
[31m-class RAGService:[m
[31m-    """Thread-safe local PDF RAG pipeline backed by FAISS, HuggingFace embeddings, and Ollama."""[m
[31m-[m
[31m-    def __init__(self) -> None:[m
[31m-        self._lock = threading.Lock()[m
[31m-        self._embeddings: Optional[HuggingFaceEmbeddings] = None[m
[31m-        self._vector_store: Optional[FAISS] = None[m
[31m-        self._active_meta: dict[str, Any] = {}[m
[31m-[m
[31m-        self._llm = ChatOllama([m
[31m-            model=OLLAMA_MODEL,[m
[31m-            base_url=OLLAMA_BASE_URL,[m
[31m-            temperature=0.1,[m
[31m-        )[m
[31m-        self._chain = PROMPT | self._llm | StrOutputParser()[m
[31m-        self._splitter = RecursiveCharacterTextSplitter([m
[31m-            chunk_size=CHUNK_SIZE,[m
[31m-            chunk_overlap=CHUNK_OVERLAP,[m
[31m-        )[m
[31m-[m
[31m-        UPLOADS_DIR.mkdir(parents=True, exist_ok=True)[m
[31m-        self._init_index()[m
[31m-[m
[31m-    def _get_embeddings(self) -> HuggingFaceEmbeddings:[m
[31m-        if self._embeddings is None:[m
[31m-            logger.info("Loading embedding model: %s", EMBEDDING_MODEL)[m
[31m-            self._embeddings = HuggingFaceEmbeddings([m
[31m-                model_name=EMBEDDING_MODEL,[m
[31m-                model_kwargs={"device": "cpu"},[m
[31m-                encode_kwargs={"normalize_embeddings": True},[m
[31m-            )[m
[31m-        return self._embeddings[m
[31m-[m
[31m-    def _find_default_pdf(self) -> Optional[Path]:[m
[31m-        preferred = UPLOADS_DIR / DEFAULT_PDF_NAME[m
[31m-        if preferred.exists():[m
[31m-            return preferred[m
[31m-        pdfs = sorted(UPLOADS_DIR.glob("*.pdf"))[m
[31m-        return pdfs[0] if pdfs else None[m
[31m-[m
[31m-    def _read_metadata(self, directory: Path) -> dict[str, Any]:[m
[31m-        meta_path = directory / METADATA_FILE[m
[31m-        if not meta_path.exists():[m
[31m-            return {}[m
[31m-        try:[m
[31m-            return json.loads(meta_path.read_text(encoding="utf-8"))[m
[31m-        except (OSError, json.JSONDecodeError):[m
[31m-            return {}[m
[31m-[m
[31m-    def _init_index(self) -> None:[m
[31m-        faiss_file = INDEX_DIR / "index.faiss"[m
[31m-        pkl_file = INDEX_DIR / "index.pkl"[m
[31m-[m
[31m-        if faiss_file.exists() and pkl_file.exists():[m
[31m-            meta = self._read_metadata(INDEX_DIR)[m
[31m-            saved_model = meta.get("embedding_model")[m
[31m-            if saved_model and saved_model != EMBEDDING_MODEL:[m
[31m-                logger.warning([m
[31m-                    "Saved index used '%s' but EMBEDDING_MODEL is '%s'. Rebuilding if PDF exists.",[m
[31m-                    saved_model,[m
[31m-                    EMBEDDING_MODEL,[m
[31m-                )[m
[31m-            else:[m
[31m-                logger.info("Loading existing FAISS index from %s", INDEX_DIR)[m
[31m-                self._vector_store = FAISS.load_local([m
[31m-                    str(INDEX_DIR),[m
[31m-                    self._get_embeddings(),[m
[31m-                    allow_dangerous_deserialization=True,[m
[31m-                )[m
[31m-                self._active_meta = meta[m
[31m-                return[m
[31m-[m
[31m-        default_pdf = self._find_default_pdf()[m
[31m-        if default_pdf is None:[m
[31m-            logger.warning([m
[31m-                "No existing FAISS index or PDF found in %s. Upload a PDF via POST /upload.",[m
[31m-                UPLOADS_DIR,[m
[31m-            )[m
[31m-            return[m
[31m-[m
[31m-        logger.info("Building initial FAISS index from %s", default_pdf.name)[m
[31m-        self.index_pdf(default_pdf, original_name=default_pdf.name)[m
[31m-[m
[31m-    @property[m
[31m-    def is_ready(self) -> bool:[m
[31m-        with self._lock:[m
[31m-            return self._vector_store is not None[m
[31m-[m
[31m-    def get_status(self) -> dict[str, Any]:[m
[31m-        with self._lock:[m
[31m-            return {[m
[31m-                "index_ready": self._vector_store is not None,[m
[31m-                "active_document": self._active_meta.get("filename"),[m
[31m-                "pages": self._active_meta.get("pages"),[m
[31m-                "chunks": self._active_meta.get("chunks"),[m
[31m-                "embedding_model": EMBEDDING_MODEL,[m
[31m-                "llm_model": OLLAMA_MODEL,[m
[31m-            }[m
[31m-[m
[31m-    def index_pdf([m
[31m-        self, pdf_path: Path, original_name: Optional[str] = None[m
[31m-    ) -> dict[str, Any]:[m
[31m-        display_name = original_name or pdf_path.name[m
[31m-        documents, total_pages = _load_pdf_documents(pdf_path, display_name)[m
[31m-        chunks = self._splitter.split_documents(documents)[m
[31m-        if not chunks:[m
[31m-            raise ValueError("PDF text could not be split into usable chunks.")[m
[31m-[m
[31m-        logger.info("Embedding %d chunks from '%s'...", len(chunks), display_name)[m
[31m-        embeddings = self._get_embeddings()[m
[31m-        new_store = FAISS.from_documents(chunks, embeddings)[m
[31m-[m
[31m-        metadata = {[m
[31m-            "filename": display_name,[m
[31m-            "sha256": _compute_sha256(pdf_path),[m
[31m-            "pages": total_pages,[m
[31m-            "chunks": len(chunks),[m
[31m-            "embedding_model": EMBEDDING_MODEL,[m
[31m-        }[m
[31m-[m
[31m-        # Stage the index first so a failed write never corrupts the active index.[m
[31m-        with self._lock:[m
[31m-            if STAGING_DIR.exists():[m
[31m-                shutil.rmtree(STAGING_DIR)[m
[31m-            try:[m
[31m-                new_store.save_local(str(STAGING_DIR))[m
[31m-                (STAGING_DIR / METADATA_FILE).write_text([m
[31m-                    json.dumps(metadata, indent=2),[m
[31m-                    encoding="utf-8",[m
[31m-                )[m
[31m-                if INDEX_DIR.exists():[m
[31m-                    shutil.rmtree(INDEX_DIR)[m
[31m-                shutil.move(str(STAGING_DIR), str(INDEX_DIR))[m
[31m-                self._vector_store = new_store[m
[31m-                self._active_meta = metadata[m
[31m-            finally:[m
[31m-                if STAGING_DIR.exists():[m
[31m-                    shutil.rmtree(STAGING_DIR, ignore_errors=True)[m
[31m-[m
[31m-        logger.info([m
[31m-            "Indexed '%s' (%d pages, %d chunks).",[m
[31m-            display_name,[m
[31m-            total_pages,[m
[31m-            len(chunks),[m
[31m-        )[m
[31m-        return metadata[m
[31m-[m
[31m-    def ask(self, question: str) -> dict[str, Any]:[m
[31m-        clean_question = question.strip()[m
[31m-        if not clean_question:[m
[31m-            raise ValueError("Question cannot be empty.")[m
[31m-[m
[31m-        with self._lock:[m
[31m-            store = self._vector_store[m
[31m-[m
[31m-        if store is None:[m
[31m-            raise RuntimeError("No PDF is indexed yet. Upload a PDF first.")[m
[31m-[m
[31m-        retrieved = store.similarity_search(clean_question, k=TOP_K)[m
[31m-        if not retrieved:[m
[31m-            return {[m
[31m-                "answer": "I couldn't find relevant sections in the uploaded PDF.",[m
[31m-                "sources": [],[m
[31m-            }[m
[31m-[m
[31m-        context_parts = [][m
[31m-        sources = [][m
[31m-        for doc in retrieved:[m
[31m-            source_name = doc.metadata.get("source", "document.pdf")[m
[31m-            page_num = int(doc.metadata.get("page", 1))[m
[31m-            context_parts.append([m
[31m-                f"[Source: {source_name}, Page {page_num}]\n{doc.page_content}"[m
[31m-            )[m
[31m-            sources.append([m
[31m-                {[m
[31m-                    "source": source_name,[m
[31m-                    "page": page_num,[m
[31m-                    "snippet": _format_snippet(doc.page_content),[m
[31m-                }[m
[31m-            )[m
[31m-[m
[31m-        answer = self._chain.invoke([m
[31m-            {[m
[31m-                "context": "\n\n---\n\n".join(context_parts),[m
[31m-                "question": clean_question,[m
[31m-            }[m
[32m+[m[32mfrom langchain_community.document_loaders import PyPDFLoader[m
[32m+[m[32mfrom langchain.text_splitter import RecursiveCharacterTextSplitter[m
[32m+[m[32mfrom langchain.chains import RetrievalQA[m
[32m+[m[32mfrom langchain_community.llms import Ollama[m
[32m+[m[32mfrom langchain.prompts import PromptTemplate[m
[32m+[m
[32m+[m
[32m+[m[32mdef build_qa_chain():[m
[32m+[m
[32m+[m[32m    # Load PDF[m
[32m+[m[32m    loader = PyPDFLoader("uploads/DA_2026_Syllabus.pdf")[m
[32m+[m[32m    documents = loader.load()[m
[32m+[m
[32m+[m[32m    print(f"Loaded {len(documents)} pages")[m
[32m+[m
[32m+[m[32m    # Split text[m
[32m+[m[32m    text_splitter = RecursiveCharacterTextSplitter([m
[32m+[m[32m        chunk_size=1000,[m
[32m+[m[32m        chunk_overlap=200[m
[32m+[m[32m    )[m
[32m+[m
[32m+[m[32m    chunks = text_splitter.split_documents(documents)[m
[32m+[m[32m    print(f"Chunks Created = {len(chunks)}")[m
[32m+[m
[32m+[m[32m    # Embeddings[m
[32m+[m[32m    embeddings = HuggingFaceEmbeddings([m
[32m+[m[32m        model_name="all-MiniLM-L6-v2"[m
[32m+[m[32m    )[m
[32m+[m
[32m+[m[32m    # Vector DB[m
[32m+[m[32m    # vectorStore = FAISS.from_documents(chunks, embeddings)[m
[32m+[m[32m    # print("Vector Store Created")[m
[32m+[m[32m    # retriever = vectorStore.as_retriever(search_kwargs={"k": 3})[m
[32m+[m
[32m+[m[32m    # vectorStore.save_local("faiss_index")[m
[32m+[m[32m    # import os[m
[32m+[m[32m    # if os.path.exists("faiss_index"):[m
[32m+[m[32m    #     print("Loading existing FAISS index...")[m
[32m+[m[32m    #     # Add the flag here:[m
[32m+[m[32m    #     vectorStore = FAISS.load_local([m
[32m+[m[32m    #         "faiss_index",[m[41m [m
[32m+[m[32m    #         embeddings,[m[41m [m
[32m+[m[32m    #         allow_dangerous_deserialization=True[m
[32m+[m[32m    #     )[m
[32m+[m[32m    # else:[m
[32m+[m[32m    #     print("Creating new FAISS index...")[m
[32m+[m[32m    #     vectorStore = FAISS.from_documents(chunks, embeddings)[m
[32m+[m[32m    #     vectorStore.save_local("faiss_index")[m
[32m+[m[41m    [m
[32m+[m[41m    [m
[32m+[m[41m    [m
[32m+[m[41m    [m
[32m+[m[32m    # Check if index exists[m
[32m+[m[32m    if os.path.exists("faiss_index"):[m
[32m+[m[32m        print("Loading existing FAISS index...")[m
[32m+[m[32m        vectorStore = FAISS.load_local([m
[32m+[m[32m            "faiss_index",[m
[32m+[m[32m            embeddings,[m
[32m+[m[32m            allow_dangerous_deserialization=True[m
         )[m
[31m-        return {[m
[31m-            "answer": answer.strip(),[m
[31m-            "sources": sources,[m
[31m-        }[m
\ No newline at end of file[m
[32m+[m[32m    else:[m
[32m+[m[32m        print("Creating new FAISS index...")[m
[32m+[m[32m        vectorStore = FAISS.from_documents(chunks, embeddings)[m
[32m+[m[32m        vectorStore.save_local("faiss_index")[m
[32m+[m
[32m+[m[32m    # NOW create retriever (after vectorStore is final)[m
[32m+[m[32m    retriever = vectorStore.as_retriever(search_kwargs={"k": 3})[m
[32m+[m[41m    [m
[32m+[m[32m    # LLM[m
[32m+[m[32m    llm = Ollama(model="llama3")[m
[32m+[m[41m    [m
[32m+[m[32m    # prompt template[m
[32m+[m[32m    prompt_template = """[m
[32m+[m[32m    You are a helpful assistant answering questions from a PDF document.[m
[32m+[m
[32m+[m[32m    Use only the provided context to answer.[m
[32m+[m
[32m+[m[32m    If the answer is not present in the context, say:[m
[32m+[m[32m    "I could not find that information in the PDF."[m
[32m+[m
[32m+[m[32m    Context:[m
[32m+[m[32m    {context}[m
[32m+[m
[32m+[m[32m    Question:[m
[32m+[m[32m    {question}[m
[32m+[m
[32m+[m[32m    Answer:[m
[32m+[m[32m    """[m
[32m+[m
[32m+[m[32m    PROMPT = PromptTemplate([m
[32m+[m[32m        template=prompt_template,[m
[32m+[m[32m        input_variables=["context", "question"][m
[32m+[m[32m    )[m
[32m+[m
[32m+[m[32m    # RAG chain[m
[32m+[m[32m    query_chain = RetrievalQA.from_chain_type([m
[32m+[m[32m        llm=llm,[m
[32m+[m[32m        retriever=retriever,[m
[32m+[m[32m        return_source_documents=True[m
[32m+[m[32m    #     chain_type_kwargs={[m
[32m+[m[32m    #     "prompt": prompt[m
[32m+[m[32m    # }[m
[32m+[m[32m    )[m
[32m+[m
[32m+[m[32m    return query_chain[m
\ No newline at end of file[m
[1mdiff --git a/backend/__init__.py b/backend/tempCodeRunnerFile.py[m
[1msimilarity index 100%[m
[1mrename from backend/__init__.py[m
[1mrename to backend/tempCodeRunnerFile.py[m
[1mdiff --git a/faiss_index/index.faiss b/faiss_index/index.faiss[m
[1mnew file mode 100644[m
[1mindex 0000000..b17f275[m
Binary files /dev/null and b/faiss_index/index.faiss differ
[1mdiff --git a/faiss_index/index.pkl b/faiss_index/index.pkl[m
[1mnew file mode 100644[m
[1mindex 0000000..b3b8366[m
Binary files /dev/null and b/faiss_index/index.pkl differ
[1mdiff --git a/frontend/index.html b/frontend/index.html[m
[1mindex 6f3b9c2..f9613e8 100644[m
[1m--- a/frontend/index.html[m
[1m+++ b/frontend/index.html[m
[36m@@ -3,51 +3,22 @@[m
   <head>[m
     <meta charset="UTF-8" />[m
     <meta name="viewport" content="width=device-width, initial-scale=1.0" />[m
[31m-    <title>Local PDF RAG Chatbot</title>[m
[32m+[m[32m    <title>Pdf ChatBot</title>[m
     <link rel="stylesheet" href="style.css" />[m
   </head>[m
   <body>[m
[31m-    <main class="app">[m
[31m-      <header class="header">[m
[31m-        <div>[m
[31m-          <h1>Chat with Your PDF</h1>[m
[31m-          <p class="subtitle">Local, privacy-first RAG using FAISS &amp; Ollama</p>[m
[31m-        </div>[m
[31m-        <span id="statusBadge" class="status-badge">Connecting...</span>[m
[31m-      </header>[m
[32m+[m[32m    <h2>Chat with Your Doc</h2>[m
 [m
[31m-      <section class="upload-bar" aria-label="Upload PDF document">[m
[31m-        <input[m
[31m-          type="file"[m
[31m-          id="pdfFile"[m
[31m-          accept=".pdf,application/pdf"[m
[31m-          aria-label="Choose a PDF file to index"[m
[31m-        />[m
[31m-        <button id="uploadBtn" type="button">Upload &amp; Index</button>[m
[31m-        <span id="uploadStatus" class="upload-status" role="status"></span>[m
[31m-      </section>[m
[31m-[m
[31m-      <section[m
[31m-        id="chatbox"[m
[31m-        class="chatbox"[m
[31m-        role="log"[m
[31m-        aria-live="polite"[m
[31m-        aria-label="Chat messages"[m
[31m-      ></section>[m
[31m-[m
[31m-      <form id="queryForm" class="input-area">[m
[31m-        <input[m
[31m-          type="text"[m
[31m-          id="query"[m
[31m-          placeholder="Ask a question about the indexed PDF..."[m
[31m-          aria-label="Ask a question about the PDF"[m
[31m-          autocomplete="off"[m
[31m-          maxlength="1000"[m
[31m-        />[m
[31m-        <button id="sendBtn" type="submit">Send</button>[m
[31m-      </form>[m
[31m-    </main>[m
[32m+[m[32m    <div id="chatbox"></div>[m
[32m+[m[32m    <div id="inputArea">[m
[32m+[m[32m      <input[m
[32m+[m[32m        type="text"[m
[32m+[m[32m        id="query"[m
[32m+[m[32m        placeholder="Ask a query..."[m
[32m+[m[32m      />[m
[32m+[m[32m      <button id="sendBtn" onclick="ask()">Send</button>[m
[32m+[m[32m    </div>[m
 [m
     <script src="script.js"></script>[m
   </body>[m
[31m-</html>[m
\ No newline at end of file[m
[32m+[m[32m</html>[m
[1mdiff --git a/frontend/script.js b/frontend/script.js[m
[1mindex b7c1b2a..9176ee7 100644[m
[1m--- a/frontend/script.js[m
[1m+++ b/frontend/script.js[m
[36m@@ -1,199 +1,34 @@[m
[31m-const API_BASE = "http://127.0.0.1:8000";[m
[31m-const MAX_FILE_BYTES = 20 * 1024 * 1024;[m
[31m-[m
[31m-const chatbox = document.getElementById("chatbox");[m
[31m-const queryForm = document.getElementById("queryForm");[m
[31m-const queryInput = document.getElementById("query");[m
[31m-const sendBtn = document.getElementById("sendBtn");[m
[31m-const pdfFileInput = document.getElementById("pdfFile");[m
[31m-const uploadBtn = document.getElementById("uploadBtn");[m
[31m-const uploadStatus = document.getElementById("uploadStatus");[m
[31m-const statusBadge = document.getElementById("statusBadge");[m
[31m-[m
[31m-let isBusy = false;[m
[31m-[m
[31m-function setBusy(busy) {[m
[31m-  isBusy = busy;[m
[31m-  sendBtn.disabled = busy;[m
[31m-  uploadBtn.disabled = busy;[m
[31m-  queryInput.disabled = busy;[m
[31m-}[m
[31m-[m
[31m-function appendMessage(role, label, text, sources = []) {[m
[31m-  const wrapper = document.createElement("div");[m
[31m-  wrapper.className = `msg ${role}`;[m
[31m-[m
[31m-  if (label) {[m
[31m-    const labelEl = document.createElement("div");[m
[31m-    labelEl.className = "msg-label";[m
[31m-    labelEl.textContent = label;[m
[31m-    wrapper.appendChild(labelEl);[m
[31m-  }[m
[31m-[m
[31m-  const bodyEl = document.createElement("div");[m
[31m-  bodyEl.className = "msg-text";[m
[31m-  bodyEl.textContent = text;[m
[31m-  wrapper.appendChild(bodyEl);[m
[31m-[m
[31m-  if (Array.isArray(sources) && sources.length > 0) {[m
[31m-    const details = document.createElement("details");[m
[31m-    details.className = "sources";[m
[31m-[m
[31m-    const summary = document.createElement("summary");[m
[31m-    const uniquePages = [...new Set(sources.map((s) => `p.${s.page}`))];[m
[31m-    summary.textContent = `Sources (${uniquePages.join(", ")})`;[m
[31m-    details.appendChild(summary);[m
[31m-[m
[31m-    const list = document.createElement("ul");[m
[31m-    for (const src of sources) {[m
[31m-      const li = document.createElement("li");[m
[31m-[m
[31m-      const pageTag = document.createElement("strong");[m
[31m-      pageTag.textContent = `Page ${src.page} (${src.source}): `;[m
[31m-      li.appendChild(pageTag);[m
[31m-[m
[31m-      li.appendChild(document.createTextNode(src.snippet));[m
[31m-      list.appendChild(li);[m
[31m-    }[m
[31m-[m
[31m-    details.appendChild(list);[m
[31m-    wrapper.appendChild(details);[m
[31m-  }[m
[31m-[m
[31m-  chatbox.appendChild(wrapper);[m
[31m-  chatbox.scrollTop = chatbox.scrollHeight;[m
[31m-  return wrapper;[m
[31m-}[m
[31m-[m
[31m-function setStatus(text, state = "neutral") {[m
[31m-  statusBadge.textContent = text;[m
[31m-  statusBadge.className = `status-badge ${state}`;[m
[31m-}[m
[31m-[m
[31m-async function refreshHealth() {[m
[31m-  try {[m
[31m-    const res = await fetch(`${API_BASE}/health`);[m
[31m-    if (!res.ok) throw new Error(`HTTP ${res.status}`);[m
[31m-    const data = await res.json();[m
[31m-[m
[31m-    if (data.index_ready) {[m
[31m-      const name = data.active_document || "Indexed PDF";[m
[31m-      setStatus(`${name} · ${data.llm_model}`, "ready");[m
[31m-    } else {[m
[31m-      setStatus("No PDF indexed", "warn");[m
[31m-    }[m
[31m-  } catch {[m
[31m-    setStatus("Backend offline", "error");[m
[31m-  }[m
[31m-}[m
[31m-[m
[31m-async function handleAsk(event) {[m
[31m-  event.preventDefault();[m
[31m-  if (isBusy) return;[m
[31m-[m
[31m-  const query = queryInput.value.trim();[m
[32m+[m[32masync function ask() {[m
[32m+[m[32m  let query = document.getElementById("query").value;[m
   if (!query) {[m
[31m-    queryInput.focus();[m
[32m+[m[32m    alert("Please enter a query");[m
     return;[m
   }[m
[31m-[m
[31m-  appendMessage("user", "You", query);[m
[31m-  queryInput.value = "";[m
[31m-  const pendingMsg = appendMessage("bot pending", "Bot", "Thinking...");[m
[31m-  setBusy(true);[m
[32m+[m[32m  let chatbox = document.getElementById("chatbox");[m
[32m+[m[32m  // Display user query[m
[32m+[m[32m  chatbox.innerHTML += `<div class="user-message">${query}</div>`;[m
 [m
   try {[m
[31m-    const url = `${API_BASE}/ask?query=${encodeURIComponent(query)}`;[m
[31m-    const res = await fetch(url);[m
[31m-    const data = await res.json().catch(() => ({}));[m
[31m-[m
[31m-    pendingMsg.remove();[m
[31m-[m
[31m-    if (!res.ok) {[m
[31m-      appendMessage([m
[31m-        "error",[m
[31m-        "Error",[m
[31m-        data.detail || `Request failed with status ${res.status}.`[m
[31m-      );[m
[31m-      return;[m
[31m-    }[m
[31m-[m
[31m-    appendMessage("bot", "Bot", data.answer || "No answer returned.", data.sources);[m
[31m-  } catch {[m
[31m-    pendingMsg.remove();[m
[31m-    appendMessage([m
[31m-      "error",[m
[31m-      "Error",[m
[31m-      "Could not reach the backend server. Ensure FastAPI is running on http://127.0.0.1:8000."[m
[32m+[m[32m    let res = await fetch([m
[32m+[m[32m      "http://127.0.0.1:8000/ask?query=" + encodeURIComponent(query),[m
     );[m
[31m-  } finally {[m
[31m-    setBusy(false);[m
[31m-    queryInput.focus();[m
[31m-  }[m
[31m-}[m
[31m-[m
[31m-async function handleUpload() {[m
[31m-  if (isBusy) return;[m
[31m-[m
[31m-  const file = pdfFileInput.files[0];[m
[31m-  if (!file) {[m
[31m-    uploadStatus.textContent = "Please choose a PDF file first.";[m
[31m-    uploadStatus.className = "upload-status warn";[m
[31m-    return;[m
[31m-  }[m
[32m+[m[32m    let data = await res.json();[m
 [m
[31m-  if (!file.name.toLowerCase().endsWith(".pdf")) {[m
[31m-    uploadStatus.textContent = "Only .pdf files are supported.";[m
[31m-    uploadStatus.className = "upload-status error-text";[m
[31m-    return;[m
[31m-  }[m
[31m-[m
[31m-  if (file.size > MAX_FILE_BYTES) {[m
[31m-    uploadStatus.textContent = "File exceeds the 20 MB limit.";[m
[31m-    uploadStatus.className = "upload-status error-text";[m
[31m-    return;[m
[31m-  }[m
[31m-[m
[31m-  const formData = new FormData();[m
[31m-  formData.append("file", file);[m
[31m-[m
[31m-  setBusy(true);[m
[31m-  uploadStatus.textContent = "Indexing PDF...";[m
[31m-  uploadStatus.className = "upload-status";[m
[31m-[m
[31m-  try {[m
[31m-    const res = await fetch(`${API_BASE}/upload`, {[m
[31m-      method: "POST",[m
[31m-      body: formData,[m
[31m-    });[m
[31m-    const data = await res.json().catch(() => ({}));[m
[31m-[m
[31m-    if (!res.ok) {[m
[31m-      uploadStatus.textContent = data.detail || `Upload failed (${res.status}).`;[m
[31m-      uploadStatus.className = "upload-status error-text";[m
[31m-      return;[m
[32m+[m[32m    if (data.answer) {[m
[32m+[m[32m      chatbox.innerHTML += `<div class="bot-message">${data.answer}</div>`;[m
[32m+[m[32m    } else {z[m
[32m+[m[32m      chatbox.innerHTML += `<div class="bot-message">Sorry, I couldn't find an answer. ${data.error}</div>`;[m
     }[m
[31m-[m
[31m-    uploadStatus.textContent = data.message || "PDF indexed successfully.";[m
[31m-    uploadStatus.className = "upload-status ok";[m
[31m-    pdfFileInput.value = "";[m
[31m-    appendMessage("system", "System", data.message);[m
[31m-    await refreshHealth();[m
[31m-  } catch {[m
[31m-    uploadStatus.textContent = "Upload failed — backend unreachable.";[m
[31m-    uploadStatus.className = "upload-status error-text";[m
[31m-  } finally {[m
[31m-    setBusy(false);[m
[32m+[m[32m  } catch (err) {[m
[32m+[m[32m    console.error(err);[m
[32m+[m[32m    chatbox.innerHTML += `<div class="bot-message">An Server error occurred while fetching the answer.</div>`;[m
   }[m
[32m+[m[32m  chatbox.scrollTop = chatbox.scrollHeight;[m
[32m+[m[32m  document.getElementById("query").value = "";[m
 }[m
 [m
[31m-queryForm.addEventListener("submit", handleAsk);[m
[31m-uploadBtn.addEventListener("click", handleUpload);[m
[31m-document.addEventListener("DOMContentLoaded", async () => {[m
[31m-  appendMessage([m
[31m-    "system",[m
[31m-    "Ready",[m
[31m-    "Upload a PDF above (or ask about your preloaded PDF) to get grounded answers with page citations."[m
[31m-  );[m
[31m-  await refreshHealth();[m
[31m-});[m
\ No newline at end of file[m
[32m+[m[32mdocument.getElementById("query").addEventListener("keypress", function (e) {[m
[32m+[m[32m  if (e.key === "Enter") {[m
[32m+[m[32m    ask();[m
[32m+[m[32m  }[m
[32m+[m[32m});[m
[1mdiff --git a/frontend/style.css b/frontend/style.css[m
[1mindex 7e49ed8..5d84787 100644[m
[1m--- a/frontend/style.css[m
[1m+++ b/frontend/style.css[m
[36m@@ -1,231 +1,53 @@[m
[31m-* {[m
[31m-  box-sizing: border-box;[m
[31m-}[m
[31m-[m
 body {[m
[31m-  margin: 0;[m
[31m-  font-family: system-ui, -apple-system, "Segoe UI", Roboto, sans-serif;[m
[31m-  background: #0f172a;[m
[31m-  color: #f8fafc;[m
[31m-  min-height: 100vh;[m
[31m-  display: flex;[m
[31m-  justify-content: center;[m
[31m-  padding: 20px 12px;[m
[31m-}[m
[31m-[m
[31m-.app {[m
[31m-  width: 100%;[m
[31m-  max-width: 780px;[m
[31m-  display: flex;[m
[31m-  flex-direction: column;[m
[31m-  gap: 12px;[m
[31m-}[m
[31m-[m
[31m-.header {[m
[31m-  display: flex;[m
[31m-  align-items: center;[m
[31m-  justify-content: space-between;[m
[31m-  flex-wrap: wrap;[m
[31m-  gap: 8px;[m
[31m-}[m
[31m-[m
[31m-.header h1 {[m
[31m-  margin: 0;[m
[31m-  font-size: 1.4rem;[m
[31m-}[m
[31m-[m
[31m-.subtitle {[m
[31m-  margin: 2px 0 0;[m
[31m-  font-size: 0.85rem;[m
[31m-  color: #94a3b8;[m
[31m-}[m
[31m-[m
[31m-.status-badge {[m
[31m-  font-size: 0.78rem;[m
[31m-  padding: 5px 10px;[m
[31m-  border-radius: 999px;[m
[31m-  background: #1e293b;[m
[31m-  border: 1px solid #334155;[m
[31m-  color: #cbd5e1;[m
[31m-}[m
[31m-[m
[31m-.status-badge.ready {[m
[31m-  border-color: #16a34a;[m
[31m-  color: #86efac;[m
[31m-}[m
[31m-[m
[31m-.status-badge.warn {[m
[31m-  border-color: #ca8a04;[m
[31m-  color: #fde047;[m
[31m-}[m
[31m-[m
[31m-.status-badge.error {[m
[31m-  border-color: #dc2626;[m
[31m-  color: #fca5a5;[m
[31m-}[m
[31m-[m
[31m-.upload-bar {[m
[31m-  display: flex;[m
[31m-  flex-wrap: wrap;[m
[31m-  align-items: center;[m
[31m-  gap: 10px;[m
[31m-  padding: 10px 12px;[m
[31m-  background: #1e293b;[m
[31m-  border: 1px solid #334155;[m
[31m-  border-radius: 10px;[m
[31m-}[m
[31m-[m
[31m-.upload-bar input[type="file"] {[m
[31m-  color: #cbd5e1;[m
[31m-  font-size: 0.85rem;[m
[31m-  max-width: 100%;[m
[31m-}[m
[31m-[m
[31m-.upload-status {[m
[31m-  font-size: 0.82rem;[m
[31m-  color: #94a3b8;[m
[31m-}[m
[31m-[m
[31m-.upload-status.ok {[m
[31m-  color: #86efac;[m
[31m-}[m
[31m-[m
[31m-.upload-status.warn {[m
[31m-  color: #fde047;[m
[32m+[m[32m    font-family: Arial;[m
[32m+[m[32m    background: #0f172a;[m
[32m+[m[32m    color: white;[m
[32m+[m[32m    display: flex;[m
[32m+[m[32m    flex-direction: column;[m
[32m+[m[32m    align-items: center;[m
 }[m
 [m
[31m-.upload-status.error-text {[m
[31m-  color: #fca5a5;[m
[32m+[m[32mh2 {[m
[32m+[m[32m    margin-top: 20px;[m
 }[m
 [m
[31m-.chatbox {[m
[31m-  height: 58vh;[m
[31m-  min-height: 360px;[m
[31m-  padding: 14px;[m
[31m-  overflow-y: auto;[m
[31m-  background: #1e293b;[m
[31m-  border: 1px solid #334155;[m
[31m-  border-radius: 10px;[m
[31m-  display: flex;[m
[31m-  flex-direction: column;[m
[31m-  gap: 10px;[m
[32m+[m[32m#chatbox {[m
[32m+[m[32m    width: 60%;[m
[32m+[m[32m    height: 400px;[m
[32m+[m[32m    border: 1px solid #334155;[m
[32m+[m[32m    padding: 10px;[m
[32m+[m[32m    overflow-y: auto;[m
[32m+[m[32m    background: #1e293b;[m
[32m+[m[32m    border-radius: 10px;[m
 }[m
 [m
 .msg {[m
[31m-  max-width: 85%;[m
[31m-  padding: 10px 12px;[m
[31m-  border-radius: 10px;[m
[31m-  line-height: 1.45;[m
[31m-  font-size: 0.94rem;[m
[31m-}[m
[31m-[m
[31m-.msg-label {[m
[31m-  font-size: 0.72rem;[m
[31m-  font-weight: 700;[m
[31m-  text-transform: uppercase;[m
[31m-  letter-spacing: 0.04em;[m
[31m-  margin-bottom: 4px;[m
[31m-  opacity: 0.8;[m
[31m-}[m
[31m-[m
[31m-.msg-text {[m
[31m-  white-space: pre-wrap;[m
[31m-  overflow-wrap: anywhere;[m
[31m-}[m
[31m-[m
[31m-.msg.user {[m
[31m-  align-self: flex-end;[m
[31m-  background: #0c4a6e;[m
[31m-  border: 1px solid #0284c7;[m
[31m-  color: #e0f2fe;[m
[31m-}[m
[31m-[m
[31m-.msg.bot {[m
[31m-  align-self: flex-start;[m
[31m-  background: #0f172a;[m
[31m-  border: 1px solid #334155;[m
[31m-  color: #dcfce7;[m
[31m-}[m
[31m-[m
[31m-.msg.bot.pending {[m
[31m-  opacity: 0.75;[m
[31m-  font-style: italic;[m
[32m+[m[32m    margin: 10px 0;[m
 }[m
 [m
[31m-.msg.system {[m
[31m-  align-self: center;[m
[31m-  max-width: 95%;[m
[31m-  background: transparent;[m
[31m-  border: 1px dashed #475569;[m
[31m-  color: #cbd5e1;[m
[31m-  font-size: 0.85rem;[m
[32m+[m[32m.user {[m
[32m+[m[32m    color: #38bdf8;[m
 }[m
 [m
[31m-.msg.error {[m
[31m-  align-self: flex-start;[m
[31m-  background: #450a0a;[m
[31m-  border: 1px solid #b91c1c;[m
[31m-  color: #fecaca;[m
[32m+[m[32m.bot {[m
[32m+[m[32m    color: #22c55e;[m
 }[m
 [m
[31m-.sources {[m
[31m-  margin-top: 8px;[m
[31m-  padding-top: 6px;[m
[31m-  border-top: 1px solid #334155;[m
[31m-  font-size: 0.8rem;[m
[31m-  color: #94a3b8;[m
[32m+[m[32m#inputArea {[m
[32m+[m[32m    margin-top: 10px;[m
 }[m
 [m
[31m-.sources summary {[m
[31m-  cursor: pointer;[m
[31m-  color: #38bdf8;[m
[31m-  user-select: none;[m
[31m-}[m
[31m-[m
[31m-.sources ul {[m
[31m-  margin: 6px 0 0;[m
[31m-  padding-left: 18px;[m
[31m-  display: flex;[m
[31m-  flex-direction: column;[m
[31m-  gap: 4px;[m
[31m-}[m
[31m-[m
[31m-.input-area {[m
[31m-  display: flex;[m
[31m-  gap: 8px;[m
[31m-}[m
[31m-[m
[31m-.input-area input {[m
[31m-  flex: 1;[m
[31m-  padding: 11px 12px;[m
[31m-  border-radius: 8px;[m
[31m-  border: 1px solid #334155;[m
[31m-  background: #1e293b;[m
[31m-  color: #f8fafc;[m
[31m-  font-size: 0.95rem;[m
[31m-}[m
[31m-[m
[31m-.input-area input:focus {[m
[31m-  outline: 2px solid #38bdf8;[m
[31m-  outline-offset: 1px;[m
[32m+[m[32minput {[m
[32m+[m[32m    width: 300px;[m
[32m+[m[32m    padding: 10px;[m
[32m+[m[32m    border-radius: 5px;[m
[32m+[m[32m    border: none;[m
 }[m
 [m
 button {[m
[31m-  padding: 10px 16px;[m
[31m-  background: #38bdf8;[m
[31m-  color: #0f172a;[m
[31m-  font-weight: 600;[m
[31m-  border: none;[m
[31m-  border-radius: 8px;[m
[31m-  cursor: pointer;[m
[31m-  transition: opacity 0.15s ease;[m
[31m-}[m
[31m-[m
[31m-button:hover:not(:disabled) {[m
[31m-  opacity: 0.9;[m
[31m-}[m
[31m-[m
[31m-button:disabled {[m
[31m-  opacity: 0.5;[m
[31m-  cursor: not-allowed;[m
[32m+[m[32m    padding: 10px;[m
[32m+[m[32m    background: #38bdf8;[m
[32m+[m[32m    border: none;[m
[32m+[m[32m    border-radius: 5px;[m
[32m+[m[32m    cursor: pointer;[m
 }[m
\ No newline at end of file[m
[1mdiff --git a/requirements.txt b/requirements.txt[m
[1mdeleted file mode 100644[m
[1mindex 83d4222..0000000[m
[1m--- a/requirements.txt[m
[1m+++ /dev/null[m
[36m@@ -1,11 +0,0 @@[m
[31m-fastapi[m
[31m-uvicorn[standard][m
[31m-python-multipart[m
[31m-langchain-core[m
[31m-langchain-huggingface[m
[31m-langchain-ollama[m
[31m-langchain-text-splitters[m
[31m-langchain-community==0.4.2[m
[31m-faiss-cpu[m
[31m-pypdf[m
[31m-sentence-transformers[m
\ No newline at end of file[m
