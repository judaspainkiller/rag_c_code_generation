"""Базовая конфигурация проекта.

P0: минимальный набор констант. В P1 будет перенесена в пакет assistant/.
"""
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent

DATA_DIR = BASE_DIR / "data"
TUTORIAL_DIR = DATA_DIR / "tutorial"
TEXTBOOKS_DIR = DATA_DIR / "textbooks"
CODEBASES_DIR = DATA_DIR / "codebases"

MODEL_NAME = "qwen2.5-coder:7b"
EMBEDDING_MODEL = "all-MiniLM-L6-v2"

CHUNKER = "char"  # "char" | "ast"
CHUNK_SIZE = 2000
CHUNK_OVERLAP = 200

TOP_K = 4
TEMPERATURE = 0.0
SEED = 42
