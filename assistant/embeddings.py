"""Модель эмбеддингов (порт из legacy)."""
from __future__ import annotations

from langchain_huggingface import HuggingFaceEmbeddings


def get_embedding_model(model_name: str = "all-MiniLM-L6-v2") -> HuggingFaceEmbeddings:
    return HuggingFaceEmbeddings(
        model_name=model_name,
        model_kwargs={"device": "cpu"},
        encode_kwargs={"normalize_embeddings": True},
    )
