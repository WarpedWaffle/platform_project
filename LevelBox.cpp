#include "LevelBox.hpp"

LevelBox::LevelBox(Vector2 pos, Vector2 dimensions) : pos(pos) {
    rect = { pos.x, pos.y, dimensions.x, dimensions.y };
}