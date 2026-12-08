#pragma once

struct Vector2
{
    float x;
    float y;

    Vector2() : x(0), y(0) {}
    Vector2(float x, float y) : x(x), y(y) {}
    Vector2(int x, int y) : x(x), y(y) {}

    Vector2 operator+(const Vector2& v) const
    {
        return { x + v.x, y + v.y };
    }

    Vector2 operator-(const Vector2& v) const
    {
        return { x - v.x, y - v.y };
    }

    Vector2 operator*(const Vector2& v) const
    {
        return { x * v.x, y * v.y };
    }

    Vector2& operator+=(const Vector2& v)
    {
        x += v.x;
        y += v.y;

        return *this;
    }

    Vector2& operator-=(const Vector2& v)
    {
        x -= v.x;
        y -= v.y;

        return *this;
    }

    Vector2 operator*(float scalar) const
    {
        return { x * scalar, y * scalar };
    }

    static float Dot(const Vector2 v1, const Vector2 v2);
};
