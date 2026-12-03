#include <iostream>
#include <string>
#include <cmath>        // Для std::fabs (модуль числа)
#include <stdexcept>    // Для std::invalid_argument (исключения)
#include <vector>

// =========================================================================
// БЛОК 1: Конвертер длины (оставлен из первой лабораторной работы)
// =========================================================================
namespace NConverter {
    // Перечисление типов конвертации длины
    enum class EConversionType {
        MillimeterToMeter,
        CentimeterToMeter,
        DecimeterToMeter,
        MeterToKilometer
    };

    // Сама функция конвертации
    double Convert(double in, EConversionType ct) {
        switch (ct) {
            case EConversionType::MillimeterToMeter: return in / 1000.0;
            case EConversionType::CentimeterToMeter: return in / 100.0;
            case EConversionType::DecimeterToMeter: return in / 10.0;
            case EConversionType::MeterToKilometer: return in / 1000.0;
        }
        return 0.0;
    }
}

// =========================================================================
// БЛОК 2: Конвертер массы (добавлен во второй лабораторной)
// Подключаем заголовочный файл, который мы создали в папке src
// =========================================================================
#include "MassConverter.h"

// =========================================================================
// БЛОК 3: Информация о компиляторе (твой код из первой работы)
// =========================================================================
static const char* compilerName() {
#if defined(_MSC_VER)
    return "MSVC";
#elif defined(__clang__)
    return "Clang";
#elif defined(__GNUC__)
    return "GCC";
#else
    return "Unknown";
#endif
}

static long compilerVersion() {
#if defined(_MSC_VER)
    return _MSC_VER;
#elif defined(__clang__)
    return __clang_major__ * 100 + __clang_minor__;
#elif defined(__GNUC__)
    return __GNUC__ * 100 + __GNUC_MINOR__;
#else
    return 0;
#endif
}

static const char* cppStandard() {
    switch (__cplusplus) {
        case 199711L: return "C++98";
        case 201103L: return "C++11";
        case 201402L: return "C++14";
        case 201703L: return "C++17";
        case 202002L: return "C++20";
        default: return "Unknown";
    }
}

// =========================================================================
// БЛОК 4: Тесты
// =========================================================================

// Вспомогательная функция для сравнения чисел с плавающей точкой (double).
// Мы не можем сравнивать их через ==, поэтому сравниваем с точностью до 1e-9.
bool IsEqual(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

// --- Тесты для конвертера длины ---
// Каждая функция возвращает 0, если тест пройден, и 1, если провален.
int TestMillimeterToMeter() { return IsEqual(NConverter::Convert(1500., NConverter::EConversionType::MillimeterToMeter), 1.5) ? 0 : 1; }
int TestCentimeterToMeter() { return IsEqual(NConverter::Convert(150., NConverter::EConversionType::CentimeterToMeter), 1.5) ? 0 : 1; }
int TestDecimeterToMeter() { return IsEqual(NConverter::Convert(15., NConverter::EConversionType::DecimeterToMeter), 1.5) ? 0 : 1; }
int TestMeterToKilometer() { return IsEqual(NConverter::Convert(1500., NConverter::EConversionType::MeterToKilometer), 1.5) ? 0 : 1; }
int TestLengthZero() { return IsEqual(NConverter::Convert(0., NConverter::EConversionType::MillimeterToMeter), 0.0) ? 0 : 1; }

// --- Тесты для конвертера массы (по заданию Варианта 1) ---
int TestMilligramToKilogram() { return IsEqual(NMassConverter::Convert(500000.0, NMassConverter::EMassConversionType::MilligramToKilogram), 0.5) ? 0 : 1; }
int TestGramToKilogram() { return IsEqual(NMassConverter::Convert(2500.0, NMassConverter::EMassConversionType::GramToKilogram), 2.5) ? 0 : 1; }
int TestKilogramToTon() { return IsEqual(NMassConverter::Convert(3000.0, NMassConverter::EMassConversionType::KilogramToTon), 3.0) ? 0 : 1; }
int TestTonToKilogram() { return IsEqual(NMassConverter::Convert(1.2, NMassConverter::EMassConversionType::TonToKilogram), 1200.0) ? 0 : 1; }
int TestPoundToKilogram() { return IsEqual(NMassConverter::Convert(10.0, NMassConverter::EMassConversionType::PoundToKilogram), 4.5359237) ? 0 : 1; }
int TestMassZeroInput() { return IsEqual(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::GramToKilogram), 0.0) ? 0 : 1; }

