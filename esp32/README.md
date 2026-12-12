# Space-shot for ESP32-S3

Arduino-framework port of the Pygame project for a 240x320 ST7789V2 display. The firmware includes the original PNG art as RGB565 `PROGMEM` data; no filesystem or SD card is needed at runtime.

## Structure

- `platformio.ini` — PlatformIO target and pinned Arduino/library dependencies.
- `include/BoardConfig.h` — hardware pin and button electrical settings; unset values stay disabled.
- `include/Vector2.h` — small vector and rectangle types with Pygame-style overlap checks.
- `include/Game.h`, `src/Game.cpp` — entities, game states, movement, timers, collisions, lives, and full restart.
- `include/Input.h`, `src/Input.cpp` — optional GPIO button input.
- `include/Display.h`, `src/Display.cpp` — ST7789 display setup and drawing.
- `include/Assets.h`, `src/Assets.cpp` — embedded bitmaps.
- `tools/convert_assets.py` — regenerate bitmap data from the repository PNGs using Python's standard library.
- `src/main.cpp` — Arduino setup and frame loop.

## Libraries and tools

Firmware dependencies are declared in `platformio.ini`:

- PlatformIO Espressif32 platform `6.9.0` with the Arduino framework.
- Adafruit GFX Library `1.11.11`.
- Adafruit ST7735 and ST7789 Library `1.10.4`.
- Adafruit BusIO `1.16.1`.

Install PlatformIO Core or the PlatformIO IDE extension. Asset conversion uses Python 3 standard-library modules only; no Pillow dependency is required.

## Hardware configuration required

No display or button pinout is assumed. The default pin values in `include/BoardConfig.h` are `-1`, so the project can compile without starting the display or reading buttons. Before flashing a usable game, verify the pinout for the exact ESP32-S3 N16R8 board and display module, then set the values in `BoardConfig.h`:

- `DISPLAY_SCK_PIN`, `DISPLAY_MOSI_PIN`, optional `DISPLAY_MISO_PIN`, `DISPLAY_CS_PIN`, `DISPLAY_DC_PIN`, and `DISPLAY_RST_PIN`.
- `BUTTON_LEFT_PIN`, `BUTTON_RIGHT_PIN`, and `BUTTON_SHOOT_PIN`.
- `BUTTON_ACTIVE_LEVEL` (`LOW` or `HIGH`) and `BUTTON_INPUT_MODE` (`INPUT`, `INPUT_PULLUP`, or `INPUT_PULLDOWN`) according to the actual button circuit.

The reset pin may remain `-1` if the display reset is wired elsewhere or is not software-controlled. Confirm the panel's SPI mode, voltage compatibility, reset wiring, and orientation from its documentation before use. `setRotation(0)` is the initial portrait orientation; verify it on the actual module.

An alternate build-time configuration can be supplied through PlatformIO `build_flags`, for example `-DDISPLAY_SCK_PIN=<verified GPIO>`; replace each placeholder only with a value verified for your wiring. Do not copy illustrative placeholders as pin assignments.

## Build, upload, and monitor

From this directory, with the correct PlatformIO upload port selected:

```sh
pio run
pio run --target upload
pio device monitor --baud 115200
```

The board profile selects ESP32-S3, 16 MB flash, and octal PSRAM (`qio_opi`) for an N16R8-class module. Check the exact module/board definition if PlatformIO reports a flash or PSRAM mode mismatch.

To regenerate the bitmap header after editing PNG assets, run from the repository root:

```sh
python esp32/tools/convert_assets.py
```

Then rebuild with `pio run` from `esp32/`.

## Port behavior

The initial player position, horizontal movement at 100 px/s, 250 px/s projectiles, 50 px/s enemies, spawn limit, shooting line, twin enemy shots, three lives, and Game Over screen follow the Python version. Frame-count timers are represented as seconds at 60 FPS: the player cooldown is 20/60 s and enemy cooldown is 120/60 s. Collision removals use backward-safe erasure. Pressing shoot in Game Over resets all entities, lives, player position, cooldowns, and game state.

Rendering redraws the full 240x320 background each frame to erase old sprite positions. SPI bandwidth and actual refresh rate should be measured on the target hardware; game movement and cooldowns use elapsed time, so they do not depend on achieving 60 rendered frames per second.
