```text
.
├── CMakeLists.txt          # Основной файл конфигурации CMake
├── README.md               # Документация
├── plugins/                # Исходный код плагинов (операций)
│   ├── CMakeLists.txt
│   ├── funcadd.cpp         # Сложение (+)
│   ├── funcsub.cpp         # Вычитание (-)
│   ├── funcmul.cpp         # Умножение (*)
│   ├── funcdiv.cpp         # Деление (/)
│   ├── funcpow.cpp         # Возведение в степень (^)
│   └── ...                 # Тригонометрия и другие функции
└── src/                    # Исходный код приложения
    ├── CMakeLists.txt
    ├── main.cpp            # Точка входа
    ├── calculator/         # Ядро калькулятора
    │   ├── Calculator/     # Управление функциями
    │   ├── Interpreter/    # Вычисление RPN
    │   ├── Parser/         # Парсинг выражений
    │   └── PluginManager/  # Загрузка DLL/dylib/so
    └── terminal/           
```

## Сборка и запуск

### Предварительные требования
*   C++ компилятор с поддержкой C++17
*   CMake 3.10 или выше

### Сборка (macOS / Linux)

1.  Создайте папку для сборки и перейдите в нее:
    ```bash
    mkdir -p build && cd build
    ```
2.  Сгенерируйте файлы сборки:
    ```bash
    cmake ..
    ```
3.  Соберите проект:
    ```bash
    make
    ```

### Запуск (macOS / Linux)

После успешной сборки исполняемый файл и плагины будут находиться в папке `build/bin`.

```bash
./bin/calc
```

### Сборка и запуск (Windows)

1.  Создайте папку `build` и перейдите в нее:
    ```cmd
    mkdir build
    cd build
    ```
2.  Выполните команды:
    ```cmd
    cmake ..
    cmake --build . --config Release
    ```
3.  Запустите приложение:
    ```cmd
    .\bin\Release\calc.exe
    ```
    *(Путь может отличаться в зависимости от генератора CMake, проверьте папку `bin`)*

