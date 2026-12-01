#include "AnimationFuncs.hpp"
#include "Conduit.hpp"
#include "PolygonParticle.hpp"
#include "Globals.hpp"
#include <raylib.h>
#include <cmath>

void example_afunc(Conduit* self) {
    float a = (self->animation.facing == "left") ? -1.0f : 1.0f;
    if (self->animation.duration == 0) {
        self->start_animation_transition(0);
    }
    self->set_body(a * 0.0f, 0.0f);
    self->set_head(a * 0.0f, -20.0f);

    if (self->animation.duration == 0) {
        self->animation.stop = true;
    }
}

void Idle_afunc(Conduit* self) {
    if (self->animation.duration == 0) {
        self->start_animation_transition(6);
    }
    self->set_body(0.0f, 0.0f);
    self->set_head(0.0f, -20.0f);
}

void Jog_afunc(Conduit* self) {
    if (self->animation.duration == 0) {
        self->start_animation_transition(4);
    }
    self->set_body(0.0f, 0.0f);
    self->set_head(4.0f * (self->vel.x / self->get_top_speed()), -20.0f + (3.0f * (fabsf(self->vel.x) / self->get_top_speed())));

    if (!self->grounded) {
        self->animation.stop = true;
    }
    int p = 1;
    if (self->facing == "right") {
        if (self->vel.x <= 0.0f) {
            self->animation.stop = true;
        }
        p = 1;
    } else {
        if (self->vel.x >= 0.0f) {
            self->animation.stop = true;
        }
        p = -1;
    }
    if (self->animation.duration % 8 == 0 && fabsf(self->vel.x) >= self->get_top_speed() - (self->get_friction() / 10)) {
        Particles.push_back(new PolygonParticle(
            5, { 238, 238, 235, 255 }, 5, 0.0f, 1.2f, 0.0f,
            { self->pos.x, self->pos.y - 1.0f }, { (float)(p * 0), -1.0f }, { (float)(p * 0), 0.0f },
            (float)GetRandomValue(0, 355), (float)(p * -8), 0.0f
        ));
    }
}

void Turn_afunc(Conduit* self) {
    float a = (self->animation.facing == "left") ? -1.0f : 1.0f;
    float d = (float)self->animation.duration;
    if (self->animation.duration == 0) {
        self->start_animation_transition(0);
        int fffffff = 3;
        for (int i = 0; i < fffffff; ++i) {
            float pcos = (1.0f + cosf(PI * 2.0f * (0.25f * (float)i / (float)fffffff))) / 2.0f;
            float psin = sinf(PI * 2.0f * (0.25f * (float)i / (float)fffffff));
            Particles.push_back(new PolygonParticle(
                3, { 238, 238, 235, 255 }, 6, 0.0f, 2.4f, -0.4f,
                { (a * -8.0f) + self->pos.x, self->pos.y - 1.0f },
                { a * -12.0f * pcos, -12.0f * psin },
                { a * 2.0f * pcos, 2.0f * psin },
                (float)GetRandomValue(0, 355), a * -8.0f, 0.0f
            ));
        }
    }
    self->set_body(a * (-4.0f - (8.0f * (d / (d + 6.0f)))), 1.0f);
    self->set_head(a * (1.0f + fminf(2.0f, d)), -13.0f - fminf(2.0f, d));

    if (!self->grounded) {
        self->animation.stop = true;
    }
    if (self->animation.duration == 6) {
        self->animation.stop = true;
    }
}

void Fall_afunc(Conduit* self) {
    float a = (self->animation.facing == "left") ? -1.0f : 1.0f;
    if (self->animation.duration == 0) {
        self->start_animation_transition(6);
    }
    float factor1 = fminf(0.24f, fmaxf(0.0f, 0.4f * self->vel.y / 14.7f));
    float factor2 = fminf(0.4f, fmaxf(0.0f, 0.4f * self->vel.y / 14.7f));
    self->set_body(a * (5.0f * cosf(PI * (1.44f - factor1))), -5.0f + (-5.0f * sinf(PI * (1.44f - factor1))));
    self->set_head(a * (5.0f * cosf(PI * (0.4f - factor2))), -8.0f + (-12.0f * sinf(PI * (0.4f - factor2))));

    if (self->grounded) {
        self->animation.stop = true;
    }
}

void FallButWithStyle_afunc(Conduit* self) {
    float a = (self->animation.facing == "left") ? -1.0f : 1.0f;
    if (self->animation.duration == 0) {
        self->start_animation_transition(0);
    }
    self->set_body(a * 0.0f, 0.0f);
    self->set_head(a * 0.0f, -20.0f);

    if (self->animation.duration == 0) {
        self->animation.stop = true;
    }
}

void Jump_afunc(Conduit* self) {
    float a = (self->animation.facing == "left") ? -1.0f : 1.0f;
    if (self->animation.duration == 0) {
        self->start_animation_transition(1);
    }
    self->set_body(a * -1.0f, -1.5f * (self->vel.y / 14.7f));
    self->set_head(a * 1.0f, -20.0f + (1.5f * (self->vel.y / 14.7f)));

    if (self->vel.y >= 0.0f) {
        self->animation.stop = true;
    }
}

void Land_afunc(Conduit* self) {
    float a = (self->animation.facing == "left") ? -1.0f : 1.0f;
    float d = (float)self->animation.duration;
    if (self->animation.duration == 0) {
        self->start_animation_transition(0);
    }
    float dd = (d / 5.0f) * (d / 5.0f) * 0.2f;
    self->set_body(a * (1.0f - dd) * -fabsf(self->body_pos_old.x), 0.0f);
    self->set_head(a * (1.0f - dd) * fabsf(self->head_pos_old.x), fminf(-1.0f, (dd * -20.0f) + (1.0f - dd) * (self->head_pos_old.y + 10.0f)));

    if (!self->grounded) {
        self->animation.stop = true;
    }
    if (self->animation.duration == 5) {
        self->animation.stop = true;
    }
}

void Attack_afunc(Conduit* self) {
    float a = (self->animation.facing == "left") ? -1.0f : 1.0f;
    float d = (float)self->animation.duration;
    if (self->animation.duration == 0) {
        self->start_animation_transition(0);
    }
    self->set_body(a * -(3.0f + (2.0f - fminf(2.0f, d / 5.0f)) + 4.0f * sinf(PI * fminf(1.0f, d / 5.0f))), -2.0f);
    self->set_head(a * (-1.0f + (2.0f - fminf(2.0f, d / 5.0f)) + 4.0f * sinf(PI * fminf(1.0f, d / 5.0f))), -18.0f);

    if (self->animation.duration == 15) {
        self->animation.stop = true;
    }
}

void LightDamage_afunc(Conduit* self) {
    float a = (self->animation.facing == "left") ? -1.0f : 1.0f;
    if (self->animation.duration == 0) {
        self->start_animation_transition(0);
    }
    self->set_body(a * 0.0f, 0.0f);
    self->set_head(a * -20.0f, -20.0f);

    if (self->animation.duration == 12 || (self->grounded && self->animation.duration >= 6)) {
        self->animation.stop = true;
    }
}