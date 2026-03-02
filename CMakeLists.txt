cmake_minimum_required(VERSION 3.14)
project(IntegralSystem VERSION 1.0.0 LANGUAGES CXX)

# Используем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# FetchContent — скачивает библиотеки автоматически при первой сборке
include(FetchContent)

# -------------------------------------------------------
# Asio — сетевая библиотека (standalone, без Boost)
# -------------------------------------------------------
FetchContent_Declare(asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-28-0
)
FetchContent_MakeAvailable(asio)

# -------------------------------------------------------
# cereal — бинарная сериализация данных
# -------------------------------------------------------
FetchContent_Declare(cereal
    GIT_REPOSITORY https://github.com/USCiLab/cereal.git
    GIT_TAG v1.3.2
)
# Отключаем ненужные части cereal
set(BUILD_TESTS        OFF CACHE BOOL "" FORCE)
set(BUILD_SANDBOX      OFF CACHE BOOL "" FORCE)
set(SKIP_PERFORMANCE_COMPARISON ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(cereal)

# -------------------------------------------------------
# spdlog — быстрое логирование
# -------------------------------------------------------
FetchContent_Declare(spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.13.0
)
FetchContent_MakeAvailable(spdlog)

# -------------------------------------------------------
# GoogleTest — фреймворк для unit-тестов
# -------------------------------------------------------
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Включаем систему тестирования CMake
enable_testing()

# Подключаем все подпроекты
add_subdirectory(common)
add_subdirectory(server)
add_subdirectory(client)
add_subdirectory(tests)
