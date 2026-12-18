# План доработки проекта

## Зафиксированные решения
- Роль: **repo-ассистент + tutor**.
- Корпус: учебные сниппеты + учебник DOCX + реальные C-кодбейзы (algorithms/interpreter/xv6).
- **Один модульный код**, старые прототипы → `legacy/`.
- Git: **ветки по фазам + теги-вехи**.
- Оценка: **свой golden-set + RAGAS + baseline «голая LLM»**.
- Интерфейс: **TBD** → пайплайн UI-агностичен, дефолт CLI.

## Целевая структура
```
assistant/
  config.py
  ingestion/  loaders.py · chunkers.py · classifiers.py · indexer.py
  retrieval/  retriever.py · router.py
  generation/ llm.py · prompts.py · pipeline.py   # answer() -> Answer(text, sources, metrics)
  eval/       dataset.jsonl · run_eval.py · report.py
  cli.py · api.py                                 # интерфейсы: CLI и FastAPI
data/
  tutorial/                 # канонические ~32 сниппета (без дублей)
  textbooks/                # DOCX (вне git)
  codebases/ algorithms/ interpreter/ xv6/
legacy/                     # 4 прототипа + старые .venv
experiments/                # результаты, таблицы
```
Ключевая идея для больших кодбейзов: метаданные `domain` (tutorial/algorithms/interpreter/xv6/repo) + `symbol`, `file`, `line`; **роутер по домену** (общие C-вопросы → tutorial+algorithms, repo-режим → коллекция репозитория), чтобы OS-код не засорял учебный retrieval.

## Git-workflow
- `main` (стабильна) + ветки `phase/P0-hygiene … phase/P7-finalize`, внутри — `feature/*`.
- Миграция: локальная и remote ветка `master` переименовывается в `main` (`git branch -m master main`), default branch на GitHub → `main`, старая remote `master` удаляется. Вся работа ведётся поверх `main` (не `master`).
- Каждая фаза: ветка → PR (даже соло, ради истории прогресса) → merge → **тег** `v0.x-…`.
- Conventional Commits (`feat:`, `fix:`, `refactor:`, `eval:`, `docs:`) со scope.
- `.gitignore`: `.venv/`, `chroma_db*/`, `__pycache__/`, `*.docx` (50+МБ — вне git; путь в конфиге) — создаётся **до** первого пуша.
- Старый коммит `8211cae` помечается тегом `v0-prototype-broken`; опубликованную историю **не переписываем** (без force-push/rebase). Роль аудита «до» выполняет локальный `legacy/`, а не remote-история.

## Фазы и критерии готовности

**P0 — Гигиена** (`v0.1`) — ✅ **ВЫПОЛНЕНО** (02.12.2026, коммит `c75d4e6`, ветка `main`): `.gitignore`, архив прототипов в `legacy/`, единый `data/` (33 tutorial + textbooks), корневой `.venv`, `README`+`config`+`requirements`. Рабочее дерево чистое, артефакты игнорируются, данные дедуплицированы.

**P1 — Консолидация** (`v0.2-core`) — ✅ **ВЫПОЛНЕНО** (02.12.2026, тег `v0.2-core`): единый пакет `assistant/`, флаги `--chunker {char,ast}`, `--textbook`, `--codebases`, `--metrics`. Решения: `answer()` — 1 поиск + 1 генерация (двойной вызов устранён); индексы раздельные `chroma_db/<chunker>[-textbook][-codebases]`; кодбейзы `algorithms/interpreter/xv6` перенесены в `data/codebases/` и индексируются только по флагу (по умолчанию off); корневой `config.py` → `assistant/config.py`. Проверено: смоук (char/ast) + live через Ollama.

> **Технические доработки (после P1):** изменена модель эмбеддингов на `intfloat/multilingual-e5-small` (E5-префиксы `query:` / `passage:`), добавлен флаг `--embedding`, каталог индекса теперь включает тег модели (`chroma_db/<model>/<chunker>…`); `all-MiniLM-L6-v2` сохранён для сравнения в P4.

> **Гибридный поиск (реализован, коммит `012a2b4`):** BM25 + dense через `EnsembleRetriever` (RRF, веса 0.5/0.5, `fetch_k=30`) за прежним фасадом `search(vector_store, query, k)` в `assistant/retrieval/retriever.py`; корпус для BM25 берётся из Chroma, ленивая сборка + кэш на процесс; токенизация с разбиением camelCase/snake_case; добавлен `rank-bm25==0.2.2`. Проверено смоуком: `bubble_sort.c` — источник №1 (4 документа).

> **Конфигурируемый LLM (реализован):** провайдер/модель/базовый URL берутся из `.env` (`LLM_PROVIDER`, `LLM_REMOTE_MODEL`, `LLM_BASE_URL`; ключ — только `LLM_API_KEY` из `.env`, не логируется) или флагов `--provider/--model/--base-url`; `assistant/generation/llm.py` — `generate()` с адаптерами `ChatOllama`/`ChatOpenAI` (OpenAI-совместимый API), толерантный ретрай при неподдерживаемых параметрах (`dropped_params`), usage-токены в метриках; `experiments/models.json` — список моделей (`ModelSpec`); `.env` добавлен в `.gitignore`.

