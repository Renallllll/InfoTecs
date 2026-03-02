/**
 * @file client_session.hpp
 * @brief Сессия одного клиента: обёртка над TCP-сокетом.
 *
 * Протокол работы:
 *   1. Клиент подключается → сессия читает ClientInfo
 *   2. Сервер вызывает send_task() → сессия отправляет SubTask
 *   3. Сессия читает SubResult и вызывает коллбэк on_result_
 */
#pragma once

#include <asio.hpp>
#include <memory>
#include <functional>
#include <string>
#include "integral_types.hpp"

namespace server {

    /**
     * @brief Сессия одного TCP-клиента.
     *
     * Наследует enable_shared_from_this — нужно чтобы объект
     * не удалился пока асинхронная операция ещё выполняется.
     */
    class ClientSession : public std::enable_shared_from_this<ClientSession> {
    public:
        /// Коллбэк вызываемый когда пришёл результат от клиента
        using ResultCallback = std::function<void(size_t, integral::SubResult)>;
        /// Коллбэк вызываемый когда пришла информация о клиенте
        using InfoCallback = std::function<void(size_t, integral::ClientInfo)>;

        /**
         * @brief Конструктор.
         * @param socket TCP-сокет этого клиента.
         * @param id Порядковый номер клиента (0, 1, 2...).
         * @param on_info Коллбэк при получении ClientInfo.
         * @param on_result Коллбэк при получении SubResult.
         */
        ClientSession(asio::ip::tcp::socket socket,
            size_t id,
            InfoCallback on_info,
            ResultCallback on_result);

        /// @brief Запускает асинхронное чтение ClientInfo.
        void start();

        /**
         * @brief Отправляет подзадачу клиенту.
         * @param task Подзадача для вычисления.
         */
        void send_task(const integral::SubTask& task);

        /// @return Идентификатор сессии.
        size_t id() const { return id_; }

    private:
        /// @brief Асинхронно читает framed-сообщение (4 байта длины + тело)
        void read_framed(std::function<void(std::string)> handler);

        /// @brief Асинхронно отправляет framed-сообщение
        void write_framed(const std::string& data);

        asio::ip::tcp::socket socket_;
        size_t                id_;
        InfoCallback          on_info_;
        ResultCallback        on_result_;
    };

} // namespace server
