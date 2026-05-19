# kvadra htop

Шаблон тестового задания: веб-монитор загрузки ресурсов Linux (аналог `top`/`htop`).

| Слой | Стек |
|------|------|
| Frontend | HTML, CSS, TypeScript (без bundler) |
| Backend | C++17, [cpp-httplib](https://github.com/yhirose/cpp-httplib), [nlohmann/json](https://github.com/nlohmann/json) |
| IPC | HTTP: статика + `GET /api/metrics` (JSON) |
| Источник данных | `/proc` (Linux) |

### Backend (слои)

Зависимости направлены **внутрь** (Clean / Hexagonal):

| Слой | Каталог | Ответственность |
|------|---------|-----------------|
| **domain** | `backend/include/kvadra/domain/` | `SystemSnapshot`, `ProcessRow` — без I/O |
| **application** | `.../application/` | сбор снимка, CPU%, top-N; порт `IMetricsSource` |
| **adapters/proc** | `.../adapters/proc/` | чтение `/proc` |
| **adapters/http** | `.../adapters/http/` | JSON-маппинг и HTTP (httplib) |

## Быстрый старт (Ubuntu 22.04)

```bash
make all
./build/backend/metricsd
```

Откройте в браузере: **http://127.0.0.1:8765/**

Порт: `./build/backend/metricsd 9000`

Каталог статики (`frontend/dist`) ищется автоматически относительно бинарника; при необходимости:

```bash
export KVADRA_STATIC_ROOT=/path/to/frontend/dist
# или
./build/backend/metricsd 8765 /path/to/frontend/dist
```

## Сборка по шагам

```bash
cd frontend && npm ci && npm run build && cd ..

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Скрипты-обёртки: `scripts/build.sh`, `scripts/run.sh`.

## API

`GET /api/metrics` — JSON:

```json
{
  "load": [0.12, 0.08, 0.05],
  "mem_total_kb": 16000000,
  "mem_used_kb": 8000000,
  "cpu_total_percent": 23.4,
  "processes": [
    { "pid": 1, "name": "systemd", "state": "S", "cpu_percent": 0.1, "rss_kb": 12000 }
  ]
}
```

Первый ответ после старта может показывать `cpu_total_percent: 0` — для расчёта CPU% нужны два последовательных снимка `/proc` (как в `top`).

## Структура репозитория

```
kvadra_htop/
├── backend/           # metricsd
│   ├── include/kvadra/
│   │   ├── domain/
│   │   ├── application/
│   │   └── adapters/{proc,http}/
│   └── src/           # зеркало слоёв + main.cpp
├── frontend/          # Web UI
│   ├── src/           # TypeScript
│   ├── index.html
│   └── dist/          # артефакт сборки (в .gitignore)
├── CMakeLists.txt
├── Makefile
└── README.md
```

Зависимости подтягиваются через CMake `FetchContent` при первой сборке (нужен доступ в интернет).

## Проверка без GUI

```bash
curl -s http://127.0.0.1:8765/api/metrics | head -c 500
```
