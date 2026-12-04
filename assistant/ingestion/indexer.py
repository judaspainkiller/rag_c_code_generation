"""Построение и загрузка векторного индекса (Chroma)."""
from __future__ import annotations

import os

from langchain_community.vectorstores import Chroma

from assistant.config import Settings
from assistant.embeddings import get_embedding_model
from assistant.ingestion.chunkers import chunk, chunk_text
from assistant.ingestion.loaders import load_c_files, load_codebases, load_textbook


def build_or_load_index(settings: Settings) -> Chroma:
    """Загружает существующий индекс конфигурации или строит новый."""
    persist = str(settings.persist_dir)
    embeddings = get_embedding_model(settings.embedding_model)

    if os.path.exists(persist) and os.listdir(persist):
        return Chroma(persist_directory=persist, embedding_function=embeddings)

    use_ast = settings.chunker == "ast"
    docs = []

    raw = load_c_files(
        settings.tutorial_dir,
        domain="tutorial",
        use_ast_parser=use_ast,
        parser_threshold=settings.parser_threshold,
    )
    docs.extend(chunk(raw, settings.chunker, settings.chunk_size, settings.chunk_overlap))

    if settings.use_textbook and settings.textbooks_dir.exists():
        for f in sorted(settings.textbooks_dir.glob("*.docx")):
            docs.extend(
                chunk_text(
                    load_textbook(f),
                    settings.textbook_chunk_size,
                    settings.textbook_chunk_overlap,
                )
            )

    if settings.use_codebases and settings.codebases_dir.exists():
        raw = load_codebases(
            settings.codebases_dir,
            use_ast_parser=use_ast,
            parser_threshold=settings.parser_threshold,
        )
        docs.extend(chunk(raw, settings.chunker, settings.chunk_size, settings.chunk_overlap))

    if not docs:
        raise RuntimeError(
            "Нет документов для индексации: проверьте data/ и флаги --textbook/--codebases."
        )

    vector_store = Chroma.from_documents(
        documents=docs,
        embedding=embeddings,
        persist_directory=persist,
    )
    return vector_store
