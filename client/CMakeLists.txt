add_executable(integral_client
    src/main.cpp
    src/client.cpp
    src/compute_engine.cpp
)

target_include_directories(integral_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(integral_client PRIVATE common spdlog::spdlog)

if(WIN32)
    target_link_libraries(integral_client PRIVATE ws2_32)
    target_compile_definitions(integral_client PRIVATE _WIN32_WINNT=0x0601)
endif()
