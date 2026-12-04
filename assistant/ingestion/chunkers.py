"""Стратегии чанкинга: обычный (char), AST (C) и текстовый (учебник)."""
from __future__ import annotations

from langchain_core.documents import Document
from langchain_text_splitters import Language, RecursiveCharacterTextSplitter

C_SEPARATORS = ["\n\n", "\n", ";", " ", ""]
TEXT_SEPARATORS = ["\n\n", "\n", ".", " ", ""]


def chunk_char(
    docs: list[Document], chunk_size: int = 2000, chunk_overlap: int = 200
) -> list[Document]:
    splitter = RecursiveCharacterTextSplitter(
        chunk_size=chunk_size,
        chunk_overlap=chunk_overlap,
        separators=C_SEPARATORS,
    )
    return splitter.split_documents(docs)


def chunk_ast(
    docs: list[Document], chunk_size: int = 2000, chunk_overlap: int = 200
) -> list[Document]:
    splitter = RecursiveCharacterTextSplitter.from_language(
        language=Language.C,
        chunk_size=chunk_size,
        chunk_overlap=chunk_overlap,
    )
    return splitter.split_documents(docs)


def chunk_text(
    docs: list[Document], chunk_size: int = 1000, chunk_overlap: int = 150
) -> list[Document]:
    splitter = RecursiveCharacterTextSplitter(
        chunk_size=chunk_size,
        chunk_overlap=chunk_overlap,
        separators=TEXT_SEPARATORS,
    )
    return splitter.split_documents(docs)


def chunk(
    docs: list[Document],
    strategy: str = "char",
    chunk_size: int = 2000,
    chunk_overlap: int = 200,
) -> list[Document]:
    if strategy == "ast":
        return chunk_ast(docs, chunk_size, chunk_overlap)
    return chunk_char(docs, chunk_size, chunk_overlap)
