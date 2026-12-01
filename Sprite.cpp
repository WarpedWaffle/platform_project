#include "Sprite.hpp"
#include "SpriteGroup.hpp"
#include <algorithm>

void Sprite::set_midbottom(Vector2 pos) {
    rect.x = pos.x - (rect.width / 2.0f);
    rect.y = pos.y - rect.height;
}

Vector2 Sprite::get_center() const {
    return { rect.x + rect.width / 2.0f, rect.y + rect.height / 2.0f };
}

float Sprite::get_left() const { return rect.x; }
float Sprite::get_right() const { return rect.x + rect.width; }
float Sprite::get_top() const { return rect.y; }
float Sprite::get_bottom() const { return rect.y + rect.height; }

void Sprite::inflate(float dx, float dy) {
    rect.x -= dx / 2.0f;
    rect.y -= dy / 2.0f;
    rect.width += dx;
    rect.height += dy;
}

bool Sprite::in_group(SpriteGroup* group) const {
    return std::find(groups.begin(), groups.end(), group) != groups.end();
}

void Sprite::kill() {
    std::vector<SpriteGroup*> groups_copy = groups;
    for (SpriteGroup* g : groups_copy) {
        g->remove(this);
    }
}

std::vector<Sprite*> spritecollide(Sprite* target, SpriteGroup& group) {
    std::vector<Sprite*> collisions;
    for (Sprite* s : group.sprites()) {
        if (CheckCollisionRecs(target->rect, s->rect)) {
            collisions.push_back(s);
        }
    }
    return collisions;
}