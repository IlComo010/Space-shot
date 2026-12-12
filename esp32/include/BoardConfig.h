#pragma once

#include <stdint.h>

// Set these only after checking the wiring and the exact ESP32-S3 board variant.
// -1 leaves the peripheral disabled; firmware still compiles and reports the issue.
#ifndef DISPLAY_SCK_PIN
#define DISPLAY_SCK_PIN -1
#endif
#ifndef DISPLAY_MOSI_PIN
#define DISPLAY_MOSI_PIN -1
#endif
#ifndef DISPLAY_MISO_PIN
#define DISPLAY_MISO_PIN -1
#endif
#ifndef DISPLAY_CS_PIN
#define DISPLAY_CS_PIN -1
#endif
#ifndef DISPLAY_DC_PIN
#define DISPLAY_DC_PIN -1
#endif
#ifndef DISPLAY_RST_PIN
#define DISPLAY_RST_PIN -1
#endif

#ifndef BUTTON_LEFT_PIN
#define BUTTON_LEFT_PIN -1
#endif
#ifndef BUTTON_RIGHT_PIN
#define BUTTON_RIGHT_PIN -1
#endif
#ifndef BUTTON_SHOOT_PIN
#define BUTTON_SHOOT_PIN -1
#endif

// Configure the electrical level and input mode to match the verified circuit.
// Leave BUTTON_ACTIVE_LEVEL as -1 until the button wiring is known.
#ifndef BUTTON_ACTIVE_LEVEL
#define BUTTON_ACTIVE_LEVEL -1
#endif
#ifndef BUTTON_INPUT_MODE
#define BUTTON_INPUT_MODE INPUT
#endif

namespace Config {
constexpr int ScreenWidth = 240;
constexpr int ScreenHeight = 320;
constexpr int TargetFps = 60;
constexpr float PlayerSpeed = 100.0f;
constexpr float ProjectileSpeed = 250.0f;
constexpr float EnemySpeed = 50.0f;
constexpr float PlayerShotCooldownSeconds = 20.0f / TargetFps;
constexpr float EnemyShotCooldownSeconds = 120.0f / TargetFps;
constexpr int InitialLives = 3;
constexpr int ShootingLineY = 64;
constexpr uint16_t TransparentColor = 0xF81F; // RGB565 magenta, reserved by asset conversion.
}
