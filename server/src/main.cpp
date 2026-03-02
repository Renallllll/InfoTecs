/**
 * @file main.cpp (server)
 * @brief Точка входа сервера. Запрашивает параметры у пользователя.
 */

#include <iostream>
#include <asio.hpp>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include "server.hpp"
#include "integral_types.hpp"

int main() {
    // Настраиваем цветной логгер в консоль
    auto logger = spdlog::stdout_color_mt("server");
    spdlog::set_default_logger(logger);
    spdlog::set_level(spdlog::level::info);
    spdlog::set_pattern("[%H:%M:%S] [%^%l%$] %v");

    double   a, b, step;
    int      method_choice, num_clients;
    uint16_t port;

    std::cout << "=== Сервер: интегрирование 1/ln(x) ===\n";
    std::cout << "Нижний предел a (> 0, != 1):  "; std::cin >> a;
    std::cout << "Верхний предел b (> a):        "; std::cin >> b;
    std::cout << "Шаг интегрирования:            "; std::cin >> step;
    std::cout << "Метод (0=лев.прям, 1=прав.прям, 2=трапеции, 3=Симпсон): ";
    std::cin >> method_choice;
    std::cout << "Кол-во клиентов:               "; std::cin >> num_clients;
    std::cout << "Порт [например 9000]:          "; std::cin >> port;

    // Базовая проверка входных данных
    if (a <= 0 || b <= 0 || a >= b) {
        spdlog::error("Ошибка: нужно 0 < a < b, оба не равны 1");
        return 1;
    }

    auto method = static_cast<integral::MethodType>(method_choice);

    try {
        asio::io_context io;
        server::IntegralServer srv(io, port, static_cast<size_t>(num_clients));
        srv.run(a, b, step, method);
        io.run(); // запускаем event loop — работаем пока io.stop() не вызовут
    }
    catch (const std::exception& e) {
        spdlog::error("Критическая ошибка: {}", e.what());
        return 1;
    }

    return 0;
}
