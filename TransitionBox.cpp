#include "TransitionBox.hpp"

TransitionBox::TransitionBox(Vector2 pos, Vector2 dimensions, std::string direction, TransitionDest destination)
    : LevelBox(pos, dimensions), direction(direction),
      destination_scene(destination.scene), destination_pos(destination.pos),
      destination_direction(destination.direction) {}