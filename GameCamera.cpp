#include "GameCamera.hpp"
#include "CameraBox.hpp"
#include "Sprite.hpp"
#include <raymath.h>
#include <cmath>

GameCamera::GameCamera(Vector2 pos, Vector2 margin)
    : margin(margin), anchor(pos), pos(pos) {}

Vector2 GameCamera::get_visual_center() const {
    return { pos.x - margin.x, pos.y - margin.y };
}

bool GameCamera::has_clamp() const {
    return directive && directive->clamp_start.has_value() && directive->clamp_end.has_value();
}

std::pair<Vector2, Vector2> GameCamera::get_clamp() const {
    return { directive->clamp_start.value(), directive->clamp_end.value() };
}

std::pair<Vector2, Vector2> GameCamera::get_grab() const {
    if (directive && directive->grab_pos.has_value() && directive->grab_strength.has_value()) {
        return { directive->grab_pos.value(), directive->grab_strength.value() };
    }
    return { { 0.0f, 0.0f }, { 0.0f, 0.0f } };
}

Vector2 GameCamera::get_offset() const {
    if (directive && directive->offset.has_value()) {
        return directive->offset.value();
    }
    return { 0.0f, 0.0f };
}

std::string GameCamera::get_mode() const {
    if (directive && !directive->mode.empty()) {
        return directive->mode;
    }
    return "general";
}

Vector2 GameCamera::get_destination() const {
    auto grab = get_grab();
    Vector2 off = get_offset();
    Vector2 focii = {
        Lerp(anchor.x + focus.x + player_tilt + off.x, grab.first.x, grab.second.x),
        Lerp(anchor.y + focus.y + off.y, grab.first.y, grab.second.y)
    };
    if (has_clamp()) {
        auto clamp = get_clamp();
        return {
            fmaxf(clamp.first.x + margin.x, fminf(clamp.second.x - margin.x, focii.x)),
            fmaxf(clamp.first.y + margin.y, fminf(clamp.second.y - margin.y, focii.y))
        };
    }
    return focii;
}

void GameCamera::lerp_pos() {
    Vector2 dest = get_destination();
    pos = Vector2Lerp(pos, dest, lerp_strength);
    if (Vector2Distance(pos, dest) < 0.4f) {
        pos = dest;
    }
}

void GameCamera::update(Vector2 new_anchor) {
    float d = (new_anchor.x - anchor.x) / 4.9f;
    if (player_tilt > 0.0f && d < 0.0f) {
        player_tilt = fmaxf(fminf(0.0f, player_tilt + d), player_tilt + (2.0f * d));
    } else if (player_tilt < 0.0f && d > 0.0f) {
        player_tilt = fminf(fmaxf(0.0f, player_tilt + d), player_tilt + (2.0f * d));
    } else if (d != 0.0f) {
        player_tilt += d;
    }

    player_tilt = fminf(42.0f, fmaxf(-42.0f, player_tilt));
    anchor.x = new_anchor.x;
    anchor.y = new_anchor.y;
    lerp_pos();
}

void GameCamera::refresh(Vector2 new_pos) {
    anchor = new_pos;
    focus = { 0.0f, 0.0f };
    player_tilt = 0.0f;
    pos = get_destination();
}

void GameCamera::recieve(CameraBox* dir) {
    directive = dir;
}

void GameCamera::blit(Sprite* source) {
    Vector2 vc = get_visual_center();
    DrawRectangle(
        (int)(source->rect.x - (int)vc.x),
        (int)(source->rect.y - (int)vc.y),
        (int)source->rect.width,
        (int)source->rect.height,
        source->color
    );
}