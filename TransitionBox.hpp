#pragma once

#include "LevelBox.hpp"
#include <string>

class SimpleScene;

struct TransitionDest {
    SimpleScene* scene;
    Vector2 pos;
    std::string direction;
};

class TransitionBox : public LevelBox {
public:
    std::string direction;
    SimpleScene* destination_scene;
    Vector2 destination_pos;
    std::string destination_direction;

    TransitionBox(Vector2 pos, Vector2 dimensions, std::string direction, TransitionDest destination);
};