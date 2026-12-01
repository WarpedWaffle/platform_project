#pragma once

#include "AnimationState.hpp"
#include <string>

class AnimationHandler {
public:
    AnimationState* animation;
    std::string facing = "right";
    int duration = 0;
    bool stop = false;
    bool turn_animation = false;

    AnimationHandler(AnimationState* f);

    bool does_override(AnimationState* new_anim, const std::string& direction);
    void change_animation(AnimationState* new_anim, const std::string& direction);
    void force_animation(AnimationState* new_anim, const std::string& direction);
    void check_turn(const std::string& direction);
    void tick_duration();
    void run(Conduit* self);
};