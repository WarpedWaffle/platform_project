#pragma once

#include "Sprite.hpp"
#include <raylib.h>

class LevelBox : public Sprite {
public:
    Vector2 pos;

    LevelBox(Vector2 pos, Vector2 dimensions);
};