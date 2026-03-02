/**
 * @file server.hpp
 * @brief Основной класс TCP-сервера.
 *
 * Алгоритм работы:
 *   1. Слушает входящие подключения
 *   2. Ждёт пока подключатся все ожидаемые клиенты
 *   3. Раздаёт подзадачи через TaskScheduler
 *   4. Собирает результаты и выводит итог
 */
#pragma once

#include <asio.hpp>
#include <vector>
#include <mutex>
#include <atomic>
#include "client_session.hpp"
#include "task_scheduler.hpp"
#include "integral_types.hpp"

namespace server {

    /**
     * @brief Сервер распределённого интегрирования.
     */
    class IntegralServer {
    public:
        /**
         * @brief Конструктор.
         * @param io Контекст Asio (управляет асинхронными операциями).
         * @param port Порт для прослушивания.
         * @param expected_clients Сколько клиентов ждём перед стартом.
         */
        IntegralServer(asio::io_context& io,
            uint16_t port,
            size_t expected_clients);

        /**
         * @brief Устанавливает параметры задачи и запускает приём соединений.
         * @param a Нижний предел.
         * @param b Верхний предел.
         * @param step Шаг.
         * @param method Метод интегрирования.
         */
        void run(double a, double b, double step, integral::MethodType method);

    private:
        void accept_next();   ///< Ждёт следующего входящего соединения
        void dispatch_tasks();///< Раздаёт подзадачи всем клиентам

        /// Коллбэк: клиент прислал свои данные (сколько ядер)
        void on_client_info(size_t id, integral::ClientInfo info);

        /// Коллбэк: клиент прислал результат вычисления
        void on_client_result(size_t id, integral::SubResult result);

        asio::io_context& io_;
        asio::ip::tcp::acceptor   acceptor_;
        size_t                    expected_clients_;

        double                    a_, b_, step_;
        integral::MethodType      method_;

        std::vector<std::shared_ptr<ClientSession>> sessions_;
        std::vector<ClientSlot>                     client_slots_;
        std::mutex                                  mutex_;

        std::atomic<size_t>  info_received_{ 0 };    ///< Сколько клиентов зарегистрировалось
        std::atomic<size_t>  results_received_{ 0 }; ///< Сколько результатов получено
        double               total_result_{ 0.0 };   ///< Накопленный итог
    };

} // namespace server
