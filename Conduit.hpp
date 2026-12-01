#pragma once

#include "ActionBox.hpp"
#include "AnimationHandler.hpp"
#include <raylib.h>
#include <string>

struct ConduitInit {
    Vector2 pos;
    Vector2 vel;
    std::string facing;
};

class Conduit : public ActionBox {
public:
    AnimationHandler animation;
    float top_speed = 4.9f;
    float friction = 0.5f;
    float air_top_speed = 3.68f;
    float air_friction = 0.2f;
    bool skip_dec = false;
    int iframes = 30;

    // animation
    Vector2 body_pos = { 0, 0 };
    Vector2 head_pos = { 0, -20 };
    Vector2 body_pos_old = { 0, 0 };
    Vector2 head_pos_old = { 0, -20 };
    int anim_transition_time = 0;
    int start_anim_transition_time = 0;

    float landing_force = 0.0f;

    // input
    int inputs = 0;
    int input_right = 0;
    int input_left = 0;
    int input_down = 0;
    int input_up = 0;
    int input_jump = 0;
    int input_attack = 0;

    bool holding_jump = false;
    bool holding_attack = false;

    Conduit(ConduitInit mini, AnimationHandler animation);

    void set_body(float x, float y);
    void set_head(float x, float y);
    Vector2 get_body() const;
    Vector2 get_head() const;
    void start_animation_transition(int time);

    bool is_actionable() const;

    float get_acc() const;
    float get_friction() const;
    float get_top_speed() const;

    void do_inputs();
    void collide_enemies();
    void collide_events();
    void collide_modifiers();
    void touch_ground(Platform* platform) override;
    void drop_scaffold() override;
    void refresh(Vector2 new_pos);

    void pre_update() override;
    void post_update() override;
};