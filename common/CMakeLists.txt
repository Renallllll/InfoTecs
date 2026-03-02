# Создаём статическую библиотеку из исходников common
add_library(common STATIC
    src/integration_methods.cpp
)

# Пути к заголовкам: PUBLIC — чтобы сервер и клиент тоже их видели
target_include_directories(common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include   # наши .hpp
    ${asio_SOURCE_DIR}/asio/include       # заголовки Asio
    ${cereal_SOURCE_DIR}/include          # заголовки cereal
)

# Подключаем spdlog
target_link_libraries(common PUBLIC spdlog::spdlog)

# На Windows нужно указать минимальную версию WinAPI для Asio
if(WIN32)
    target_compile_definitions(common PUBLIC _WIN32_WINNT=0x0601)
endif()
