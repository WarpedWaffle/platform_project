#pragma once

#include <string>

class GameManager;

class Sequence {
public:
    GameManager* manager;
    std::string category = "unknown";
    int switch_step = 0; // 'switch' is a reserved C++ keyword
    int time = 0;
    bool ended = false;

    Sequence(GameManager* manager);
    virtual ~Sequence() = default;

    void next_step();
    void set_step(int step, int t = 0);
    virtual void action() {}
};