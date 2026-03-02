/**
 * @file integration_methods.hpp
 * @brief Объявления методов численного интегрирования функции 1/ln(x).
 */
#pragma once

#include <functional>
#include "integral_types.hpp"

namespace integral {

    /**
     * @brief Целевая функция: f(x) = 1 / ln(x).
     * @param x Аргумент. Требования: x > 0, x != 1.
     * @return Значение 1/ln(x).
     * @throw std::domain_error Если x <= 0 или x слишком близко к 1.
     */
    double target_function(double x);

    /**
     * @brief Метод левых прямоугольников.
     * @param a Нижний предел.
     * @param b Верхний предел.
     * @param step Шаг.
     * @param f Интегрируемая функция.
     * @return Приближённое значение интеграла.
     */
    double integrate_rectangle_left(double a, double b, double step,
        const std::function<double(double)>& f);

    /**
     * @brief Метод правых прямоугольников.
     */
    double integrate_rectangle_right(double a, double b, double step,
        const std::function<double(double)>& f);

    /**
     * @brief Метод трапеций — точнее прямоугольников.
     */
    double integrate_trapezoid(double a, double b, double step,
        const std::function<double(double)>& f);

    /**
     * @brief Метод Симпсона (парабол) — самый точный из четырёх.
     */
    double integrate_simpson(double a, double b, double step,
        const std::function<double(double)>& f);

    /**
     * @brief Возвращает нужный метод интегрирования по типу.
     * @param method Тип метода из enum MethodType.
     * @return Функция с сигнатурой (a, b, step, f) → double.
     */
    std::function<double(double, double, double,
        const std::function<double(double)>&)>
        get_integration_method(MethodType method);

} // namespace integral
