#pragma once

#include <vector>
#include "Vector2.h"
#include "Input.h"

enum class GameState { Playing, GameOver };

struct Projectile {
    Rect rect;
    float speed = 250.0f;
    Vector2 direction{0.0f, -1.0f};
};

struct EProjectile {
    Rect rect;
    float speed = 250.0f;
    Vector2 direction{0.0f, 1.0f};
};

struct Enemy {
    Rect rect;
    float speed = 50.0f;
    Vector2 direction{0.0f, 1.0f};
    float chargeSeconds = 2.0f;
};

struct Heart {
    Rect rect;
};

class Game {
public:
    Game();
    void reset();
    void update(float dt, const InputState& input);

    GameState state() const { return state_; }
    const Rect& playerRect() const { return player_; }
    const std::vector<Projectile>& projectiles() const { return projectiles_; }
    const std::vector<EProjectile>& enemyProjectiles() const { return enemyProjectiles_; }
    const std::vector<Enemy>& enemies() const { return enemies_; }
    const std::vector<Heart>& hearts() const { return hearts_; }

private:
    void updatePlaying(float dt, const InputState& input);
    void spawnEnemy();
    void resolveCollisions();

    GameState state_ = GameState::Playing;
    Rect player_;
    std::vector<Projectile> projectiles_;
    std::vector<EProjectile> enemyProjectiles_;
    std::vector<Enemy> enemies_;
    std::vector<Heart> hearts_;
    float playerShotTimer_ = 0.0f;
};
