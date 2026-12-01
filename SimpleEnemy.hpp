#pragma once

#include "ActionBox.hpp"
#include <raylib.h>
#include <string>

class Platform;

class SimpleEnemy : public ActionBox {
public:
    float speed;
    Platform* current_platform = nullptr;

    SimpleEnemy(std::string facing, Vector2 pos, Vector2 vel, Vector2 dimensions, float speed);

    void touch_ground(Platform* platform) override;
    void touch_rightwall(Platform* platform) override;
    void touch_leftwall(Platform* platform) override;

    void pre_update() override;
    void post_update() override;
};