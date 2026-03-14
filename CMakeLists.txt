cmake_minimum_required(VERSION 3.10)
project(FastListSerialization VERSION 1.0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Экспорт команд компиляции для подсказок IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Оптимизации для Release сборки
if(MSVC)
    add_compile_options(/W4 /O2 /analyze)
else()
    add_compile_options(-Wall -Wextra -O3)
endif()

# Пути к исходникам
set(LIB_SOURCES src/List.cpp src/List.h)

# 1. Основное приложение
add_executable(list_tool src/main.cpp ${LIB_SOURCES})

# 2. Юнит-тесты
add_executable(list_tests tests/tests.cpp ${LIB_SOURCES})

# Чтобы тесты видели хедер из папки src
target_include_directories(list_tests PRIVATE src)