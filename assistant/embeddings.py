"""Модели эмбеддингов: обёртка над sentence-transformers с E5-префиксами."""
from __future__ import annotations

from langchain_core.embeddings import Embeddings
from sentence_transformers import SentenceTransformer


class E5Embeddings(Embeddings):
    """Эмбеддинги с корректной обработкой E5-моделей.

    E5 требует разные префиксы для запросов и документов («query: » / «passage: »)
    и нормализацию векторов. Для не-E5 моделей (например all-MiniLM-L6-v2)
    префиксы пустые, поэтому класс годится и для сравнения моделей в P4.
    """

    def __init__(
        self,
        model_name: str,
        device: str = "cpu",
        normalize_embeddings: bool = True,
        max_seq_length: int | None = None,
    ) -> None:
        self.model = SentenceTransformer(model_name, device=device)
        if max_seq_length is not None:
            self.model.max_seq_length = max_seq_length
        self.normalize_embeddings = normalize_embeddings
        is_e5 = "e5" in model_name.lower()
        self.query_prefix = "query: " if is_e5 else ""
        self.passage_prefix = "passage: " if is_e5 else ""

    def _encode(self, texts: list[str]) -> list[list[float]]:
        vectors = self.model.encode(
            texts,
            normalize_embeddings=self.normalize_embeddings,
            show_progress_bar=False,
        )
        return vectors.tolist()

    def embed_documents(self, texts: list[str]) -> list[list[float]]:
        return self._encode([f"{self.passage_prefix}{t}" for t in texts])

    def embed_query(self, text: str) -> list[float]:
        return self._encode([f"{self.query_prefix}{text}"])[0]


def get_embedding_model(
    model_name: str = "intfloat/multilingual-e5-small",
) -> E5Embeddings:
    return E5Embeddings(model_name=model_name, device="cpu")
