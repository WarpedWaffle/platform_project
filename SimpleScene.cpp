#include "SimpleScene.hpp"

SimpleScene::SimpleScene(std::function<void(SceneManager*)> layout_function)
    : layout_function(layout_function) {}