/**
 * @file task_scheduler.cpp
 * @brief Реализация планировщика задач.
 */

#include "task_scheduler.hpp"
#include <spdlog/spdlog.h>

namespace server {

    std::vector<integral::SubTask> TaskScheduler::split(
        double a, double b, double step,
        integral::MethodType method,
        const std::vector<ClientSlot>& clients)
    {
        // Суммируем все ядра всех клиентов
        uint32_t total_cores = 0;
        for (const auto& c : clients)
            total_cores += c.core_count;

        std::vector<integral::SubTask> tasks;
        tasks.reserve(clients.size());

        double range = b - a;
        double cursor = a; // текущая левая граница следующей подзадачи

        for (size_t i = 0; i < clients.size(); ++i) {
            // Доля этого клиента = его ядра / всего ядер
            double fraction = static_cast<double>(clients[i].core_count)
                / static_cast<double>(total_cores);

            // Последний клиент получает остаток до b (без накопления ошибок округления)
            double sub_b = (i + 1 == clients.size()) ? b : cursor + fraction * range;

            tasks.push_back({ cursor, sub_b, step, method });

            spdlog::info("[Scheduler] Client {} ({} cores): [{:.6f}, {:.6f}]",
                i, clients[i].core_count, cursor, sub_b);

            cursor = sub_b; // следующий начинается там, где закончился этот
        }

        return tasks;
    }

} // namespace server
