#include "Input.h"
#include <Arduino.h>
#include "BoardConfig.h"

namespace {
bool configuredPin(int pin) { return pin >= 0; }
bool pressed(int pin) {
    if (!configuredPin(pin) || BUTTON_ACTIVE_LEVEL < 0) return false;
    return digitalRead(pin) == BUTTON_ACTIVE_LEVEL;
}
}

void Input::begin() {
    const int pins[] = {BUTTON_LEFT_PIN, BUTTON_RIGHT_PIN, BUTTON_SHOOT_PIN};
    for (int pin : pins) {
        if (configuredPin(pin)) pinMode(pin, BUTTON_INPUT_MODE);
    }
}

InputState Input::read() const {
    return {pressed(BUTTON_LEFT_PIN), pressed(BUTTON_RIGHT_PIN), pressed(BUTTON_SHOOT_PIN)};
}
