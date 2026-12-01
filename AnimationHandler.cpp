#include "AnimationHandler.hpp"

AnimationHandler::AnimationHandler(AnimationState* f) : animation(f) {}

bool AnimationHandler::does_override(AnimationState* new_anim, const std::string& direction) {
    return new_anim->priority > animation->priority || stop ||
           (animation->allows_turning && new_anim->name == animation->name && direction != facing);
}

void AnimationHandler::change_animation(AnimationState* new_anim, const std::string& direction) {
    if (animation->allows_turning && new_anim->name == animation->name && direction != facing) {
        facing = direction;
    } else if ((animation->priority < 0 && animation->name != new_anim->name) || new_anim->priority > animation->priority || stop) {
        animation = new_anim;
        facing = direction;
        duration = 0;
        stop = false;
    }
}

void AnimationHandler::force_animation(AnimationState* new_anim, const std::string& direction) {
    animation = new_anim;
    facing = direction;
    duration = 0;
    stop = false;
}

void AnimationHandler::check_turn(const std::string& direction) {
    if (animation->allows_turning && facing != direction) {
        facing = direction;
        turn_animation = true;
    }
}

void AnimationHandler::tick_duration() {
    duration += 1;
}

void AnimationHandler::run(Conduit* self) {
    animation->_run(self);
}