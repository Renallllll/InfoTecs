/**
 * @file client_session.cpp
 * @brief Реализация сессии клиента — асинхронные чтение/запись через Asio.
 */

#include "client_session.hpp"
#include "serializer.hpp"
#include <spdlog/spdlog.h>

namespace server {

    ClientSession::ClientSession(asio::ip::tcp::socket socket,
        size_t id,
        InfoCallback on_info,
        ResultCallback on_result)
        : socket_(std::move(socket))
        , id_(id)
        , on_info_(std::move(on_info))
        , on_result_(std::move(on_result))
    {
    }

    void ClientSession::start() {
        spdlog::info("[Session {}] Client connected from {}",
            id_, socket_.remote_endpoint().address().to_string());

        // Шаг 1: читаем ClientInfo (сколько ядер у клиента)
        read_framed([self = shared_from_this()](std::string body) {
            auto info = integral::deserialize<integral::ClientInfo>(body);
            spdlog::info("[Session {}] Client reported {} cores",
                self->id_, info.core_count);
            // Уведомляем сервер о новом клиенте
            self->on_info_(self->id_, info);
            });
    }

    void ClientSession::send_task(const integral::SubTask& task) {
        spdlog::info("[Session {}] Sending task [{:.4f}, {:.4f}]",
            id_, task.a, task.b);

        // Сериализуем задачу и отправляем
        write_framed(integral::serialize(task));

        // Шаг 2: ждём результат после отправки задачи
        read_framed([self = shared_from_this()](std::string body) {
            auto result = integral::deserialize<integral::SubResult>(body);
            spdlog::info("[Session {}] Received result = {:.10f}",
                self->id_, result.value);
            // Уведомляем сервер о полученном результате
            self->on_result_(self->id_, result);
            });
    }

    void ClientSession::read_framed(std::function<void(std::string)> handler) {
        // Сначала читаем 4 байта — длину тела
        auto len_buf = std::make_shared<std::array<char, 4>>();
        asio::async_read(socket_, asio::buffer(*len_buf),
            [self = shared_from_this(), len_buf, handler = std::move(handler)]
            (asio::error_code ec, size_t) mutable {
                if (ec) {
                    spdlog::error("[Session {}] Read length error: {}",
                        self->id_, ec.message());
                    return;
                }
                // Декодируем длину и читаем тело
                uint32_t len = integral::decode_length(len_buf->data());
                auto body = std::make_shared<std::string>(len, '\0');
                asio::async_read(self->socket_, asio::buffer(*body),
                    [self, body, handler = std::move(handler)]
                    (asio::error_code ec2, size_t) {
                        if (ec2) {
                            spdlog::error("[Session {}] Read body error: {}",
                                self->id_, ec2.message());
                            return;
                        }
                        handler(std::move(*body)); // передаём тело обработчику
                    });
            });
    }

    void ClientSession::write_framed(const std::string& data) {
        // Пакуем: 4 байта длины + само тело
        uint32_t len = static_cast<uint32_t>(data.size());
        auto frame = std::make_shared<std::string>(
            integral::encode_length(len) + data);

        asio::async_write(socket_, asio::buffer(*frame),
            [self = shared_from_this(), frame]
            (asio::error_code ec, size_t) {
                if (ec)
                    spdlog::error("[Session {}] Write error: {}",
                        self->id_, ec.message());
            });
    }

} // namespace server
