# Local PDF RAG Chatbot

A privacy-first Retrieval-Augmented Generation (RAG) web app and CLI that lets you upload any text-based PDF and ask grounded questions with **1-indexed page citations**—running 100% locally with **FastAPI**, **FAISS**, **HuggingFace embeddings**, and **Ollama**.

## Key Features
- **Local & Private Inference:** Embeddings (`all-MiniLM-L6-v2`) and LLM answers run locally via Ollama—no external API keys or cloud uploads required.
- **Dynamic PDF Upload (`POST /upload`):** Upload new PDFs from the browser or API to atomically stage, validate (`%PDF` header + size limit), and swap the active FAISS index without corrupting the previous index.
- **Grounded Answers with Citations:** Prompts the LLM to answer strictly from retrieved context and displays expandable page-level excerpts (`Page N`) under each response.
- **Clean Architecture & Safety:** Thread-safe index swapping, FastAPI `lifespan` startup loading, Pydantic response schemas, non-blocking threadpool execution for sync embedding/LLM work, and XSS-safe DOM rendering (`textContent`).
- **Dual Interfaces:** Lightweight HTML/CSS/JS web client + interactive CLI (`python -m backend.chat_loop`).

## Architecture
```text
PDF Upload / Local File
        │
        ▼
  pypdf Page Reader ──► RecursiveCharacterTextSplitter (1000 / 200 overlap)
        │
        ▼
HuggingFaceEmbeddings (all-MiniLM-L6-v2, normalized CPU vectors)
        │
        ▼
   FAISS Vector Store (staged atomic write -> backend/faiss_index/)
        │
        ▼
Top-K Retrieval ──► ChatPromptTemplate ──► Ollama LLM ──► Answer + Page Citations
```

## Tech Stack
- **Backend:** Python, FastAPI, Uvicorn, Pydantic
- **RAG Pipeline:** `langchain-core`, `langchain-huggingface`, `langchain-ollama`, `langchain-text-splitters`, `langchain-community` (`0.4.2`, pinned for `FAISS`), `faiss-cpu`, `pypdf`, `sentence-transformers`
- **Frontend:** Vanilla HTML, CSS, JavaScript

## Prerequisites
- Python 3.11+
- [Ollama](https://ollama.com/) installed and running locally
- Pull a local chat model (choose based on available RAM):
  ```bash
  ollama pull llama3        # default (best on 16 GB RAM)
  # Lighter alternatives for 8 GB RAM laptops:
  # ollama pull qwen2.5:3b
  # ollama pull phi3
  ```

## Setup & Run (from project root)

1. **Create & activate virtual environment**
   - Windows (Git Bash):
     ```bash
     python -m venv venv
     source venv/Scripts/activate
     ```
   - macOS / Linux:
     ```bash
     python3 -m venv venv
     source venv/bin/activate
     ```

2. **Install dependencies**
   ```bash
   pip install -r requirements.txt
   ```

3. **Start the FastAPI backend**
   ```bash
   uvicorn backend.main:app --reload
   ```
   Interactive API docs are available at `http://127.0.0.1:8000/docs`.

4. **Serve the frontend** (in a second terminal)
   ```bash
   python -m http.server 5500 -d frontend
   ```
   Open `http://127.0.0.1:5500` in your browser, upload a PDF (or query a PDF already placed in `uploads/`), and chat.

5. **Optional: Run the CLI loop**
   ```bash
   python -m backend.chat_loop
   ```

## API Endpoints

| Method | Endpoint | Description |
| :--- | :--- | :--- |
| `GET` | `/health` | Service status, active document metadata, and model config |
| `GET` | `/ask?query=...` | Retrieve top-K chunks and return grounded answer + page citations |
| `POST` | `/upload` | Upload a PDF (`multipart/form-data`, max 20 MB) and rebuild FAISS index |

## Environment Variables

| Variable | Default | Purpose |
| :--- | :--- | :--- |
| `OLLAMA_MODEL` | `llama3` | Local Ollama model name |
| `OLLAMA_BASE_URL` | `http://127.0.0.1:11434` | Ollama server URL |
| `EMBEDDING_MODEL` | `all-MiniLM-L6-v2` | Sentence-Transformers embedding model |
| `DEFAULT_PDF_NAME` | `sample_dental_clinic_menu_rates_timings.pdf` | Initial PDF loaded from `uploads/` if no index exists |
| `CHUNK_SIZE` / `CHUNK_OVERLAP` | `1000` / `200` | Text splitter settings |
| `TOP_K` | `3` | Number of chunks retrieved per query |
| `MAX_UPLOAD_MB` | `20` | Upload file size cap |
| `CORS_ORIGINS` | `localhost/127.0.0.1` ports `5500`, `3000`, `null` | Allowed frontend origins |

## Troubleshooting
- **Ollama connection error:** Verify Ollama is running (`ollama list`) and the model matching `OLLAMA_MODEL` is downloaded.
- **"No extractable text found":** The PDF is likely scanned images. Run OCR before uploading.
- **Slow file sync / locks on Windows:** Avoid keeping `venv/` and `backend/faiss_index/` inside a synced OneDrive folder; move the repo to a plain path like `C:\dev\RAG-chat-bot`.