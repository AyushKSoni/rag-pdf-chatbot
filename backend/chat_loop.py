from __future__ import annotations

from backend.pdf_loader import RAGService


def main() -> None:
    rag = RAGService()
    status = rag.get_status()

    if not status["index_ready"]:
        print(
            "No PDF index found. Place a PDF in the 'uploads/' folder "
            "or upload one through the API (POST /upload), then try again."
        )
        return

    print(f"Active PDF: {status['active_document'] or 'Existing FAISS index'}")
    print(f"Model: {status['llm_model']} | Type 'exit' to quit.\n")

    while True:
        try:
            query = input("Ask about the PDF: ").strip()
        except (EOFError, KeyboardInterrupt):
            print("\nExiting.")
            break

        if not query:
            continue
        if query.lower() in {"exit", "quit"}:
            print("Exiting.")
            break

        try:
            response = rag.ask(query)
        except Exception as exc:
            print(f"\nError: {exc}\nEnsure Ollama is running and the model is pulled.\n")
            continue

        print(f"\nAnswer:\n{response['answer']}\n")
        print("Sources:")
        for src in response["sources"]:
            print(f"  - Page {src['page']} ({src['source']}): {src['snippet']}")
        print()


if __name__ == "__main__":
    main()