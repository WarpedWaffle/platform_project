#include "Conduit.hpp"
#include "Platform.hpp"
#include "TransitionBox.hpp"
#include "CameraBox.hpp"
#include "Globals.hpp"
#include <raylib.h>
#include <cmath>
#include <vector>

Conduit::Conduit(ConduitInit mini, AnimationHandler animation)
    : ActionBox(mini.facing, mini.pos, mini.vel, { 16, 40 }), animation(animation) {}

void Conduit::set_body(float x, float y) { body_pos = { x, y }; }
void Conduit::set_head(float x, float y) { head_pos = { x, y }; }

Vector2 Conduit::get_body() const {
    float t = (float)anim_transition_time;
    float s = (start_anim_transition_time != 0) ? (float)start_anim_transition_time : 1.0f;
    return {
        body_pos.x * ((s - t) / s) + body_pos_old.x * (t / s),
        body_pos.y * ((s - t) / s) + body_pos_old.y * (t / s)
    };
}

Vector2 Conduit::get_head() const {
    float t = (float)anim_transition_time;
    float s = (start_anim_transition_time != 0) ? (float)start_anim_transition_time : 1.0f;
    return {
        head_pos.x * ((s - t) / s) + head_pos_old.x * (t / s),
        head_pos.y * ((s - t) / s) + head_pos_old.y * (t / s)
    };
}

void Conduit::start_animation_transition(int time) {
    if (anim_transition_time == 0) {
        body_pos_old = body_pos;
        head_pos_old = head_pos;
    }
    anim_transition_time = time;
    start_anim_transition_time = time;
}

bool Conduit::is_actionable() const {
    return animation.animation->name != "LightDamage";
}

float Conduit::get_acc() const {
    float gt = get_top_speed();
    float gf = get_friction();
    return (gf * gt) / (1 - gf);
}
float Conduit::get_friction() const { return grounded ? friction : air_friction; }
float Conduit::get_top_speed() const { return grounded ? top_speed : air_top_speed; }

void Conduit::do_inputs() {
    if (Input.get_x_dir() == "left") input_left += 1;
    else input_left = 0;

    if (Input.get_x_dir() == "right") input_right += 1;
    else input_right = 0;

    if (Input.get_y_dir() == "up") input_up += 1;
    else input_up = 0;

    if (Input.get_y_dir() == "down") input_down += 1;
    else input_down = 0;

    if (IsKeyDown(KEY_SPACE)) input_jump += 1;
    else input_jump = 0;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) input_attack += 1;
    else input_attack = 0;
}

void Conduit::collide_enemies() {
    set_midbottom(pos);
    inflate(2.0f, 2.0f);
    std::vector<Sprite*> enemy_collisions = spritecollide(this, Entities);
    inflate(-2.0f, -2.0f);

    if (!enemy_collisions.empty()) {
        ActionBox* enemy = static_cast<ActionBox*>(enemy_collisions[0]);
        iframes = 40;
        vel.y = -4.0f;
        if (pos.x < enemy->pos.x) {
            vel.x = -4.0f;
            animation.force_animation(&LightDamage, "right");
            facing = "right";
        } else if (pos.x > enemy->pos.x) {
            vel.x = 4.0f;
            animation.force_animation(&LightDamage, "left");
            facing = "left";
        } else if (facing == "right") {
            vel.x = -4.0f;
            animation.force_animation(&LightDamage, "right");
        } else {
            vel.x = 4.0f;
            animation.force_animation(&LightDamage, "left");
        }
    }
}

void Conduit::collide_events() {
    set_midbottom(pos);
    inflate(2.0f, 2.0f);
    std::vector<Sprite*> event_collisions = spritecollide(this, Transitions);
    inflate(-2.0f, -2.0f);

    if (!event_collisions.empty()) {
        Game.transition_scene(static_cast<TransitionBox*>(event_collisions[0]));
    }
}

void Conduit::collide_modifiers() {
    set_midbottom(pos);
    inflate(2.0f, 2.0f);
    std::vector<Sprite*> modifier_collisions = spritecollide(this, CameraGrabbers);
    inflate(-2.0f, -2.0f);

    if (!modifier_collisions.empty()) {
        CameraBox* directive = nullptr;
        for (Sprite* s : modifier_collisions) {
            CameraBox* cb = static_cast<CameraBox*>(s);
            if (directive) {
                if (cb->level > directive->level) {
                    directive = cb;
                }
            } else {
                directive = cb;
            }
        }
        Cam.recieve(directive);
    } else {
        Cam.recieve(nullptr);
    }
}

