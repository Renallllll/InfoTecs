/**
 * @file client.hpp
 * @brief TCP-клиент: соединение с сервером и полный цикл вычислений.
 */
#pragma once

#include <string>
#include <asio.hpp>
#include "compute_engine.hpp"
#include "integral_types.hpp"

namespace client {

    /**
     * @brief Клиент системы интегрирования.
     *
     * Цикл работы:
     *   1. Подключается к серверу
     *   2. Отправляет ClientInfo (число ядер)
     *   3. Получает SubTask
     *   4. Вычисляет через ComputeEngine
     *   5. Отправляет SubResult
     */
    class IntegralClient {
    public:
        /**
         * @brief Конструктор.
         * @param io Контекст Asio.
         * @param host IP или hostname сервера.
         * @param port Порт сервера.
         */
        IntegralClient(asio::io_context& io,
            const std::string& host,
            uint16_t port);

        /// @brief Запускает полный цикл работы клиента (синхронно).
        void run();

    private:
        /// @brief Отправляет framed-сообщение синхронно
        void send_framed(const std::string& data);

        /// @brief Читает framed-сообщение синхронно
        std::string read_framed();

        asio::io_context& io_;
        asio::ip::tcp::socket  socket_;
        std::string            host_;
        uint16_t               port_;
        uint32_t               core_count_; ///< Количество ядер этого клиента
        ComputeEngine          engine_;     ///< Вычислительный движок
    };

} // namespace client
