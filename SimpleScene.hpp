#pragma once

#include <functional>

class SceneManager;

class SimpleScene {
public:
    std::function<void(SceneManager*)> layout_function;

    SimpleScene(std::function<void(SceneManager*)> layout_function);
};