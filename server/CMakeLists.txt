add_executable(integral_server
    src/main.cpp
    src/server.cpp
    src/client_session.cpp
    src/task_scheduler.cpp
)

target_include_directories(integral_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Линкуем с нашей общей библиотекой
target_link_libraries(integral_server PRIVATE common spdlog::spdlog)

# Windows: нужна библиотека сокетов
if(WIN32)
    target_link_libraries(integral_server PRIVATE ws2_32)
    target_compile_definitions(integral_server PRIVATE _WIN32_WINNT=0x0601)
endif()
