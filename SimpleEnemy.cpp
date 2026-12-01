#include "SimpleEnemy.hpp"
#include "Platform.hpp"
#include <cmath>

SimpleEnemy::SimpleEnemy(std::string facing, Vector2 pos, Vector2 vel, Vector2 dimensions, float speed)
    : ActionBox(facing, pos, vel, dimensions), speed(speed) {}

void SimpleEnemy::touch_ground(Platform* platform) {
    current_platform = platform;
    grounded = true;
    touching_ground = true;
    vel.y = fminf(0.0f, vel.y);
}

void SimpleEnemy::touch_rightwall(Platform* platform) {
    rightwalled = true;
    touching_rightwall = true;
    vel.x = fminf(0.0f, vel.x);
}

void SimpleEnemy::touch_leftwall(Platform* platform) {
    leftwalled = true;
    touching_leftwall = true;
    vel.x = fmaxf(0.0f, vel.x);
}

void SimpleEnemy::pre_update() {
    if (current_platform) {
        if (facing == "right") {
            if ((get_right() > current_platform->get_right()) || rightwalled) {
                facing = "left";
                vel.x = -speed;
            } else {
                vel.x = speed;
            }
        } else {
            if ((get_left() < current_platform->get_left()) || leftwalled) {
                facing = "right";
                vel.x = speed;
            } else {
                vel.x = -speed;
            }
        }
    }

    if (!grounded) {
        vel.y += 0.35f;
        current_platform = nullptr;
    }
}

void SimpleEnemy::post_update() {
    collide_structures();

    if (!touching_ground) grounded = false;
    if (!touching_ceiling) ceilingd = false;
    if (!touching_rightwall) rightwalled = false;
    if (!touching_leftwall) leftwalled = false;
    touching_ground = false;
    touching_ceiling = false;
    touching_rightwall = false;
    touching_leftwall = false;

    if (should_drop_scaffold > 0) {
        should_drop_scaffold -= 1;
    }
}