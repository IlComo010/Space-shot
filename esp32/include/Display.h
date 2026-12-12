#pragma once

#include <Adafruit_ST7789.h>

class Game;

class Display {
public:
    Display();
    bool begin();
    void render(const Game& game);
    bool ready() const { return ready_; }

private:
    Adafruit_ST7789 tft_;
    bool ready_ = false;
};