void Conduit::touch_ground(Platform* platform) {
    if (!grounded) {
        landing_force = vel.y;
        animation.change_animation(&Land, facing);
    }
    grounded = true;
    touching_ground = true;
    ActionBox::touch_ground(platform);
}

void Conduit::drop_scaffold() {
    vel.y = 3.6f;
}

void Conduit::refresh(Vector2 new_pos) {
    vel = { 0, 0 };
    pos = new_pos;
    last_pos = new_pos;
    animation.stop = true;
}

void Conduit::pre_update() {
    do_inputs();

    if (is_actionable() && Game.should_control_conduit()) {
        if (animation.animation->allows_turning) {
            if (input_right > 0) facing = "right";
            if (input_left > 0) facing = "left";
        }

        if (vel.x < -(get_top_speed() / 5.0f) && facing == "right" && animation.animation == &Jog) {
            animation.change_animation(&Turn, facing);
        }

        if (vel.x > (get_top_speed() / 5.0f) && facing == "left" && animation.animation == &Jog) {
            animation.change_animation(&Turn, facing);
        }

        if (input_left > 0) {
            vel.x -= get_acc();
        }

        if (input_right > 0) {
            vel.x += get_acc();
        }
    }

    if (input_jump > 0) {
        if (input_jump <= 6) {
            if (grounded && !holding_jump) {
                holding_jump = true;
                if (is_actionable() && Game.should_control_conduit()) {
                    if (input_down > 0) {
                        should_drop_scaffold = 2;
                    } else {
                        vel.y = -9.0f;
                        animation.change_animation(&Jump, facing);
                    }
                }
            }
        }
    } else {
        holding_jump = false;
    }

    if (input_attack > 0) {
        if (!holding_attack) {
            holding_attack = true;
            if (is_actionable() && Game.should_control_conduit()) {
                animation.change_animation(&Attack, facing);
            }
        }
    } else {
        holding_attack = false;
    }

    /*if (!is_actionable()) {
        acc = 0.1f;
        dec = 0.2f;
        drag = 0.1f;
        max_speed = 10.0f;
    }*/

    if (!skip_dec) {
        vel.x *= 1 - get_friction();
        if (fabs(vel.x) <= get_friction() / 10.0f) {
            vel.x = 0;
        }
    }
    skip_dec = false;
    if (vel.x > get_top_speed()) {
        vel.x = get_top_speed();
    } else if (vel.x < -get_top_speed()) {
        vel.x = -get_top_speed();
    }

    if (!grounded) {
        if (is_actionable()) {
            if (vel.y < 0.0f) {
                if (holding_jump && Game.should_control_conduit()) {
                    vel.y = fminf(14.7f, vel.y + 0.35f);
                } else {
                    vel.y = fminf(fmaxf(0.0f, vel.y + 0.45f), vel.y + 2.0f);
                }
            } else {
                vel.y = fminf(14.7f, vel.y + 0.45f);
            }
        } else {
            vel.y = fminf(14.7f, vel.y + 0.45f);
        }
    }
}

void Conduit::post_update() {
    if (iframes > 0) {
        iframes -= 1;
    }

    collide_structures();
    if (iframes <= 0) {
        collide_enemies();
    }
    collide_modifiers();

    if (Game.allow_events) {
        collide_events();
    }

    if (!touching_ground) {
        grounded = false;
    }
    if (!touching_ceiling) ceilingd = false;
    if (!touching_rightwall) rightwalled = false;
    if (!touching_leftwall) leftwalled = false;
    touching_ground = false;
    touching_ceiling = false;
    touching_rightwall = false;
    touching_leftwall = false;

    if (should_drop_scaffold > 0) {
        should_drop_scaffold -= 1;
    }

    // ANIMATIONS
    animation.check_turn(facing);
    if (animation.turn_animation) {
        animation.turn_animation = false;
        start_animation_transition(6);
    }
    if (anim_transition_time > 0) {
        anim_transition_time -= 1;
    }
    animation.run(this);
    animation.tick_duration();

    if (grounded) {
        if (vel.x > 0.0f && facing == "right") {
            animation.change_animation(&Jog, facing);
        }
        if (vel.x < 0.0f && facing == "left") {
            animation.change_animation(&Jog, facing);
        }
        animation.change_animation(&Idle, facing);
    } else {
        animation.change_animation(&Fall, facing);
    }
}