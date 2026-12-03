cmake_minimum_required(VERSION 3.10)
project(EnvironmentTest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Собираем исполняемый файл. 
# Обязательно указываем оба .cpp файла, иначе компилятор не увидит MassConverter.
add_executable(EnvironmentTest 
    src/main.cpp 
    src/MassConverter.cpp
)

# Включаем систему тестирования CTest (требование задания)
enable_testing()

# Регистрируем наш тест. 
# CTest запустит EnvironmentTest.exe с аргументом "test".
# Если программа вернет 0 (все тесты прошли), CTest засчитает успех.
add_test(NAME BasicUTRunner COMMAND EnvironmentTest test)