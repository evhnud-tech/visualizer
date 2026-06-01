# Sort Visualizer

Проект визуализирует алгоритмы сортировки в консоли и в GUI, считает операции и умеет экспортировать статистику в CSV.

## Структура

- `src/` — исходники приложения
- `include/` — публичные заголовки
- `CMakeLists.txt` — конфигурация сборки

## Сборка консольной версии

```powershell
cmake -S . -B build -G Ninja
cmake --build build -j 4
```

## Сборка GUI-версии на Windows

Нужны `SDL2` и `SDL2_ttf` из MSYS2 UCRT64. Команды:

```powershell
cmake -S . -B build-mingw -G Ninja -DBUILD_GUI=ON -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64
cmake --build build-mingw -j 4
```

Если библиотек нет, установите их в MSYS2 UCRT64:

```powershell
pacman -S --noconfirm mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-SDL2 mingw-w64-ucrt-x86_64-SDL2_ttf mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

## Запуск

Консольная версия:

```powershell
.\build\target_exec.exe
```

GUI-версия:

```powershell
.\build-mingw\target_exec.exe
```

## Примечание

Если GUI не стартует из-за шрифта, проверьте путь к `arial.ttf` в `src/gui/GuiApp.cpp`.
