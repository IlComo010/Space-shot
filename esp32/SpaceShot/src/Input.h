#pragma once

struct InputState {
    bool left;
    bool right;
    bool shoot;

    InputState(bool moveLeft = false, bool moveRight = false, bool fire = false)
        : left(moveLeft), right(moveRight), shoot(fire) {}
};

class Input {
public:
    void begin();
    InputState read() const;
};
