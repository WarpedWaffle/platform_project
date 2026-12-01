#include "AnimationState.hpp"

AnimationState::AnimationState(std::string name, int priority, bool allow_change_direction, std::vector<std::function<void(Conduit*)>> methods)
    : name(name), priority(priority), allows_turning(allow_change_direction), methods(methods) {}

void AnimationState::_run(Conduit* self) {
    for (auto& i : methods) {
        i(self);
    }
}