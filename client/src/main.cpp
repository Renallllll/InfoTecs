/**
 * @file main.cpp (client)
 * @brief Точка входа клиента. Хост и порт передаются аргументами командной строки.
 *
 * Запуск: integral_client <host> <port>
 * Пример: integral_client 127.0.0.1 9000
 */

#include <iostream>
#include <string>
#include <asio.hpp>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include "client.hpp"

int main(int argc, char* argv[]) {
    auto logger = spdlog::stdout_color_mt("client");
    spdlog::set_default_logger(logger);
    spdlog::set_level(spdlog::level::info);
    spdlog::set_pattern("[%H:%M:%S] [%^%l%$] %v");

    // По умолчанию — localhost:9000
    std::string host = "127.0.0.1";
    uint16_t    port = 9000;

    if (argc >= 2) host = argv[1];
    if (argc >= 3) port = static_cast<uint16_t>(std::stoi(argv[2]));

    spdlog::info("[Client] Connecting to {}:{}", host, port);

    try {
        asio::io_context io;
        client::IntegralClient c(io, host, port);
        c.run();
    }
    catch (const std::exception& e) {
        spdlog::error("Критическая ошибка: {}", e.what());
        return 1;
    }

    return 0;
}
