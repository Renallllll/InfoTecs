/**
 * @file client.cpp
 * @brief Реализация TCP-клиента.
 */

#include "client.hpp"
#include "serializer.hpp"
#include <spdlog/spdlog.h>
#include <thread>

namespace client {

    IntegralClient::IntegralClient(asio::io_context& io,
        const std::string& host,
        uint16_t port)
        : io_(io)
        , socket_(io)
        , host_(host)
        , port_(port)
        // hardware_concurrency() возвращает реальное число ядер CPU
        , core_count_(std::max(1u, std::thread::hardware_concurrency()))
        , engine_(core_count_)
    {
    }

    void IntegralClient::run() {
        // --- Шаг 1: Подключаемся к серверу ---
        asio::ip::tcp::resolver resolver(io_);
        auto endpoints = resolver.resolve(host_, std::to_string(port_));
        asio::connect(socket_, endpoints);
        spdlog::info("[Client] Connected to {}:{}", host_, port_);

        // --- Шаг 2: Сообщаем серверу сколько у нас ядер ---
        integral::ClientInfo info{ core_count_ };
        spdlog::info("[Client] Reporting {} CPU cores", core_count_);
        send_framed(integral::serialize(info));

        // --- Шаг 3: Получаем подзадачу ---
        auto task = integral::deserialize<integral::SubTask>(read_framed());
        spdlog::info("[Client] Task received: [{:.6f}, {:.6f}], step={:.8f}",
            task.a, task.b, task.step);

        // --- Шаг 4: Вычисляем параллельно на всех ядрах ---
        integral::SubResult result{ engine_.compute(task) };

        // --- Шаг 5: Отправляем результат серверу ---
        spdlog::info("[Client] Sending result = {:.10f}", result.value);
        send_framed(integral::serialize(result));

        spdlog::info("[Client] Done.");
    }

    void IntegralClient::send_framed(const std::string& data) {
        uint32_t len = static_cast<uint32_t>(data.size());
        // Пакет = 4 байта длины + тело
        std::string frame = integral::encode_length(len) + data;
        asio::write(socket_, asio::buffer(frame));
    }

    std::string IntegralClient::read_framed() {
        // Читаем 4 байта длины
        char len_buf[4];
        asio::read(socket_, asio::buffer(len_buf, 4));
        uint32_t len = integral::decode_length(len_buf);

        // Читаем тело нужной длины
        std::string body(len, '\0');
        asio::read(socket_, asio::buffer(body));
        return body;
    }

} // namespace client
