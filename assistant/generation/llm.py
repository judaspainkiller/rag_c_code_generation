"""Клиент LLM: провайдеры Ollama и OpenAI-совместимый API.

Провайдер и модель задаются в Settings (из .env или CLI), ключ API
читается только из переменной окружения и никогда не логируется.
"""
from __future__ import annotations

import os
from dataclasses import dataclass, field
from typing import Any

from assistant.config import Settings

PROVIDERS = ("ollama", "openai")


class LLMConfigError(RuntimeError):
    """Ошибка конфигурации LLM (провайдер/модель/ключ)."""


@dataclass
class GenerationResult:
    text: str
    provider: str
    model: str
    prompt_tokens: int | None = None
    response_tokens: int | None = None
    dropped_params: list[str] = field(default_factory=list)


def _resolve_provider(settings: Settings) -> tuple[str, str]:
    provider = (settings.llm_provider or "").strip().lower()
    model = (settings.model_name or "").strip()
    if not provider:
        raise LLMConfigError(
            "Не задан провайдер LLM: укажите LLM_PROVIDER в .env или --provider "
            f"({', '.join(PROVIDERS)})"
        )
    if provider not in PROVIDERS:
        raise LLMConfigError(
            f"Неизвестный провайдер LLM '{provider}'. Доступны: {', '.join(PROVIDERS)}"
        )
    if not model:
        raise LLMConfigError(
            "Не задана модель LLM: укажите LLM_REMOTE_MODEL в .env или --model"
        )
    return provider, model


def _content_to_text(content: Any) -> str:
    if isinstance(content, str):
        return content
    if isinstance(content, list):
        parts: list[str] = []
        for block in content:
            if isinstance(block, str):
                parts.append(block)
            elif isinstance(block, dict):
                text = block.get("text")
                if isinstance(text, str):
                    parts.append(text)
            else:
                text = getattr(block, "text", None)
                if isinstance(text, str):
                    parts.append(text)
        return "".join(parts)
    return str(content)


def _extract_usage(message: Any) -> tuple[int | None, int | None]:
    usage = getattr(message, "usage_metadata", None) or {}
    prompt_tokens = usage.get("input_tokens")
    response_tokens = usage.get("output_tokens")
    meta = getattr(message, "response_metadata", None) or {}
    token_usage = meta.get("token_usage") or {}
    if prompt_tokens is None:
        prompt_tokens = meta.get("prompt_eval_count")
    if prompt_tokens is None:
        prompt_tokens = token_usage.get("prompt_tokens")
    if response_tokens is None:
        response_tokens = meta.get("eval_count")
    if response_tokens is None:
        response_tokens = token_usage.get("completion_tokens")
    return prompt_tokens, response_tokens


def _build_ollama(settings: Settings) -> Any:
    try:
        from langchain_ollama import ChatOllama
    except ImportError as exc:
        raise LLMConfigError("Для провайдера ollama нужен пакет langchain-ollama") from exc
    kwargs: dict[str, Any] = {
        "model": settings.model_name,
        "temperature": settings.temperature,
        "top_p": settings.top_p,
        "seed": settings.seed,
        "num_predict": settings.num_predict,
    }
    if settings.ollama_base_url:
        kwargs["base_url"] = settings.ollama_base_url
    return ChatOllama(**kwargs)


def _build_openai(settings: Settings, include_optional: bool = True) -> tuple[Any, list[str]]:
    try:
        from langchain_openai import ChatOpenAI
    except ImportError as exc:
        raise LLMConfigError("Для провайдера openai нужен пакет langchain-openai") from exc

    api_key = os.getenv(settings.api_key_env)
    if not api_key:
        raise LLMConfigError(
            f"Не задан ключ API: переменная окружения {settings.api_key_env} отсутствует или пуста"
        )

    kwargs: dict[str, Any] = {"model": settings.model_name, "api_key": api_key}
    if settings.api_base:
        kwargs["base_url"] = settings.api_base

    sent: list[str] = []
    if include_optional:
        fields = set(getattr(ChatOpenAI, "model_fields", {}) or {})
        model_kwargs: dict[str, Any] = {}
        optional: dict[str, Any] = {
            "temperature": settings.temperature,
            "top_p": settings.top_p,
            "seed": settings.seed,
            "max_tokens": settings.num_predict,
        }
        for name, value in optional.items():
            if value is None:
                continue
            target = name
            if name == "max_tokens" and "max_tokens" not in fields and "max_completion_tokens" in fields:
                target = "max_completion_tokens"
            if target in fields:
                kwargs[target] = value
            else:
                model_kwargs[target] = value
            sent.append(name)
        if model_kwargs:
            kwargs["model_kwargs"] = model_kwargs

    return ChatOpenAI(**kwargs), sent


def _looks_like_unsupported_params(exc: Exception) -> bool:
    status = getattr(exc, "status_code", None)
    if status is not None and status not in (400, 422):
        return False
    msg = str(exc).lower()
    markers = (
        "unsupported",
        "not supported",
        "не поддерживается",
        "unrecognized",
        "unknown",
        "неизвестн",
        "unexpected keyword",
        "unexpected parameter",
        "extra fields",
        "extra field",
        "invalid parameter",
        "not permitted",
    )
    return any(marker in msg for marker in markers)


def build_llm(settings: Settings) -> Any:
    """Собрать чат-модель выбранного провайдера."""
    provider, _ = _resolve_provider(settings)
    if provider == "ollama":
        return _build_ollama(settings)
    llm, _ = _build_openai(settings, include_optional=True)
    return llm


def generate(settings: Settings, prompt: str) -> GenerationResult:
    """Один вызов LLM с толерантностью к неподдерживаемым параметрам (OpenAI)."""
    provider, model = _resolve_provider(settings)

    if provider == "ollama":
        llm = _build_ollama(settings)
        message = llm.invoke(prompt)
        dropped: list[str] = []
    else:
        llm, sent = _build_openai(settings, include_optional=True)
        try:
            message = llm.invoke(prompt)
            dropped = []
        except Exception as exc:
            if not sent or not _looks_like_unsupported_params(exc):
                raise
            llm, _ = _build_openai(settings, include_optional=False)
            message = llm.invoke(prompt)
            dropped = sent

    text = _content_to_text(getattr(message, "content", message))
    prompt_tokens, response_tokens = _extract_usage(message)
    return GenerationResult(
        text=text,
        provider=provider,
        model=model,
        prompt_tokens=prompt_tokens,
        response_tokens=response_tokens,
        dropped_params=dropped,
    )
