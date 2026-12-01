#pragma once

#include "Sprite.hpp"
#include <raylib.h>
#include <string>

class Platform;

class ActionBox : public Sprite {
public:
    std::string facing;
    Vector2 pos;
    Vector2 last_pos;
    Vector2 vel;

    bool grounded = true;
    bool ceilingd = false;
    bool rightwalled = false;
    bool leftwalled = false;
    bool touching_ground = false;
    bool touching_ceiling = false;
    bool touching_rightwall = false;
    bool touching_leftwall = false;

    int should_drop_scaffold = 0;

    ActionBox(std::string facing, Vector2 pos, Vector2 vel, Vector2 dimensions);

    void collide_structures();
    void push(Vector2 vec);
    void push_to(Vector2 vec);

    virtual void touch_ground(Platform* platform);
    virtual void touch_ceiling(Platform* platform);
    virtual void touch_rightwall(Platform* platform);
    virtual void touch_leftwall(Platform* platform);

    virtual void drop_scaffold() {}
    virtual void pre_update() {}
    virtual void post_update() {}

    void update() override;
};