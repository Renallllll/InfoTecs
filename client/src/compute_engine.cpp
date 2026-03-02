/**
 * @file compute_engine.cpp
 * @brief Реализация параллельного вычислителя.
 */

#include "compute_engine.hpp"
#include "integration_methods.hpp"
#include <thread>
#include <vector>
#include <spdlog/spdlog.h>

namespace client {

    ComputeEngine::ComputeEngine(uint32_t core_count)
        : core_count_(core_count)
    {
    }

    double ComputeEngine::compute(const integral::SubTask& task) {
        // Получаем нужный метод интегрирования
        auto integrate = integral::get_integration_method(task.method);

        // Делим отрезок [task.a, task.b] на core_count равных частей
        double sub_size = (task.b - task.a) / static_cast<double>(core_count_);

        std::vector<double>      partial(core_count_, 0.0); // результат каждого потока
        std::vector<std::thread> threads;
        threads.reserve(core_count_);

        for (uint32_t i = 0; i < core_count_; ++i) {
            double sub_a = task.a + i * sub_size;
            // Последний поток берёт остаток до task.b (без ошибок округления)
            double sub_b = (i + 1 == core_count_) ? task.b : sub_a + sub_size;

            // Каждый поток независимо считает свой кусок
            threads.emplace_back([&, i, sub_a, sub_b]() {
                spdlog::debug("[Engine] Thread {} : [{:.6f}, {:.6f}]", i, sub_a, sub_b);
                partial[i] = integrate(sub_a, sub_b, task.step,
                    integral::target_function);
                });
        }

        // Ждём завершения всех потоков
        for (auto& t : threads)
            t.join();

        // Суммируем частичные результаты
        double total = 0.0;
        for (double v : partial)
            total += v;

        spdlog::info("[Engine] Computed = {:.10f} using {} threads",
            total, core_count_);
        return total;
    }

} // namespace client
