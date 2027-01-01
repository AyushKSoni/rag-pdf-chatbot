const API_BASE = "http://127.0.0.1:8000";
const MAX_FILE_BYTES = 20 * 1024 * 1024;

const chatbox = document.getElementById("chatbox");
const queryForm = document.getElementById("queryForm");
const queryInput = document.getElementById("query");
const sendBtn = document.getElementById("sendBtn");
const pdfFileInput = document.getElementById("pdfFile");
const uploadBtn = document.getElementById("uploadBtn");
const uploadStatus = document.getElementById("uploadStatus");
const statusBadge = document.getElementById("statusBadge");

let isBusy = false;

function setBusy(busy) {
  isBusy = busy;
  sendBtn.disabled = busy;
  uploadBtn.disabled = busy;
  queryInput.disabled = busy;
}

function appendMessage(role, label, text, sources = []) {
  const wrapper = document.createElement("div");
  wrapper.className = `msg ${role}`;

  if (label) {
    const labelEl = document.createElement("div");
    labelEl.className = "msg-label";
    labelEl.textContent = label;
    wrapper.appendChild(labelEl);
  }

  const bodyEl = document.createElement("div");
  bodyEl.className = "msg-text";
  bodyEl.textContent = text;
  wrapper.appendChild(bodyEl);

  if (Array.isArray(sources) && sources.length > 0) {
    const details = document.createElement("details");
    details.className = "sources";

    const summary = document.createElement("summary");
    const uniquePages = [...new Set(sources.map((s) => `p.${s.page}`))];
    summary.textContent = `Sources (${uniquePages.join(", ")})`;
    details.appendChild(summary);

    const list = document.createElement("ul");
    for (const src of sources) {
      const li = document.createElement("li");

      const pageTag = document.createElement("strong");
      pageTag.textContent = `Page ${src.page} (${src.source}): `;
      li.appendChild(pageTag);

      li.appendChild(document.createTextNode(src.snippet));
      list.appendChild(li);
    }

    details.appendChild(list);
    wrapper.appendChild(details);
  }

  chatbox.appendChild(wrapper);
  chatbox.scrollTop = chatbox.scrollHeight;
  return wrapper;
}

function setStatus(text, state = "neutral") {
  statusBadge.textContent = text;
  statusBadge.className = `status-badge ${state}`;
}

async function refreshHealth() {
  try {
    const res = await fetch(`${API_BASE}/health`);
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    const data = await res.json();

    if (data.index_ready) {
      const name = data.active_document || "Indexed PDF";
      setStatus(`${name} · ${data.llm_model}`, "ready");
    } else {
      setStatus("No PDF indexed", "warn");
    }
  } catch {
    setStatus("Backend offline", "error");
  }
}

async function handleAsk(event) {
  event.preventDefault();
  if (isBusy) return;

  const query = queryInput.value.trim();
  if (!query) {
    queryInput.focus();
    return;
  }

  appendMessage("user", "You", query);
  queryInput.value = "";
  const pendingMsg = appendMessage("bot pending", "Bot", "Thinking...");
  setBusy(true);

  try {
    const url = `${API_BASE}/ask?query=${encodeURIComponent(query)}`;
    const res = await fetch(url);
    const data = await res.json().catch(() => ({}));

    pendingMsg.remove();

    if (!res.ok) {
      appendMessage(
        "error",
        "Error",
        data.detail || `Request failed with status ${res.status}.`
      );
      return;
    }

    appendMessage("bot", "Bot", data.answer || "No answer returned.", data.sources);
  } catch {
    pendingMsg.remove();
    appendMessage(
      "error",
      "Error",
      "Could not reach the backend server. Ensure FastAPI is running on http://127.0.0.1:8000."
    );
  } finally {
    setBusy(false);
    queryInput.focus();
  }
}

async function handleUpload() {
  if (isBusy) return;

  const file = pdfFileInput.files[0];
  if (!file) {
    uploadStatus.textContent = "Please choose a PDF file first.";
    uploadStatus.className = "upload-status warn";
    return;
  }

  if (!file.name.toLowerCase().endsWith(".pdf")) {
    uploadStatus.textContent = "Only .pdf files are supported.";
    uploadStatus.className = "upload-status error-text";
    return;
  }

  if (file.size > MAX_FILE_BYTES) {
    uploadStatus.textContent = "File exceeds the 20 MB limit.";
    uploadStatus.className = "upload-status error-text";
    return;
  }

  const formData = new FormData();
  formData.append("file", file);

  setBusy(true);
  uploadStatus.textContent = "Indexing PDF...";
  uploadStatus.className = "upload-status";

  try {
    const res = await fetch(`${API_BASE}/upload`, {
      method: "POST",
      body: formData,
    });
    const data = await res.json().catch(() => ({}));

    if (!res.ok) {
      uploadStatus.textContent = data.detail || `Upload failed (${res.status}).`;
      uploadStatus.className = "upload-status error-text";
      return;
    }

    uploadStatus.textContent = data.message || "PDF indexed successfully.";
    uploadStatus.className = "upload-status ok";
    pdfFileInput.value = "";
    appendMessage("system", "System", data.message);
    await refreshHealth();
  } catch {
    uploadStatus.textContent = "Upload failed — backend unreachable.";
    uploadStatus.className = "upload-status error-text";
  } finally {
    setBusy(false);
  }
}

queryForm.addEventListener("submit", handleAsk);
uploadBtn.addEventListener("click", handleUpload);
document.addEventListener("DOMContentLoaded", async () => {
  appendMessage(
    "system",
    "Ready",
    "Upload a PDF above (or ask about your preloaded PDF) to get grounded answers with page citations."
  );
  await refreshHealth();
});