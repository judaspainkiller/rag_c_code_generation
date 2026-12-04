"""Загрузка C-файлов, учебника и кодбейзов в виде LangChain Documents."""
from __future__ import annotations

import warnings
from pathlib import Path

from langchain_community.document_loaders import Docx2txtLoader
from langchain_core.documents import Document

C_SUFFIXES = {".c", ".h"}


def load_c_files(
    folder: str | Path,
    domain: str | None = None,
    use_ast_parser: bool = False,
    parser_threshold: int = 500,
) -> list[Document]:
    """Загружает .c/.h из папки.

    use_ast_parser=True подключает tree-sitter LanguageParser (как в legacy v2),
    который выделяет функции в отдельные документы. При недоступности парсера —
    откат на обычное чтение файлов.
    """
    folder = Path(folder)
    if use_ast_parser:
        try:
            from langchain_community.document_loaders.generic import GenericLoader
            from langchain_community.document_loaders.parsers import LanguageParser

            loader = GenericLoader.from_filesystem(
                str(folder),
                glob="**/*",
                suffixes=[".c", ".h"],
                parser=LanguageParser(language="c", parser_threshold=parser_threshold),
            )
            docs = loader.load()
            for d in docs:
                src = d.metadata.get("source") or d.metadata.get("path") or ""
                d.metadata["source"] = Path(str(src)).name
                if domain:
                    d.metadata["domain"] = domain
            if docs:
                return docs
        except Exception as exc:  # noqa: BLE001 - откат на безопасный путь
            warnings.warn(f"AST-парсер недоступен, используется обычная загрузка: {exc}")

    docs: list[Document] = []
    for path in sorted(folder.rglob("*")):
        if path.is_file() and path.suffix.lower() in C_SUFFIXES:
            text = path.read_text(encoding="utf-8", errors="ignore")
            docs.append(
                Document(
                    page_content=text,
                    metadata={
                        "source": path.name,
                        "path": str(path),
                        "domain": domain or "tutorial",
                    },
                )
            )
    return docs


def load_textbook(path: str | Path) -> list[Document]:
    """Загружает Word-учебник (.docx)."""
    path = Path(path)
    docs = Docx2txtLoader(str(path)).load()
    for d in docs:
        d.metadata.update(
            {
                "source": path.name,
                "path": str(path),
                "source_type": "textbook",
                "domain": "textbook",
            }
        )
    return docs


def load_codebases(
    codebases_dir: str | Path,
    use_ast_parser: bool = False,
    parser_threshold: int = 500,
) -> list[Document]:
    """Загружает реальные C-кодбейзы; домен = имя подпапки."""
    base = Path(codebases_dir)
    docs: list[Document] = []
    if not base.exists():
        return docs
    for domain_dir in sorted(p for p in base.iterdir() if p.is_dir()):
        docs.extend(
            load_c_files(
                domain_dir,
                domain=domain_dir.name,
                use_ast_parser=use_ast_parser,
                parser_threshold=parser_threshold,
            )
        )
    return docs
