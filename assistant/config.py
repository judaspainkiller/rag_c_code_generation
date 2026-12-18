"""Центральная конфигурация проекта (единственный источник настроек)."""
from __future__ import annotations

import json
import os
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

from dotenv import load_dotenv

BASE_DIR = Path(__file__).resolve().parent.parent
DATA_DIR = BASE_DIR / "data"

DEFAULT_API_KEY_ENV = "LLM_API_KEY"


@dataclass
class Settings:
    # LLM: провайдер/модель задаются из .env или флагов CLI (без хардкода)
    llm_provider: str | None = None
    model_name: str | None = None
    api_base: str | None = None
    api_key_env: str = DEFAULT_API_KEY_ENV
    ollama_base_url: str | None = None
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

    @classmethod
    def from_env(cls) -> "Settings":
        """Настройки из .env (уже заданные переменные окружения имеют приоритет)."""
        load_dotenv(BASE_DIR / ".env", override=False)
        return cls(
            llm_provider=os.getenv("LLM_PROVIDER"),
            model_name=os.getenv("LLM_REMOTE_MODEL"),
            api_base=os.getenv("LLM_BASE_URL"),
            api_key_env=DEFAULT_API_KEY_ENV,
            ollama_base_url=os.getenv("OLLAMA_BASE_URL"),
        )


@dataclass
class ModelSpec:
    alias: str
    provider: str
    model: str
    base_url: str | None = None
    api_key_env: str | None = None
    params: dict[str, Any] = field(default_factory=dict)


def load_model_specs(path: str | Path | None = None) -> list[ModelSpec]:
    specs_path = Path(path) if path is not None else BASE_DIR / "experiments" / "models.json"
    data = json.loads(specs_path.read_text(encoding="utf-8"))
    if not isinstance(data, list):
        raise ValueError("models.json: ожидается список описаний моделей")
    return [ModelSpec(**item) for item in data]
