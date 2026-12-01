#include "ActionBox.hpp"
#include "Platform.hpp"
#include "Globals.hpp"
#include <cmath>
#include <vector>

ActionBox::ActionBox(std::string facing, Vector2 pos, Vector2 vel, Vector2 dimensions)
    : facing(facing), pos(pos), last_pos(pos), vel(vel) {
    rect = { 0, 0, dimensions.x, dimensions.y };
    set_midbottom(pos);
}

void ActionBox::collide_structures() {
    set_midbottom(pos);
    inflate(2.0f, 2.0f);
    std::vector<Sprite*> structure_collisions = spritecollide(this, Platforms);
    std::vector<Sprite*> structure_collisions1 = spritecollide(this, Scaffolds);
    structure_collisions.insert(structure_collisions.end(), structure_collisions1.begin(), structure_collisions1.end());
    inflate(-2.0f, -2.0f);

    for (Sprite* s : structure_collisions) {
        Platform* collided = static_cast<Platform*>(s);
        if (collided->has_left) {
            if (last_pos.x + (rect.width / 2.0f) <= collided->get_left()) {
                touch_rightwall(collided);
                pos.x = fminf(collided->get_left() - (rect.width / 2.0f), pos.x);
                continue;
            }
        }
        if (collided->has_right) {
            if (last_pos.x - (rect.width / 2.0f) >= collided->get_right()) {
                touch_leftwall(collided);
                pos.x = fmaxf(collided->get_right() + (rect.width / 2.0f), pos.x);
                continue;
            }
        }
        if (collided->has_top) {
            if (last_pos.y <= collided->get_top()) {
                if (collided->in_group(&Scaffolds) && should_drop_scaffold > 0) {
                    drop_scaffold();
                } else {
                    touch_ground(collided);
                    pos.y = fminf(collided->get_top(), pos.y);
                }
                continue;
            }
        }
        if (collided->has_bottom) {
            if (last_pos.y - rect.height >= collided->get_bottom()) {
                touch_ceiling(collided);
                pos.y = fmaxf(collided->get_bottom() + rect.height, pos.y);
                continue;
            }
        }
    }
}

void ActionBox::push(Vector2 vec) {
    last_pos = pos;
    pos.x += vec.x;
    pos.y += vec.y;
}

void ActionBox::push_to(Vector2 vec) {
    last_pos = pos;
    pos = vec;
}

void ActionBox::touch_ground(Platform* platform) {
    vel.y = fminf(0.0f, vel.y);
}

void ActionBox::touch_ceiling(Platform* platform) {
    vel.y = fmaxf(0.0f, vel.y);
}

void ActionBox::touch_rightwall(Platform* platform) {
    vel.x = fminf(0.0f, vel.x);
}

void ActionBox::touch_leftwall(Platform* platform) {
    vel.x = fmaxf(0.0f, vel.x);
}

void ActionBox::update() {
    pre_update();

    last_pos = pos;
    pos.x += vel.x;
    pos.y += vel.y;
    set_midbottom(pos);

    post_update();
}