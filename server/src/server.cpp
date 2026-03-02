/**
 * @file server.cpp
 * @brief Реализация основного класса сервера.
 */

#include "server.hpp"
#include <iostream>
#include <spdlog/spdlog.h>

namespace server {

    IntegralServer::IntegralServer(asio::io_context& io,
        uint16_t port,
        size_t expected_clients)
        : io_(io)
        , acceptor_(io, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
        , expected_clients_(expected_clients)
    {
    }

    void IntegralServer::run(double a, double b, double step,
        integral::MethodType method) {
        a_ = a; b_ = b; step_ = step; method_ = method;
        spdlog::info("[Server] Port: {}, waiting for {} client(s)...",
            acceptor_.local_endpoint().port(), expected_clients_);
        accept_next(); // начинаем принимать подключения
    }

    void IntegralServer::accept_next() {
        acceptor_.async_accept(
            [this](asio::error_code ec, asio::ip::tcp::socket socket) {
                if (ec) {
                    spdlog::error("[Server] Accept error: {}", ec.message());
                    return;
                }

                std::lock_guard<std::mutex> lock(mutex_);
                size_t id = sessions_.size();

                // Создаём сессию для нового клиента
                auto session = std::make_shared<ClientSession>(
                    std::move(socket), id,
                    [this](size_t sid, integral::ClientInfo info) {
                        on_client_info(sid, info);
                    },
                    [this](size_t sid, integral::SubResult result) {
                        on_client_result(sid, result);
                    });

                sessions_.push_back(session);
                session->start(); // начинаем читать ClientInfo

                // Если ещё не все пришли — ждём следующего
                if (sessions_.size() < expected_clients_)
                    accept_next();
            });
    }

    void IntegralServer::on_client_info(size_t id, integral::ClientInfo info) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (client_slots_.size() <= id)
                client_slots_.resize(id + 1, { 1 });
            client_slots_[id] = { info.core_count };
        }

        // Когда все клиенты зарегистрировались — раздаём задачи
        if (++info_received_ == expected_clients_) {
            spdlog::info("[Server] All {} clients ready, dispatching...",
                expected_clients_);
            dispatch_tasks();
        }
    }

    void IntegralServer::dispatch_tasks() {
        std::lock_guard<std::mutex> lock(mutex_);

        // Планировщик делит отрезок пропорционально ядрам клиентов
        auto tasks = TaskScheduler::split(a_, b_, step_, method_, client_slots_);

        for (size_t i = 0; i < sessions_.size(); ++i)
            sessions_[i]->send_task(tasks[i]);
    }

    void IntegralServer::on_client_result(size_t /*id*/, integral::SubResult result) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            total_result_ += result.value; // суммируем частичные результаты
        }

        // Когда получили все результаты — выводим итог
        if (++results_received_ == expected_clients_) {
            spdlog::info("[Server] All results received!");
            spdlog::info("[Server] Integral 1/ln(x) on [{:.6f}, {:.6f}] = {:.10f}",
                a_, b_, total_result_);

            std::cout << "\n╔══════════════════════════════════════════╗\n";
            std::cout << "║         РЕЗУЛЬТАТ ИНТЕГРИРОВАНИЯ         ║\n";
            std::cout << "╠══════════════════════════════════════════╣\n";
            std::cout << "║  ∫ 1/ln(x) на [" << a_ << ", " << b_ << "]\n";
            std::cout << "║  Результат = " << total_result_ << "\n";
            std::cout << "╚══════════════════════════════════════════╝\n\n";

            io_.stop(); // завершаем работу сервера
        }
    }

} // namespace server
