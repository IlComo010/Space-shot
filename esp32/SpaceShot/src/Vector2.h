#pragma once

struct Vector2 {
    float x = 0.0f;
    float y = 0.0f;

    Vector2() = default;
    Vector2(float xValue, float yValue) : x(xValue), y(yValue) {}
};

struct Rect {
    float x;
    float y;
    int width;
    int height;

    Rect() : x(0.0f), y(0.0f), width(0), height(0) {}
    Rect(float left, float top, int w, int h) : x(left), y(top), width(w), height(h) {}

    float centerX() const { return x + width / 2.0f; }
    float centerY() const { return y + height / 2.0f; }
    void setCenter(float cx, float cy) { x = cx - width / 2.0f; y = cy - height / 2.0f; }
    bool overlaps(const Rect& other) const {
        return x < other.x + other.width && x + width > other.x &&
               y < other.y + other.height && y + height > other.y;
    }
};
