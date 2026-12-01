#pragma once

#include <string>
#include <vector>
#include <functional>

class Conduit;

class AnimationState {
public:
    std::string name;
    int priority;
    bool allows_turning;
    std::vector<std::function<void(Conduit*)>> methods;

    AnimationState(std::string name, int priority, bool allow_change_direction, std::vector<std::function<void(Conduit*)>> methods);

    void _run(Conduit* self);
};