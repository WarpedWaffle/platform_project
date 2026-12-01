#include "Platform.hpp"

Platform::Platform(Vector2 pos, Vector2 dimensions, bool has_top, bool has_bottom, bool has_left, bool has_right)
    : LevelBox(pos, dimensions), has_top(has_top), has_bottom(has_bottom), has_left(has_left), has_right(has_right) {}