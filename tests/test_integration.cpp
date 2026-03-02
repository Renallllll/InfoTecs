/**
 * @file test_integration.cpp
 * @brief Unit-тесты: методы интегрирования, целевая функция, сериализация.
 */

#include <gtest/gtest.h>
#include "integration_methods.hpp"
#include "serializer.hpp"
#include <cmath>

using namespace integral;

// -------------------------------------------------------
// Тесты целевой функции
// -------------------------------------------------------

/// f(e) = 1/ln(e) = 1/1 = 1
TEST(TargetFunction, CorrectValueAtE) {
    EXPECT_NEAR(target_function(std::exp(1.0)), 1.0, 1e-9);
}

/// При x=1 бросает исключение (ln(1)=0)
TEST(TargetFunction, ThrowsAtOne) {
    EXPECT_THROW(target_function(1.0), std::domain_error);
}

/// При x<=0 бросает исключение
TEST(TargetFunction, ThrowsAtZero) {
    EXPECT_THROW(target_function(0.0), std::domain_error);
}

// -------------------------------------------------------
// Тесты методов интегрирования
// -------------------------------------------------------

/// Трапеции и Симпсон дают близкие результаты на одном отрезке
TEST(Integration, TrapezoidAndSimpsonClose) {
    double a = 2.0, b = 4.0, step = 1e-4;
    double trap = integrate_trapezoid(a, b, step, target_function);
    double simp = integrate_simpson(a, b, step, target_function);
    EXPECT_NEAR(trap, simp, 1e-4);
}

/// При малом шаге левые и правые прямоугольники сходятся
TEST(Integration, LeftRightConvergeAtSmallStep) {
    double a = 2.0, b = 3.0, step = 1e-5;
    double left = integrate_rectangle_left(a, b, step, target_function);
    double right = integrate_rectangle_right(a, b, step, target_function);
    EXPECT_NEAR(left, right, 1e-3);
}

/// Интеграл на нулевом отрезке равен нулю
TEST(Integration, ZeroOnEmptyInterval) {
    EXPECT_DOUBLE_EQ(integrate_trapezoid(3.0, 3.0, 0.01, target_function), 0.0);
}

// -------------------------------------------------------
// Тесты сериализации
// -------------------------------------------------------

/// SubTask сохраняется и восстанавливается без потерь
TEST(Serializer, SubTaskRoundTrip) {
    SubTask original{ 2.0, 5.0, 0.001, MethodType::SIMPSON };

    auto data = serialize(original);
    auto restored = deserialize<SubTask>(data);

    EXPECT_DOUBLE_EQ(original.a, restored.a);
    EXPECT_DOUBLE_EQ(original.b, restored.b);
    EXPECT_DOUBLE_EQ(original.step, restored.step);
    EXPECT_EQ(original.method, restored.method);
}

/// SubResult сохраняется и восстанавливается без потерь
TEST(Serializer, SubResultRoundTrip) {
    SubResult original{ 3.14159265 };
    auto data = serialize(original);
    auto restored = deserialize<SubResult>(data);
    EXPECT_DOUBLE_EQ(original.value, restored.value);
}
