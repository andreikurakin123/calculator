
## Структура проекта

```text
.
├── CMakeLists.txt          
├── README.md               
├── plugins/                
│   ├── CMakeLists.txt      
│   ├── funccos.cpp         
│   ├── funcdeg.cpp        
│   ├── funcln.cpp         
│   ├── funcpow.cpp         
│   ├── funcsin.cpp         
│   ├── funcsqrt.cpp        
│   └── functan.cpp         
└── src/                    
    ├── CMakeLists.txt      
    ├── main.cpp            
    ├── calculator/         
    │   ├── Calculator.h/cpp      
    │   ├── Interpreter.h/cpp     
    │   ├── Parser.h/cpp          
    │   └── PluginManager.h/cpp   
    └── terminal/           
        └── Console.h/cpp        
```

## Сборка и запуск

### Предварительные требования
*   C++ компилятор (Clang, GCC, MSVC) с поддержкой C++17
*   CMake 3.10+

### Инструкция (macOS / Linux)

1.  Создайте папку для сборки:
    ```bash
    mkdir -p build && cd build
    ```
2.  Сгенерируйте файлы сборки:
    ```bash
    cmake ..
    ```
3.  Соберите проект:
    ```bash
    cmake --build .
    ```
4.  Запустите калькулятор:
    ```bash
    ./src/calc
    ```

### Инструкция (Windows)

1.  Откройте папку проекта в Visual Studio или используйте командную строку.
2.  ```cmd
    mkdir build
    cd build
    cmake ..
    cmake --build . --config Release
    ```
3.  Запустите:
    ```cmd
    .\src\Release\calc.exe
    ```
