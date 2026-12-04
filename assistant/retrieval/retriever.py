"""Поиск релевантных чанков."""
from __future__ import annotations

from langchain_community.vectorstores import Chroma
from langchain_core.documents import Document


def search(vector_store: Chroma, query: str, k: int = 4) -> list[Document]:
    return vector_store.similarity_search(query, k=k)
