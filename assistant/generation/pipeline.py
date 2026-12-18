"""RAG-пайплайн: один поиск + одна генерация на запрос."""
from __future__ import annotations

import time
from dataclasses import dataclass, field
from typing import Any

from assistant.config import Settings
from assistant.generation.llm import generate
from assistant.generation.prompts import build_prompt
from assistant.ingestion.indexer import build_or_load_index
from assistant.metrics import count_tokens
from assistant.retrieval.retriever import search


@dataclass
class Answer:
    text: str
    sources: list[str]
    docs: list[Any] = field(default_factory=list)
    metrics: dict[str, Any] = field(default_factory=dict)


def answer(
    question: str,
    settings: Settings | None = None,
    vector_store: Any | None = None,
) -> Answer:
    settings = settings or Settings.from_env()

    t0 = time.perf_counter()
    vs = vector_store if vector_store is not None else build_or_load_index(settings)
    t1 = time.perf_counter()

    docs = search(vs, question, settings.top_k)
    t2 = time.perf_counter()

    context = "\n\n---\n\n".join(d.page_content for d in docs)
    prompt = build_prompt(context, question)

    result = generate(settings, prompt)
    text = result.text
    t3 = time.perf_counter()

    prompt_tokens = result.prompt_tokens if result.prompt_tokens is not None else count_tokens(prompt)
    response_tokens = result.response_tokens if result.response_tokens is not None else count_tokens(text)

    metrics = {
        "index_or_load_time": round(t1 - t0, 3),
        "retrieval_time": round(t2 - t1, 3),
        "generation_time": round(t3 - t2, 3),
        "total_time": round(t3 - t0, 3),
        "num_docs": len(docs),
        "prompt_tokens": prompt_tokens,
        "response_tokens": response_tokens,
        "provider": result.provider,
        "model": result.model,
        "dropped_params": result.dropped_params,
        "embedding_model": settings.embedding_model,
        "chunker": settings.chunker,
    }

    return Answer(
        text=text,
        sources=[d.metadata.get("source", "unknown") for d in docs],
        docs=docs,
        metrics=metrics,
    )
