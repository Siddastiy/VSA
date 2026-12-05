## Сборка

1. Установи [MSYS2](https://www.msys2.org/).
2. В терминале **MSYS2 UCRT64**:
   ```
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-raylib git
   ```
3. Скачай и собери проект (в том же терминале):
   ```
   git clone https://github.com/Siddastiy/VSA.git
   cd https://github.com/Siddastiy/VSA
   cmake -S . -B build -G Ninja
   cmake --build build
   ```
4. Запусти из папки `build`:
   ```
   cd build
   ./VSA.exe
   ```

При первой конфигурации нужен интернет

## Чтобы модель работала (необязательно)

Установи [Ollama](https://ollama.com/download) и скачай модель:
```
ollama pull llama3.2:1b
```
Без Ollama команды работают, но на вопросы программа не отвечает.

## Команды

Файл `commands.txt` лежит в папке запуска (`build`), создаётся автоматически. По одной команде на строку: слово и что открыть.
```
notepad notepad
youtube https://youtube.com
```
Пример: В программе: `open notepad`. После изменения файла перезапустите программу.
