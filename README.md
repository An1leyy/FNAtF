<<<<<<< README.md
Инструкция по установке и сборке:
1) Скачать архив `SFML-2.6.2-windows-gcc-13.1.0-mingw-64-bit` с официального сайта.
2) Переместить из архива папки `bin`, `include` и `lib` в текущую директорию, или можно поменять путь в CMakeLists.txt файле на тот, по которому у вас уже установлен SFML.
3) Если используете VS Code, создайте файл `.vscode/c_cpp_properties.json` и используйте предложенные настройки или свои:
    ```json
    {
        "configurations": [
            {
                "name": "Win32",
                "includePath": [
                    "${workspaceFolder}/**",
                    "${workspaceFolder}/include"
                ],
                "defines": [],
                "compilerPath": "C:/mingw64/bin/g++.exe",
                "cStandard": "c11",
                "cppStandard": "c++11",
                "intelliSenseMode": "gcc-x64"
            }
        ],
        "version": 4
    }
    ```
    Проверьте что по пути `C:/mingw64/bin/g++.exe` установлен компилятор или поменяйте путь.
4) Создайте папку `build`, и находясь в ней введите команды `cmake .. -G "MinGW Makefiles"`, `cmake --build .`.