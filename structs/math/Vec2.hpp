#ifndef LAB3B_VEC2_HPP
#define LAB3B_VEC2_HPP

#include <array>
#include <cmath>

using namespace std;

struct Vec2 {
    array<float, 2> data{};

    Vec2() = default;

    Vec2(const float a, const float b) : data{a, b} {}

    [[nodiscard]] float x() const {
        return data[0];
    }

    [[nodiscard]] float y() const {
        return data[1];
    }

    float &x() {
        return data[0];
    }

    float &y() {
        return data[1];
    }

    [[nodiscard]] float u() const {
        return data[0];
    }

    [[nodiscard]] float v() const {
        return data[1];
    }

    float &u() {
        return data[0];
    }

    float &v() {
        return data[1];
    }

    [[nodiscard]] bool zero() const {
        return x() == 0 && y() == 0;
    }

    [[nodiscard]] bool inf() const {
        return isinf(x()) || isinf(y());
    }

    [[nodiscard]] Vec2 operator-() const {
        return Vec2{-x(), -y()};
    }

    [[nodiscard]] Vec2 operator+(const Vec2 &other) const {
        return Vec2{x() + other.x(), y() + other.y()};
    }

    Vec2 &operator+=(const Vec2 &other) {
        x() += other.x();
        y() += other.y();
        return *this;
    }

    [[nodiscard]] Vec2 operator-(const Vec2 &other) const {
        return Vec2{x() - other.x(), y() - other.y()};
    }

    Vec2 &operator-=(const Vec2 &other) {
        x() -= other.x();
        y() -= other.y();
        return *this;
    }

    [[nodiscard]] Vec2 operator*(const float scalar) const {
        return Vec2{x() * scalar, y() * scalar};
    }

    Vec2 &operator*=(float scalar) {
        x() *= scalar;
        y() *= scalar;
        return *this;
    }

    [[nodiscard]] Vec2 operator*(const Vec2 &other) const {
        return Vec2{x() * other.x(), y() * other.y()};
    }

    Vec2 &operator*=(const Vec2 &other) {
        x() *= other.x();
        y() *= other.y();
        return *this;
    }

    [[nodiscard]] Vec2 operator/(float scalar) const {
        const float reciprocal = 1.f / scalar;
        return Vec2{x() * reciprocal, y() * reciprocal};
    }

    Vec2 &operator/=(float scalar) {
        const float reciprocal = 1.f / scalar;
        x() *= reciprocal;
        y() *= reciprocal;
        return *this;
    }

    [[nodiscard]] float dot(const Vec2 &other) const {
        return x() * other.x() + y() * other.y();
    }

    [[nodiscard]] float length() const {
        return hypot(x(), y());
    }

    [[nodiscard]] float lengthSquared() const {
        return x() * x() + y() * y();
    }

    [[nodiscard]] Vec2 normalized() const {
        const float len = length();
        return len > 0.0f ? *this / len : Vec2{0, 0};
    }
};

[[nodiscard]] Vec2 operator*(const float scalar, const Vec2 &v) {
    return v * scalar;
}

#endif
