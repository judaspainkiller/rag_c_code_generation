# rag_c_code_generation

Ассистент по программированию на языке C с использованием RAG (магистерская ВКР).
Роль: **repo-ассистент + tutor** — ответы на учебные вопросы по C и работа в контексте репозитория.

## Статус
- **P0 — гигиена** ✅: структура, `.gitignore`, архив старых прототипов, единая база `data/`.
- **P1 — консолидация** ✅: единый модульный пакет `assistant/`; char/AST, textbook, codebases, metrics — флаги, без копий.
- **P1.1 — качество и провайдеры** ✅: эмбеддинги `multilingual-e5-small`, гибридный поиск BM25+dense, провайдер LLM из `.env` (`openai` | `ollama`).

## Структура
```
assistant/
  config.py            # Settings (+ from_env), ModelSpec/load_model_specs
  embeddings.py        # multilingual-e5-small (E5-префиксы query/passage)
  ingestion/
    loaders.py         # C-файлы, учебник (.docx), кодбейзы
    chunkers.py        # char / AST(C) / text
    indexer.py         # построение/загрузка Chroma (индекс на конфиг)
  retrieval/retriever.py   # гибридный поиск BM25+dense (EnsembleRetriever)
  generation/llm.py · prompts.py · pipeline.py   # generate() + answer(): 1 поиск + 1 генерация
  metrics.py · cli.py
experiments/
  models.json          # список моделей для экспериментов (провайдер/модель/params)
data/
  tutorial/            # 33 учебных C-файла (канонический набор)
  textbooks/           # DOCX-учебник (вне git)
  codebases/           # реальные C-кодбейзы: algorithms / interpreter / xv6
kernel_code/           # компоненты ядра (не индексируется по умолчанию)
legacy/                # локальный архив старых 4 прототипов (не в git)
chroma_db/             # векторные индексы по конфигам (вне git)
.env.example           # шаблон настроек LLM (сам .env — секреты, в git не попадает)
PLAN.MD                # план доработки и экспериментов
STARTPOINT.MD          # аудит состояния «до» (архив)
```

## Окружение
- Python 3.12
- LLM: провайдер и модель задаются в `.env` (`openai` — OpenAI-совместимый API, `ollama` — локально)
- Эмбеддинги: `intfloat/multilingual-e5-small` (по умолчанию), `all-MiniLM-L6-v2` — для сравнения
- Векторная БД: Chroma

## Установка
```
python -m venv .venv
.venv\Scripts\activate.bat
pip install -r requirements.txt
```

## Настройка LLM (.env)
Скопировать `.env.example` → `.env` и заполнить:
- `LLM_PROVIDER` — `openai` или `ollama`;
- `LLM_REMOTE_MODEL` — id модели (например, `openai/gpt-5.6-sol`);
- `LLM_BASE_URL` — базовый URL OpenAI-совместимого API;
- `LLM_API_KEY` — ключ API (только в `.env`; не коммитить и не логировать);
- `OLLAMA_BASE_URL` — опционально, адрес локальной Ollama.

`.env` игнорируется git; в репозитории хранится только `.env.example`.
Для локального запуска: `LLM_PROVIDER=ollama`, `LLM_REMOTE_MODEL=qwen2.5-coder:7b`
(или флаги `--provider ollama --model qwen2.5-coder:7b`).

## Использование
```
python -m assistant.cli --question "Напиши сортировку пузырьком" --chunker char --metrics
python -m assistant.cli --question "..." --chunker ast
python -m assistant.cli --question "..." --provider ollama --model qwen2.5-coder:7b
# опции: --provider {openai,ollama}  --model NAME  --base-url URL
#         --textbook  --codebases  --k N  --embedding MODEL  --metrics
```
Индексы хранятся раздельно по модели и конфигурации:
`chroma_db/<model>/<chunker>[-textbook][-codebases]`.
Модель эмбеддингов можно переключить: `--embedding all-MiniLM-L6-v2`.
