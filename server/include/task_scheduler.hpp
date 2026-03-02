/**
 * @file task_scheduler.hpp
 * @brief Планировщик задач: делит отрезок интегрирования между клиентами.
 *
 * Пример: клиент А имеет 4 ядра, клиент Б — 2 ядра.
 * Итого 6 ядер. Клиент А получит 4/6 отрезка, Б — 2/6.
 */
#pragma once

#include <vector>
#include "integral_types.hpp"

namespace server {

    /**
     * @brief Данные о подключённом клиенте для планировщика.
     */
    struct ClientSlot {
        uint32_t core_count; ///< Число ядер CPU клиента
    };

    /**
     * @brief Планировщик задач интегрирования.
     */
    class TaskScheduler {
    public:
        /**
         * @brief Разбивает задачу на подзадачи пропорционально ядрам клиентов.
         * @param a Нижний предел.
         * @param b Верхний предел.
         * @param step Шаг интегрирования.
         * @param method Метод интегрирования.
         * @param clients Список клиентов с числом их ядер.
         * @return Вектор подзадач — по одной на каждого клиента.
         */
        static std::vector<integral::SubTask> split(
            double a, double b, double step,
            integral::MethodType method,
            const std::vector<ClientSlot>& clients);
    };

} // namespace server
