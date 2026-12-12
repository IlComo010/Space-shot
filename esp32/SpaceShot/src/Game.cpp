#include "Game.h"
#include "BoardConfig.h"
#include <algorithm>
#include <cstdlib>

namespace {
Rect makeCenteredRect(float x, float y, int width, int height) {
    Rect rect{0.0f, 0.0f, width, height};
    rect.setCenter(x, y);
    return rect;
}
}

Game::Game() {
    projectiles_.reserve(4);
    enemyProjectiles_.reserve(8);
    enemies_.reserve(2);
    hearts_.reserve(Config::InitialLives);
    reset();
}

void Game::reset() {
    state_ = GameState::Playing;
    player_ = makeCenteredRect(Config::ScreenWidth / 2.0f,
                               Config::ScreenHeight / 2.0f + Config::ScreenHeight / 3.0f, 32, 32);
    projectiles_.clear();
    enemyProjectiles_.clear();
    enemies_.clear();
    hearts_.clear();
    for (int i = 0; i < Config::InitialLives; ++i)
        hearts_.push_back({makeCenteredRect(16.0f + 16.0f * i, 16.0f, 16, 16)});
    playerShotTimer_ = 0.0f;
}

void Game::update(float dt, const InputState& input) {
    if (state_ == GameState::GameOver) {
        if (input.shoot) reset();
        return;
    }
    updatePlaying(dt, input);
}

void Game::updatePlaying(float dt, const InputState& input) {
    if (input.shoot && playerShotTimer_ <= 0.0f) {
        Projectile shot;
        shot.rect = makeCenteredRect(player_.centerX(), player_.centerY(), 16, 16);
        projectiles_.push_back(shot);
        playerShotTimer_ = Config::PlayerShotCooldownSeconds;
    }

    const float horizontal = (input.right ? 1.0f : 0.0f) - (input.left ? 1.0f : 0.0f);
    player_.x += horizontal * Config::PlayerSpeed * dt;
    player_.x = std::max(0.0f, std::min(player_.x,
        (float)(Config::ScreenWidth - player_.width)));

    // Original cooldowns counted frames at 60 FPS; seconds preserve that timing at any loop rate.
    playerShotTimer_ = std::max(0.0f, playerShotTimer_ - dt);
    for (auto& shot : projectiles_) shot.rect.y += shot.speed * shot.direction.y * dt;
    projectiles_.erase(std::remove_if(projectiles_.begin(), projectiles_.end(),
        [](const Projectile& shot) { return shot.rect.y < 1.0f; }), projectiles_.end());

    if (enemies_.size() <= 1) spawnEnemy();
    for (auto& enemy : enemies_) {
        const bool atShootingLine = enemy.rect.y < Config::ShootingLineY + 1.0f &&
            enemy.rect.y + enemy.rect.height > Config::ShootingLineY;
        bool justReachedLine = false;
        bool positionUpdated = false;
        if (!atShootingLine && enemy.direction.y > 0.0f) {
            const float previousY = enemy.rect.y;
            const float nextY = previousY + enemy.speed * enemy.direction.y * dt;
            const float lineEntryY = Config::ShootingLineY - enemy.rect.height;
            positionUpdated = true;
            if (previousY <= lineEntryY && nextY > lineEntryY) {
                // Preserve line-stop behavior even if a slow frame crosses the whole line.
                enemy.rect.y = nextY < Config::ShootingLineY + 1.0f
                    ? nextY : lineEntryY + 0.001f;
                justReachedLine = true;
            } else {
                enemy.rect.y = nextY;
            }
        }

        const bool nowAtShootingLine = enemy.rect.y < Config::ShootingLineY + 1.0f &&
            enemy.rect.y + enemy.rect.height > Config::ShootingLineY;
        if (atShootingLine || nowAtShootingLine) {
            enemy.direction = {0.0f, 0.0f};
            if (!justReachedLine) enemy.chargeSeconds -= dt;
            if (enemy.chargeSeconds <= 0.0f) {
                for (float offset : {-8.0f, 8.0f}) {
                    EProjectile shot;
                    shot.rect = makeCenteredRect(enemy.rect.centerX() + offset, enemy.rect.centerY(), 16, 16);
                    enemyProjectiles_.push_back(shot);
                }
                enemy.chargeSeconds = Config::EnemyShotCooldownSeconds;
            }
        }
        if (!positionUpdated && !atShootingLine && !nowAtShootingLine)
            enemy.rect.y += enemy.speed * enemy.direction.y * dt;
    }

    for (auto& shot : enemyProjectiles_) shot.rect.y += shot.speed * shot.direction.y * dt;
    enemyProjectiles_.erase(std::remove_if(enemyProjectiles_.begin(), enemyProjectiles_.end(),
        [](const EProjectile& shot) {
            return shot.rect.y + shot.rect.height > Config::ScreenHeight + 16.0f;
        }), enemyProjectiles_.end());
    resolveCollisions();
    if (hearts_.empty()) state_ = GameState::GameOver;
}

void Game::spawnEnemy() {
    Enemy enemy;
    const int x = 16 + (std::rand() % (Config::ScreenWidth - 31));
    enemy.rect = makeCenteredRect((float)x, -32.0f, 32, 32);
    enemies_.push_back(enemy);
}

void Game::resolveCollisions() {
    // Walk backward so erasing an entity never skips a neighboring entity.
    for (int ei = (int)enemies_.size() - 1; ei >= 0; --ei) {
        for (int pi = (int)projectiles_.size() - 1; pi >= 0; --pi) {
            if (projectiles_[pi].rect.overlaps(enemies_[ei].rect)) {
                projectiles_.erase(projectiles_.begin() + pi);
                enemies_.erase(enemies_.begin() + ei);
                break;
            }
        }
    }

    for (int i = (int)enemyProjectiles_.size() - 1; i >= 0; --i) {
        if (enemyProjectiles_[i].rect.overlaps(player_)) {
            enemyProjectiles_.erase(enemyProjectiles_.begin() + i);
            if (!hearts_.empty()) hearts_.pop_back();
        }
    }
}
