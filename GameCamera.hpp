#pragma once

#include <raylib.h>
#include <utility>
#include <string>

class CameraBox;
class Sprite;

class GameCamera {
public:
    Vector2 margin;
    Vector2 anchor;
    Vector2 focus = { 0, 0 };
    float player_tilt = 0.0f;
    Vector2 pos;

    float lerp_strength = 0.25f;
    CameraBox* directive = nullptr;

    GameCamera(Vector2 pos, Vector2 margin);

    Vector2 get_visual_center() const;
    bool has_clamp() const;
    std::pair<Vector2, Vector2> get_clamp() const;
    std::pair<Vector2, Vector2> get_grab() const;
    Vector2 get_offset() const;
    std::string get_mode() const;
    Vector2 get_destination() const;
    void lerp_pos();
    void update(Vector2 new_anchor);
    void refresh(Vector2 new_pos);
    void recieve(CameraBox* dir);
    void blit(Sprite* source);
};