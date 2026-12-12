#include "Display.h"
#include "BoardConfig.h"
#include "Assets.h"
#include "Game.h"
#include <SPI.h>

namespace {
void drawSprite(Adafruit_ST7789& tft, int x, int y, const uint16_t* pixels,
                int width, int height) {
    tft.startWrite();
    for (int row = 0; row < height; ++row) {
        const int screenY = y + row;
        if (screenY < 0 || screenY >= Config::ScreenHeight) continue;
        int col = 0;
        while (col < width) {
            int runStart = col;
            while (runStart < width &&
                   (x + runStart < 0 || x + runStart >= Config::ScreenWidth ||
                    pgm_read_word(&pixels[row * width + runStart]) == Config::TransparentColor)) {
                ++runStart;
            }
            if (runStart >= width) break;

            uint16_t run[32]; // All current game sprites are at most 32 pixels wide.
            int runLength = 0;
            col = runStart;
            while (col < width && x + col >= 0 && x + col < Config::ScreenWidth) {
                const uint16_t color = pgm_read_word(&pixels[row * width + col]);
                if (color == Config::TransparentColor) break;
                run[runLength++] = color;
                ++col;
            }
            tft.setAddrWindow(x + runStart, screenY, runLength, 1);
            tft.writePixels(run, runLength);
        }
    }
    tft.endWrite();
}
}

Display::Display()
    : tft_(&SPI, DISPLAY_CS_PIN, DISPLAY_DC_PIN, DISPLAY_RST_PIN) {}

bool Display::begin() {
    if (DISPLAY_SCK_PIN < 0 || DISPLAY_MOSI_PIN < 0 || DISPLAY_CS_PIN < 0 ||
        DISPLAY_DC_PIN < 0) {
        Serial.println("Display pins not configured; check BoardConfig.h and wiring.");
        return false;
    }
    SPI.begin(DISPLAY_SCK_PIN, DISPLAY_MISO_PIN, DISPLAY_MOSI_PIN, DISPLAY_CS_PIN);
    tft_.init(Config::ScreenWidth, Config::ScreenHeight);
    tft_.setRotation(0);
    tft_.fillScreen(ST77XX_BLACK);
    ready_ = true;
    return true;
}

void Display::render(const Game& game) {
    if (!ready_) return;
    if (game.state() == GameState::GameOver) {
        tft_.fillScreen(ST77XX_BLACK);
        tft_.setTextColor(ST77XX_WHITE);
        tft_.setTextSize(3);
        tft_.setCursor(36, 150);
        tft_.print("GAME OVER");
        return;
    }

    tft_.drawRGBBitmap(0, 0, Assets::background, Config::ScreenWidth, Config::ScreenHeight);
    for (const auto& shot : game.projectiles())
        drawSprite(tft_, (int)shot.rect.x, (int)shot.rect.y, Assets::projectile, 16, 16);
    const Rect& player = game.playerRect();
    drawSprite(tft_, (int)player.x, (int)player.y, Assets::spaceship, 32, 32);
    for (const auto& enemy : game.enemies())
        drawSprite(tft_, (int)enemy.rect.x, (int)enemy.rect.y, Assets::enemy, 32, 32);
    for (const auto& shot : game.enemyProjectiles())
        drawSprite(tft_, (int)shot.rect.x, (int)shot.rect.y, Assets::enemyProjectile, 16, 16);
    for (const auto& heart : game.hearts())
        drawSprite(tft_, (int)heart.rect.x, (int)heart.rect.y, Assets::heart, 16, 16);
}