// Тест на отрицательное значение (должно выбрасываться исключение)
int TestMassNegativeInput() {
    try {
        NMassConverter::Convert(-1.0, NMassConverter::EMassConversionType::GramToKilogram);
        return 1; // Если исключение не выбросилось, тест провален
    } catch (const std::invalid_argument&) {
        return 0; // Исключение поймано, тест пройден
    }
}

// Тест на неподдерживаемый тип конвертации
int TestMassUnsupportedType() {
    try {
        // Принудительно передаем несуществующий тип (999)
        NMassConverter::Convert(1.0, static_cast<NMassConverter::EMassConversionType>(999));
        return 1;
    } catch (const std::invalid_argument&) {
        return 0;
    }
}

// Функция, которая запускает все тесты подряд и выводит результат
void RunAllTests() {
    bool failed = false;
    
    // Лямбда-функция (безымянная функция) для красивого вывода.
    // Она принимает имя теста и указатель на функцию теста.
    auto run = [&](const std::string& name, int (*func)()) {
        if (func() != 0) {
            std::cout << "FAILED: " << name << "\n"; // Если вернулся 1 - провал
            failed = true;
        } else {
            std::cout << "PASSED: " << name << "\n"; // Если вернулся 0 - успех
        }
    };

    // Вызываем тесты длины
    run("TestMillimeterToMeter", TestMillimeterToMeter);
    run("TestCentimeterToMeter", TestCentimeterToMeter);
    run("TestDecimeterToMeter", TestDecimeterToMeter);
    run("TestMeterToKilometer", TestMeterToKilometer);
    run("TestLengthZero", TestLengthZero);
    
    // Вызываем тесты массы
    run("TestMilligramToKilogram", TestMilligramToKilogram);
    run("TestGramToKilogram", TestGramToKilogram);
    run("TestKilogramToTon", TestKilogramToTon);
    run("TestTonToKilogram", TestTonToKilogram);
    run("TestPoundToKilogram", TestPoundToKilogram);
    run("TestMassZeroInput", TestMassZeroInput);
    run("TestMassNegativeInput", TestMassNegativeInput);
    run("TestMassUnsupportedType", TestMassUnsupportedType);

    // Проверяем, был ли хоть один провал, и завершаем программу с нужным кодом
    if (failed) {
        std::cout << "\n[!] Some tests FAILED.\n";
        exit(1); // Код 1 означает ошибку (требование CTest)
    } else {
        std::cout << "\n[+] All tests PASSED.\n";
        exit(0); // Код 0 означает успех
    }
}

// =========================================================================
// БЛОК 5: Главная функция (main)
// =========================================================================
int main(int argc, char* argv[]) {
    // Если программа запущена с аргументом "test" (например, EnvironmentTest.exe test)
    if (argc > 1 && std::string(argv[1]) == "test") {
        RunAllTests();
    }

    // Если программа запущена с аргументом "--mode mass" (требование варианта)
    if (argc > 2 && std::string(argv[1]) == "--mode" && std::string(argv[2]) == "mass") {
        if (argc > 3) {
            try {
                double val = std::stod(argv[3]); // Превращаем строку в число
                std::cout << "Mass result: " << NMassConverter::Convert(val, NMassConverter::EMassConversionType::GramToKilogram) << " kg\n";
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        } else {
            std::cout << "Usage: app --mode mass <value>\n";
        }
        return 0;
    }

    // Если аргументов нет, выводим информацию о компиляторе (как в первой работе)
    std::cout << "Compiler: " << compilerName() << " " << compilerVersion() << "\n";
    std::cout << "__cplusplus: " << __cplusplus << " (" << cppStandard() << ")\n";
#ifdef NDEBUG
    std::cout << "Build type: Release (NDEBUG is defined)\n";
#else
    std::cout << "Build type: Debug (NDEBUG is not defined)\n";
#endif
    if (sizeof(void*) == 8)
        std::cout << "Pointer size: 8 bytes (64-bit platform)\n";
    else
        std::cout << "Pointer size: 4 bytes (32-bit platform)\n";

    return 0;
}