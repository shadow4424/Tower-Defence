#pragma once
#include <cmath>

namespace td {

/// Lightweight 2D float vector used for all world-space positions, directions, and velocities.
struct Vec2 {
    float x{0.f}, y{0.f};

    Vec2 operator+(Vec2 o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(Vec2 o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
    Vec2& operator+=(Vec2 o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(Vec2 o) { x -= o.x; y -= o.y; return *this; }
    bool operator==(Vec2 o) const { return x == o.x && y == o.y; }

    float lengthSq() const { return x * x + y * y; }
    float length()   const { return std::sqrt(lengthSq()); }

    /// Returns a unit vector in the same direction; returns {0,0} for the zero vector.
    Vec2  normalized() const {
        float l = length();
        return (l > 0.f) ? Vec2{x / l, y / l} : Vec2{0.f, 0.f};
    }

    static float distance(Vec2 a, Vec2 b) { return (b - a).length(); }
};

} // namespace td
