#include "CameraBox.hpp"

CameraBox::CameraBox(Vector2 pos, Vector2 dimensions,
                     std::optional<Vector2> clamp_start, std::optional<Vector2> clamp_end,
                     std::optional<Vector2> grab_pos, std::optional<Vector2> grab_strength,
                     std::optional<Vector2> offset, int level, std::string mode)
    : LevelBox(pos, dimensions), clamp_start(clamp_start), clamp_end(clamp_end),
      grab_pos(grab_pos), grab_strength(grab_strength), offset(offset),
      level(level), mode(mode) {}