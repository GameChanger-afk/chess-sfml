# Chess SFML (MVC)

Небольшое шахматное приложение на SFML с архитектурой MVC, поддержкой ИИ (Stockfish) и расширяемой фабрикой фигур.

## Особенности
- **MVC**: `model` (логика доски/фигур), `view` (отрисовка SFML), `controller` (ввод, валидация ходов, ИИ).
- **Шахматные правила**: рокировка, взятие на проходе, промоушен пешки, проверка шах/мат/пат.
- **ИИ**: ход чёрных через Stockfish (`engines/stockfish.exe`), управление UCI.
- **Фабрика**: шаблонная фабрика фигур (`Factory`, `PieceFactory`) по ключу `PieceType + Color`.
- **Ассеты и движок**: текстуры фигур в `assets/`, бинарь Stockfish в `engines/`.

## Структура
```
src/
  model/         // Board, Piece*, PieceFactory
  controller/    // GameController, MoveValidator, Player/AI/StockfishEngine
  view/          // SFMLRenderer
  main.cpp       // точка входа, связывает MVC
third_party/SFML-2.6.1/  // встроенный SFML (headers, libs, dll)
assets/          // спрайты фигур
engines/         // stockfish.exe
```

## Требования
- CMake ≥ 3.16
- Компилятор с поддержкой C++17 (MSVC/Clang/GCC)
- Windows: SFML уже лежит в `third_party/SFML-2.6.1` (dll копируются post-build)

## Сборка (терминал)
```bash
cmake -B build -S .
cmake --build build
```
Результат: `build/Debug/ChessGame.exe` (или `Release`, если собираете с `-DCMAKE_BUILD_TYPE=Release`).

## Сборка в Visual Studio 2022
1) File → Open → Folder… → `chess-sfml` (где `CMakeLists.txt`).
2) CMake → Delete Cache and Reconfigure (при первых изменениях).
3) Выбрать target `ChessGame`, конфигурацию Debug/Release.
4) Build → Build All, затем F5/Start Without Debugging.

## Запуск
- Из терминала: `build/Debug/ChessGame.exe` (или `Release/ChessGame.exe`).
- Убедитесь, что рядом с exe скопировались `sfml-*.dll`, папки `assets/` и `engines/`.

## Быстрый обзор кода
- `model/Board` — состояние доски, ходы, атаки, ен-пассант-таргет.
- `controller/MoveValidator` — проверка легальности ходов, применение (рокировка/ep/промоушен).
- `controller/GameController` — ввод мыши, очередь ходов, вызов ИИ.
- `controller/AIPlayer` + `StockfishEngine` — интеграция с Stockfish через UCI.
- `view/SFMLRenderer` — отрисовка клеток и фигур, перетаскивание.
- `model/Factory` + `PieceFactory` — шаблонная фабрика для фигур.

## Настройка ИИ
- Движок: `engines/stockfish.exe` (копируется post-build).
- Глубина поиска задаётся в `StockfishEngine::getBestMove` и вызове `AIPlayer`.

## Лицензия
Проект учебный; SFML распространяется по zlib/png, Stockfish — GPLv3 (см. `engines/`).







