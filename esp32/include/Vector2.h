#pragma once

struct Vector2 {
    float x = 0.0f;
    float y = 0.0f;

    Vector2() = default;
    Vector2(float xValue, float yValue) : x(xValue), y(yValue) {}
};

struct Rect {
    float x = 0.0f;
    float y = 0.0f;
    int width = 0;
    int height = 0;

    float centerX() const { return x + width / 2.0f; }
    float centerY() const { return y + height / 2.0f; }
    void setCenter(float cx, float cy) { x = cx - width / 2.0f; y = cy - height / 2.0f; }
    bool overlaps(const Rect& other) const {
        return x < other.x + other.width && x + width > other.x &&
               y < other.y + other.height && y + height > other.y;
    }
};
