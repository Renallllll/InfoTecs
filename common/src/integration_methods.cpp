/**
 * @file integration_methods.cpp
 * @brief Реализация методов численного интегрирования.
 */

#include "integration_methods.hpp"
#include <cmath>
#include <stdexcept>

namespace integral {

    // -------------------------------------------------------
    // Целевая функция f(x) = 1 / ln(x)
    // -------------------------------------------------------
    double target_function(double x) {
        if (x <= 0.0)
            throw std::domain_error("x must be > 0");

        double ln_x = std::log(x);

        // ln(1) = 0 — деление на ноль недопустимо
        if (std::abs(ln_x) < 1e-15)
            throw std::domain_error("x too close to 1, ln(x) ~ 0");

        return 1.0 / ln_x;
    }

    // -------------------------------------------------------
    // Метод левых прямоугольников
    // Площадь = f(левый край) * ширина шага
    // -------------------------------------------------------
    double integrate_rectangle_left(double a, double b, double step,
        const std::function<double(double)>& f) {
        double result = 0.0;

        // Идём по отрезку с шагом step
        for (double x = a; x + step <= b; x += step)
            result += f(x) * step;

        // Остаток — последний неполный шаг
        double last = a + std::floor((b - a) / step) * step;
        if (last < b)
            result += f(last) * (b - last);

        return result;
    }

    // -------------------------------------------------------
    // Метод правых прямоугольников
    // Площадь = f(правый край) * ширина шага
    // -------------------------------------------------------
    double integrate_rectangle_right(double a, double b, double step,
        const std::function<double(double)>& f) {
        double result = 0.0;

        // Начинаем с первого правого края (a + step)
        for (double x = a + step; x <= b; x += step)
            result += f(x) * step;

        return result;
    }

    // -------------------------------------------------------
    // Метод трапеций
    // Площадь = (f(лево) + f(право)) / 2 * ширина
    // -------------------------------------------------------
    double integrate_trapezoid(double a, double b, double step,
        const std::function<double(double)>& f) {
        double result = 0.0;
        double x = a;

        while (x + step <= b) {
            // Площадь трапеции между x и x+step
            result += (f(x) + f(x + step)) * step / 2.0;
            x += step;
        }

        // Последний неполный сегмент
        if (x < b)
            result += (f(x) + f(b)) * (b - x) / 2.0;

        return result;
    }

    // -------------------------------------------------------
    // Метод Симпсона (парабол)
    // Самый точный: аппроксимирует кривую параболами
    // Формула: h/3 * (f0 + 4f1 + 2f2 + 4f3 + ... + fn)
    // -------------------------------------------------------
    double integrate_simpson(double a, double b, double step,
        const std::function<double(double)>& f) {
        // Количество интервалов должно быть чётным
        long long n = std::max(2LL, static_cast<long long>((b - a) / step));
        if (n % 2 != 0) ++n;

        double h = (b - a) / static_cast<double>(n);

        // Крайние точки входят с коэффициентом 1
        double result = f(a) + f(b);

        for (long long i = 1; i < n; ++i) {
            double x = a + i * h;
            // Нечётные индексы — коэффициент 4, чётные — 2
            result += (i % 2 == 0 ? 2.0 : 4.0) * f(x);
        }

        return result * h / 3.0;
    }

    // -------------------------------------------------------
    // Фабрика: возвращает нужную функцию по типу метода
    // -------------------------------------------------------
    std::function<double(double, double, double,
        const std::function<double(double)>&)>
        get_integration_method(MethodType method) {
        switch (method) {
        case MethodType::RECTANGLE_LEFT:  return integrate_rectangle_left;
        case MethodType::RECTANGLE_RIGHT: return integrate_rectangle_right;
        case MethodType::TRAPEZOID:       return integrate_trapezoid;
        case MethodType::SIMPSON:         return integrate_simpson;
        default:                          return integrate_trapezoid;
        }
    }

} // namespace integral
