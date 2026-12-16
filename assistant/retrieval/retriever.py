"""Поиск релевантных чанков: гибрид BM25 + dense."""
from __future__ import annotations

import re

from langchain_classic.retrievers import EnsembleRetriever
from langchain_community.retrievers import BM25Retriever
from langchain_community.vectorstores import Chroma
from langchain_core.documents import Document
from langchain_core.retrievers import BaseRetriever

_FETCH_K = 30
_DENSE_WEIGHT = 0.5
_BM25_WEIGHT = 0.5

_cache_vs: Chroma | None = None
_cache_retriever: BaseRetriever | None = None


def tokenize(text: str) -> list[str]:
    """Токенизация для BM25: нижний регистр, разбиение camelCase и snake_case."""
    tokens: list[str] = []
    for ident in re.findall(r"[^\W\d]\w*|\d+", text):
        tokens.append(ident.lower())
        parts = re.findall(r"[A-Z]+(?![a-z])|[A-Z]?[a-z]+|\d+", ident)
        if len(parts) > 1:
            tokens.extend(part.lower() for part in parts)
    return tokens


def _load_docs(vector_store: Chroma) -> list[Document]:
    data = vector_store.get(include=["documents", "metadatas"])
    return [
        Document(page_content=text, metadata=meta or {})
        for text, meta in zip(data["documents"], data["metadatas"])
    ]


def _build_retriever(vector_store: Chroma) -> BaseRetriever:
    bm25 = BM25Retriever.from_documents(
        _load_docs(vector_store),
        preprocess_func=tokenize,
    )
    bm25.k = _FETCH_K
    dense = vector_store.as_retriever(search_kwargs={"k": _FETCH_K})
    return EnsembleRetriever(
        retrievers=[bm25, dense],
        weights=[_BM25_WEIGHT, _DENSE_WEIGHT],
    )


def _get_retriever(vector_store: Chroma) -> BaseRetriever:
    global _cache_vs, _cache_retriever
    if _cache_vs is not vector_store or _cache_retriever is None:
        _cache_retriever = _build_retriever(vector_store)
        _cache_vs = vector_store
    return _cache_retriever


def search(vector_store: Chroma, query: str, k: int = 4) -> list[Document]:
    """Гибридный поиск BM25 + dense; возвращает не больше k документов."""
    return _get_retriever(vector_store).invoke(query)[:k]
