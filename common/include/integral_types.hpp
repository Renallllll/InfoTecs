/**
 * @file integral_types.hpp
 * @brief Общие типы данных: задачи, результаты, информация о клиенте.
 *
 * Используется и сервером, и клиентом.
 * Каждая структура умеет сериализоваться через cereal.
 */
#pragma once

#include <cstdint>
#include <cereal/archives/binary.hpp>

namespace integral {

    /**
     * @brief Перечисление доступных методов численного интегрирования.
     */
    enum class MethodType : uint8_t {
        RECTANGLE_LEFT = 0, ///< Метод левых прямоугольников
        RECTANGLE_RIGHT = 1, ///< Метод правых прямоугольников
        TRAPEZOID = 2, ///< Метод трапеций
        SIMPSON = 3  ///< Метод Симпсона (парабол)
    };

    /**
     * @brief Подзадача — часть общего интеграла, отправляемая клиенту.
     */
    struct SubTask {
        double a;           ///< Нижний предел подотрезка
        double b;           ///< Верхний предел подотрезка
        double step;        ///< Шаг интегрирования
        MethodType method;  ///< Какой метод использовать

        /// @brief Метод сериализации для cereal (работает в обе стороны)
        template<class Archive>
        void serialize(Archive& ar) { ar(a, b, step, method); }
    };

    /**
     * @brief Результат вычисления клиента — одно число.
     */
    struct SubResult {
        double value; ///< Значение интеграла на подотрезке

        template<class Archive>
        void serialize(Archive& ar) { ar(value); }
    };

    /**
     * @brief Информация, которую клиент сообщает серверу при подключении.
     */
    struct ClientInfo {
        uint32_t core_count; ///< Сколько CPU-ядер у клиента

        template<class Archive>
        void serialize(Archive& ar) { ar(core_count); }
    };

} // namespace integral
