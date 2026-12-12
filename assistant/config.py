"""Центральная конфигурация проекта (единственный источник настроек)."""
from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent.parent
DATA_DIR = BASE_DIR / "data"


@dataclass
class Settings:
    # модель генерации (Ollama)
    model_name: str = "qwen2.5-coder:7b"
    temperature: float = 0.0
    top_p: float = 1.0
    seed: int = 42
    num_predict: int = 1024

    # эмбеддинги
    embedding_model: str = "intfloat/multilingual-e5-small"

    # чанкинг
    chunker: str = "char"  # "char" | "ast"
    chunk_size: int = 2000
    chunk_overlap: int = 200
    parser_threshold: int = 500
    textbook_chunk_size: int = 1000
    textbook_chunk_overlap: int = 150

    # retrieval
    top_k: int = 4

    # источники
    use_textbook: bool = False
    use_codebases: bool = False
    use_metrics: bool = True

    # пути
    data_dir: Path = DATA_DIR
    index_dir: Path = BASE_DIR / "chroma_db"

    @property
    def tutorial_dir(self) -> Path:
        return self.data_dir / "tutorial"

    @property
    def textbooks_dir(self) -> Path:
        return self.data_dir / "textbooks"

    @property
    def codebases_dir(self) -> Path:
        return self.data_dir / "codebases"

    @property
    def model_tag(self) -> str:
        """Короткий тег модели эмбеддингов для каталога индекса."""
        return self.embedding_model.split("/")[-1]

    @property
    def persist_dir(self) -> Path:
        """Каталог индекса: отдельный для модели и конфигурации (честный A/B)."""
        name = self.chunker
        if self.use_textbook:
            name += "-textbook"
        if self.use_codebases:
            name += "-codebases"
        return self.index_dir / self.model_tag / name
