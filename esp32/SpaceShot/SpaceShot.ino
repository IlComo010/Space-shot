#include <Arduino.h>
#include <esp_system.h>
#include <cstdlib>
#include "src/BoardConfig.h"
#include "src/Display.h"
#include "src/Game.h"
#include "src/Input.h"

namespace {
Game game;
Display display;
Input input;
uint32_t previousMicros = 0;
}

void setup() {
    Serial.begin(115200);
    input.begin();
    display.begin();
    std::srand((unsigned int)esp_random());
    previousMicros = micros();
}

void loop() {
    const uint32_t now = micros();
    const float dt = (now - previousMicros) / 1000000.0f;
    previousMicros = now;

    game.update(dt, input.read());
    display.render(game);
}
