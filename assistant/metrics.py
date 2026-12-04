"""Лёгкие метрики. Реальный токенайзер — в P2."""
from __future__ import annotations


def count_tokens(text: str) -> int:
    """Грубая оценка токенов (P2: заменить на реальный токенайзер)."""
    return len(text) // 4
