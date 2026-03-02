/**
 * @file compute_engine.hpp
 * @brief Параллельный вычислитель интеграла на нескольких CPU-ядрах.
 *
 * Получает SubTask → делит отрезок на core_count частей →
 * запускает по одному std::thread на каждую часть →
 * суммирует результаты.
 */
#pragma once

#include "integral_types.hpp"

namespace client {

    /**
     * @brief Вычислительный движок клиента.
     */
    class ComputeEngine {
    public:
        /**
         * @brief Конструктор.
         * @param core_count Количество параллельных потоков.
         */
        explicit ComputeEngine(uint32_t core_count);

        /**
         * @brief Вычисляет значение интеграла для подзадачи.
         * @param task Подзадача с отрезком [a, b] и методом.
         * @return Значение интеграла.
         */
        double compute(const integral::SubTask& task);

    private:
        uint32_t core_count_; ///< Число параллельных потоков
    };

} // namespace client
