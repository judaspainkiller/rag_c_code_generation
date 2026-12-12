# rag_c_code_generation

Ассистент по программированию на языке C с использованием RAG (магистерская ВКР).
Роль: **repo-ассистент + tutor** — ответы на учебные вопросы по C и работа в контексте репозитория.

## Статус
- **P0 — гигиена** ✅: структура, `.gitignore`, архив старых прототипов, единая база `data/`.
- **P1 — консолидация** ✅: единый модульный пакет `assistant/`; char/AST, textbook, codebases, metrics — флаги, без копий.

## Структура
```
assistant/
  config.py            # Settings — единственный источник настроек
  embeddings.py        # multilingual-e5-small (E5-префиксы query/passage)
  ingestion/
    loaders.py         # C-файлы, учебник (.docx), кодбейзы
    chunkers.py        # char / AST(C) / text
    indexer.py         # построение/загрузка Chroma (индекс на конфиг)
  retrieval/retriever.py
  generation/llm.py · prompts.py · pipeline.py   # answer(): 1 поиск + 1 генерация
  metrics.py · cli.py
data/
  tutorial/            # 33 учебных C-файла (канонический набор)
  textbooks/           # DOCX-учебник (вне git)
  codebases/           # реальные C-кодбейзы: algorithms / interpreter / xv6
kernel_code/           # компоненты ядра (не индексируется по умолчанию)
legacy/                # локальный архив старых 4 прототипов (не в git)
chroma_db/             # векторные индексы по конфигам (вне git)
PLAN.MD                # план доработки и экспериментов
STARTPOINT.MD          # аудит состояния «до» (архив)
```

## Окружение
- Python 3.12
- Модель генерации: `qwen2.5-coder:7b` (Ollama, локально)
- Эмбеддинги: `intfloat/multilingual-e5-small` (по умолчанию), `all-MiniLM-L6-v2` — для сравнения
- Векторная БД: Chroma

## Установка
```
python -m venv .venv
.venv\Scripts\activate.bat
pip install -r requirements.txt
```

## Использование
```
python -m assistant.cli --question "Напиши сортировку пузырьком" --chunker char --metrics
python -m assistant.cli --question "..." --chunker ast
# опции: --textbook  --codebases  --k N  --model NAME  --embedding MODEL
```
Индексы хранятся раздельно по модели и конфигурации:
`chroma_db/<model>/<chunker>[-textbook][-codebases]`.
Модель эмбеддингов можно переключить: `--embedding all-MiniLM-L6-v2`.
