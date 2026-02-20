# SXFService

Серверное приложение, реализующее протокол **WMS** (Web Map Service) и JSON-API для работы с картами в формате **SXF** с использованием библиотек ГИС-ядра.

## Возможности

- **WMS** — стандартный веб-сервис картографирования:
  - `GetCapabilities` — описание сервиса и слоёв
  - `GetMap` — получение растровых фрагментов карты
  - `GetFeatureInfo` — информация об объектах в точке

- **SXF API** (JSON) — управление слоями и данными SXF:
  - `init` — инициализация
  - `sxfToMap` — публикация SXF-карты/директории как слоя
  - `getInfoSxf` — сведения о SXF
  - `prepareRsw` / `prepareMtw` / `mapToMtw` — подготовка и конвертация
  - `closeMap` / `closeLayer` — закрытие карты или слоя

## Требования

- **Qt 5** (core, network, xml, gui)
- **GIS Core** (НИИ ТП) — версия 9.20.0 или operator12 (см. `SXFService.pro`)
- **libcurl**
- **QtWebApp** — подключается из родительского репозитория (`../QtWebApp/`)

Для работы в headless-режиме (отрисовка карт): **Xvfb** (обычно ставится вместе с пакетом).

## Сборка

Клонируйте репозиторий вместе с подмодулем/путём к QtWebApp, затем:

```bash
qmake SXFService.pro
make
```

Исполняемый файл: `bin/SXFService`.

Режим ГИС задаётся в `.pro`:
- `GIS = GIS_OPERATOR` — сборка с GISCore-operator12
- `GIS = GIS_INTEGRATION` — сборка с GISCore-9.20.0 (по умолчанию)

Пути к GIS Core по умолчанию:
- Включения: `/usr/local/GISCore-9.20.0/include`
- Библиотеки: `/usr/local/GISCore/lib`

## Конфигурация

Файл настроек ищется по имени `SXFService.ini` (см. `main.cpp`). Скопируйте `etc/SXFService.ini.example` в `SXFService.ini` и отредактируйте под свою среду.

Основные секции:

| Секция    | Назначение                          |
|-----------|-------------------------------------|
| `listener`| Хост, порт, потоки, таймауты, SSL   |
| `docroot` | Статические файлы                   |
| `logging` | Файл и уровень логов                |
| `service` | Параметры сервиса (см. ниже)        |

Важные параметры в `[service]`:

- `nofile` — лимит открытых файлов (например, 8192)
- `gisLibraryDirPath` — путь к библиотекам ГИС
- `layersServiceUrl` — URL сервиса прав доступа к слоям (SIU)
- `siuAnswerTimeout` — таймаут ответа сервиса слоёв (мс)
- `access_lifetime`, `sxfinfo_lifetime`, `hmap_lifetime` — время жизни кэша (сек)
- `draw_tile_attempt_count`, `draw_tile_attempt_timeout` — повторные попытки отрисовки тайла

## Запуск

Из корня проекта (при наличии `SXFService.ini` в `etc/` или в путях из `searchConfigFile()`):

```bash
./bin/SXFService
```

## API (кратко)

- **WMS**: запросы к `/wms` с параметрами `SERVICE=WMS`, `REQUEST=GetCapabilities|GetMap|GetFeatureInfo`, `VERSION=1.3.0` и остальными по стандарту OGC.
- **SXF**: POST на `/sxf/<method>` с телом в JSON.
- **Отладка**: `/dump` — дамп запроса (DumpController).

## Структура проекта

```
SXFService/
├── src/
│   ├── main.cpp, requestmapper.*   — точка входа и маршрутизация
│   ├── controller/                  — SXF, WMS, dump
│   ├── gis_proxy/                   — обёртка над ГИС-библиотеками
│   ├── include/, common/
│   └── ...
├── etc/                             — конфиг (SXFService.ini.example)
└── SXFService.pro
```


---

*Для деталей по формату SXF и ГИС-ядру НИИ ТП обращайтесь к документации библиотеки GIS Core.*
