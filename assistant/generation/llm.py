"""Клиент LLM (Ollama)."""
from __future__ import annotations

from langchain_ollama import OllamaLLM

from assistant.config import Settings


def build_llm(settings: Settings) -> OllamaLLM:
    return OllamaLLM(
        model=settings.model_name,
        temperature=settings.temperature,
        top_p=settings.top_p,
        seed=settings.seed,
        num_predict=settings.num_predict,
    )
