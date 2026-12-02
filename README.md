# rag_c_code_generation

Ассистент по программированию на языке C с использованием RAG (магистерская ВКР).
Роль: **repo-ассистент + tutor** — ответы на учебные вопросы по C и работа в контексте репозитория.

## Статус
P0 — гигиена репозитория (структура, архив старых прототипов, единая база данных).
Пайплайн (`assistant/`) собирается в следующих фазах — см. `PLAN.MD`.

## Структура
```
assistant/        # модульный пайплайн (P1+) — пока не создан
data/
  tutorial/       # 33 учебных C-файла (канонический набор)
  textbooks/      # DOCX-учебник (вне git)
  codebases/      # реальные C-кодбейзы (P1: algorithms/interpreter/xv6)
algorithms/       # C-примеры алгоритмов
interpreter/      # PikaPython (C)
kernel_code/      # компоненты ядра (не индексируется по умолчанию)
xv6/              # учебная ОС RISC-V (C)
legacy/           # локальный архив старых 4 прототипов (не в git)
experiments/      # результаты экспериментов (P3+)
PLAN.MD           # план доработки и экспериментов
STARTPOINT.MD     # аудит состояния «до» (архив)
```

## Окружение
- Python 3.12
- Модель генерации: `qwen2.5-coder:7b` (Ollama, локально)
- Эмбеддинги: `all-MiniLM-L6-v2`
- Векторная БД: Chroma

## Установка (P1)
```
python -m venv .venv
.venv\Scripts\activate.bat
pip install -r requirements.txt -i https://pypi-mirror.gitverse.ru/simple/ --trusted-host pypi-mirror.gitverse.ru
```
