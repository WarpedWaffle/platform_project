#pragma once

#include "LevelBox.hpp"
#include <optional>
#include <string>

class CameraBox : public LevelBox {
public:
    std::optional<Vector2> clamp_start;
    std::optional<Vector2> clamp_end;
    std::optional<Vector2> grab_pos;
    std::optional<Vector2> grab_strength;
    std::optional<Vector2> offset;
    int level;
    std::string mode;

    CameraBox(Vector2 pos, Vector2 dimensions,
              std::optional<Vector2> clamp_start, std::optional<Vector2> clamp_end,
              std::optional<Vector2> grab_pos, std::optional<Vector2> grab_strength,
              std::optional<Vector2> offset, int level, std::string mode);
};