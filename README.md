Проект: CAN over UART (PlatformIO)

Коротко
-------
Набор простых примеров для работы с CAN-модулями через UART и напрямую через MCP_CAN (через SPI). Проект собран под PlatformIO (Arduino на atmelavr — плата `nanoatmega328new`).

Структура
---------
- `src/` — исходники (основной `main.cpp`, `can-uart-reed.cpp`, `can-uart-transfer.cpp`)
- `examples/` — готовые примеры, которые можно загружать отдельно
- `platformio.ini` — конфигурация PlatformIO с тремя environments
- `include/` — заголовочные файлы
- `lib/` — библиотеки (если нужны локальные)

Environments (окружения)
-----------------------
Проект содержит три отдельных окружения в `platformio.ini`:
- `env:main` — основной скелет приложения (`src/main.cpp`)
- `env:uart-reed` — приёмник CAN через UART (`src/can-uart-reed.cpp`)
- `env:uart-transfer` — передатчик CAN через UART (`src/can-uart-transfer.cpp`)

Примеры
-------
- `examples/uart-receive.cpp` — простой пример приёма данных от UART-CAN модуля
- `examples/uart-send.cpp` — пример передачи данных в UART-CAN модуль
- `test-1.cpp` — пример работы с MCP_CAN (через SPI) и LCD

Быстрый старт (Windows PowerShell)
---------------------------------
1) Установите PlatformIO (VSCode extension или CLI).

2) Сборка основного приложения (main.cpp):
```powershell
platformio run -e main
```

3) Сборка приёмника UART-CAN (can-uart-reed.cpp):
```powershell
platformio run -e uart-reed
```

4) Сборка передатчика UART-CAN (can-uart-transfer.cpp):
```powershell
platformio run -e uart-transfer
```

5) Загрузка на плату (выберите нужный environment):
```powershell
# Основное приложение
platformio run -e main -t upload

# Приёмник
platformio run -e uart-reed -t upload

# Передатчик
platformio run -e uart-transfer -t upload
```

6) Монитор последовательного порта:
```powershell
platformio device monitor --baud 9600
```

CI / автоматическая сборка
-------------------------
Добавлен GitHub Actions workflow `.github/workflows/ci.yml`, который собирает проект при push/PR на ветки `main`/`master`.

Рекомендации по улучшению
-------------------------
- Перенести повторяющийся код в отдельные заголовки в `include/` и модули в `src/`.
- Документировать аппаратную часть (какие пины и как подключать CAN-модуль, питание).
- Добавить тесты и статический анализ (cppcheck, clang-format) если проект разрастается.

Контакты
--------
Если нужно — могу автоматизировать рефакторинг: создать `include/` заголовки, обновить `src/main.cpp` и добавить CI.
