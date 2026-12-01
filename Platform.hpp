#pragma once

#include "LevelBox.hpp"

class Platform : public LevelBox {
public:
    bool has_top;
    bool has_bottom;
    bool has_left;
    bool has_right;

    Platform(Vector2 pos, Vector2 dimensions, bool has_top, bool has_bottom, bool has_left, bool has_right);
};