**P2 — Корректность** (`v0.3-correct`): убрать двойные `search`/`invoke` (ровно 1+1 на запрос), реальный токенайзер, детерминизм, структурные метрики, unit-тесты (loaders/chunkers/retriever-mock/pipeline-mock/metrics). *Готово:* тесты зелёные, метрики адекватны.

**P3 — Оценка** (`v0.4-eval`): `dataset.jsonl` (20–40 кейсов: tutor/algorithm/repo + «нет в контексте», поля `gold_answer`, `gold_sources` (+ `symbol`/`line`), `type`, `domain`); retrieval-метрики (hit@k, MRR, context precision/recall); `pass rate` (codewars/LLM-judge); RAGAS (faithfulness, answer relevancy); **baseline без контекста**; **единый замороженный (тег) датасет и корпус для честного v1 vs v2**; `report.py` → md/csv. *Готово:* воспроизводимая таблица сравнения.

**P4 — Качество retrieval** (`v0.5-retrieval`): провести ablation **char vs AST** (см. раздел ниже) + отдельные факторы (эмбеддер MiniLM vs code-model, размер чанка, dense vs hybrid BM25+dense, реранкер, роутинг). Выбор лучшего конфига по метрикам P3. *Готово:* измеримое улучшение, конфиг зафиксирован.

**P5 — Интерфейс** (`v0.6-interface`): UI-агностичный `answer()`; CLI-REPL + `ask`/`eval` + `--repo`, цитаты `file:line`; **FastAPI-слой** `assistant/api.py` (`POST /ask`, `POST /search`, `GET /health`; Pydantic-схемы; индекс/retriever строятся один раз в `lifespan`; `fastapi` в `requirements.txt`, `uvicorn` уже есть). *Готово:* CLI и API работают на общем ядре, ядро не зависит от интерфейса (готово к вебу/IDE).

**P6 — Repo-режим** (`v0.7-repo`): индексация локального репозитория (инкрементально), промпт «где/как/объясни» с цитатами, скоуп на коллекцию репо. *Готово:* на демо-репо корректные ссылки на файлы.

**P7 — Финал** (`v1.0`): прогоны, графики/таблицы, чистка, архив, заметки для текста ВКР. *Готово:* воспроизводимый пайплайн + отчёт + задокументированные результаты.

## Эксперимент: ablation char vs AST

**Цель:** доказать, что AST-чанкинг повышает релевантность retrieval и успех решения задач относительно обычного чанкинга.

**Фактор:** `chunker ∈ {char, ast}`. «Версия с метриками» — не отдельный код, а режим `eval` (инструментация всегда включена). Старые 4 прототипа → `legacy/` как артефакты «до».

**Контролируемые (идентичны для обоих конфигов):**
- корпус `data/` (включая многофункциональные файлы: `statistics.c`, `interpreter`, `xv6`);
- один замороженный golden-set (тег в git);
- модель + параметры (temp=0, seed, `k=4`), embedding-модель;
- число повторов.

**Повторы:** N=3–5 на каждую пару (конфиг × вопрос) → отчёт `mean ± std` (temp=0 почти детерминирован, но локальная модель даёт шум — повторы его фиксируют).

**Метрики:**
- Retrieval: `hit@k`, `MRR@k`, `context precision`, `context recall` — по `gold_sources` (файл/символ).
- Успех задачи: codewars-тесты где возможно + LLM-judge для свободных → `pass rate` (mean±std по повторам).
- Вторично (после P2, честные): retrieval time, generation time, tokens.

**Датасет (обязательное условие валидности):**
- вопросы нацелены на **конкретные функции внутри крупных файлов** (иначе AST ≈ char на однострочных файлах и эффект ≈ 0);
- покрытие доменов: tutorial / algorithms / interpreter / xv6;
- негативные кейсы («нет в контексте»);
- у каждого кейса `gold_sources` (+ по возможности `symbol`/`line`), `type`, `domain`.

**Артефакты:** `experiments/ablation_chunking/` — `results.csv` + `report.md` + конфиги + хэш датасета; фиксируется git-тег, модель, параметры для воспроизводимости.

**Анализ:** таблица по конфигам (mean±std), дельты AST−char, пометка размера эффекта; при малом N — описательно (без p-value, либо bootstrap-CI).

## Открытые вопросы (уточнить позже)
- Число повторов N и/или набор метрик успеха задач — уточняются позже.
- Интерфейс: CLI + FastAPI (P5); веб-UI/IDE/библиотека — TBD. Пайплайн UI-агностичен, дефолт CLI.
- `kernel_code` — включать в индекс или нет; по умолчанию не индексируется.

## Риски
- Локально CPU + 7B → 2–5 мин/ответ; полный eval может идти долго → кэш эмбеддингов, малый датасет, пакетные прогоны, возможно GPU/меньшая модель для оценки.
- RAGAS требует LLM-судью (время) → локальная модель как judge.
- Code-эмбеддеры качать через зеркало.
- Сравнения — только на идентичных корпусе+датасете (это и чинит P3).

## Мелочи (не блокируют, дефолты)
- `kernel_code`: **не индексируем** по умолчанию (прерывания ОС вряд ли помогут учебным C-вопросам, риск зашумления), файлы оставляем в `legacy`/`codebases`, решим позже.
- DOCX: вне git, путь в `config.py`.
