"""Временный CLI (одиночный вопрос). Полноценный REPL — в P5."""
from __future__ import annotations

import argparse

from assistant.config import Settings
from assistant.generation.pipeline import answer


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(prog="assistant", description="C RAG assistant (P1 CLI)")
    parser.add_argument("--question", "-q", required=True)
    parser.add_argument("--chunker", choices=["char", "ast"], default="char")
    parser.add_argument("--provider", choices=["ollama", "openai"], default=None)
    parser.add_argument("--model", default=None)
    parser.add_argument("--base-url", default=None)
    parser.add_argument("--embedding", default=None)
    parser.add_argument("--k", type=int, default=4)
    parser.add_argument("--textbook", action="store_true")
    parser.add_argument("--codebases", action="store_true")
    parser.add_argument("--metrics", action="store_true")
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> None:
    args = parse_args(argv)

    settings = Settings.from_env()
    settings.chunker = args.chunker
    settings.top_k = args.k
    settings.use_textbook = args.textbook
    settings.use_codebases = args.codebases
    if args.provider:
        settings.llm_provider = args.provider
    if args.model:
        settings.model_name = args.model
    if args.base_url:
        settings.api_base = args.base_url
    if args.embedding:
        settings.embedding_model = args.embedding

    result = answer(args.question, settings)

    print(f"\nВопрос: {args.question}")
    print("-" * 50)
    print(result.text)
    print("\nИсточники:")
    for i, src in enumerate(result.sources, 1):
        print(f"  {i}. {src}")

    if args.metrics:
        print("\nМетрики:")
        for key, value in result.metrics.items():
            print(f"  {key}: {value}")


if __name__ == "__main__":
    main()
