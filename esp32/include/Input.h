#pragma once

struct InputState {
    bool left = false;
    bool right = false;
    bool shoot = false;
};

class Input {
public:
    void begin();
    InputState read() const;
};
