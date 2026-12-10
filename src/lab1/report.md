# Лабораторная работа № 1

**Дисциплина:** Алгоритмизация и программирование  
**Студент:** Тлехас Руслан Юрьевич  
**Группа:** 1ИВТ2  
**Вуз:** Адыгейский государственный университет (АГУ)

## 1. Цель работы
Изучить два способа сборки C++-программы: прямой вызов компилятора g++ и автоматизацию сборки через систему CMake. Научиться управлять стандартом языка C++ и типом сборки (Debug/Release) средствами CMake. Освоить базовые операции системы контроля версий Git: инициализацию репозитория, добавление файлов, коммит и публикацию проекта на GitHub, а также исключение артефактов сборки из репозитория с помощью файла .gitignore.

## 2. Исходные данные и структура проекта

В ходе выполнения последующих работ структура проекта была реорганизована для удобства. Код первой лабораторной работы теперь находится в папке `src/lab1/`.

| Файл | Назначение |
|:-|:-|
| `src/lab1/main_lab1.cpp` | программа, выводящая информацию об окружении |
| `src/lab1/length.h`, `src/lab1/length.cpp` | модуль конвертации длины |
| `CMakeLists.txt` | конфигурация сборки для CMake |
| `.gitignore` | список файлов и папок, исключаемых из репозитория |
| `README.md` | описание проекта |

### 2.1. Исходный код `src/lab1/main_lab1.cpp`
В соответствии с вариантом 1, программа выводит имя и версию компилятора, стандарт языка, тип сборки и разрядность платформы.

```cpp
#include <iostream>
#include <string>

// Объявления функций из других файлов
int RunTestsLab1();

int main(int argc, char* argv[]) {
    // Если программа запущена с аргументом "test" (например, lab1.exe test)
    if (argc > 1 && std::string(argv[1]) == "test") {
        return RunTestsLab1();
    }

    // Если аргументов нет, выводим информацию о компиляторе (как в первой работе)
    std::cout << "Compiler: ";
#if defined(_MSC_VER)
    std::cout << "MSVC " << _MSC_VER << "\n";
#elif defined(__GNUC__)
    std::cout << "GCC " << __GNUC__ << __GNUC_MINOR__ << "\n";
#elif defined(__clang__)
    std::cout << "Clang " << __clang_major__ << "." << __clang_minor__ << "\n";
#else
    std::cout << "Unknown\n";
#endif

    std::cout << "__cplusplus: " << __cplusplus << "\n";

#ifdef NDEBUG
    std::cout << "Build type: Release (NDEBUG is defined)\n";
#else
    std::cout << "Build type: Debug (NDEBUG is not defined)\n";
#endif

    std::cout << "Pointer size: " << sizeof(void*) << " bytes ("
              << sizeof(void*) * 8 << "-bit platform)\n";
    return 0;
}