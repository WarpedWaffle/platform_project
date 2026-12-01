#pragma once

#include <raylib.h>
#include <vector>

class SpriteGroup;

class Sprite {
public:
    Rectangle rect = { 0, 0, 0, 0 };
    Color color = BLACK;
    std::vector<SpriteGroup*> groups;

    virtual ~Sprite() = default;

    void set_midbottom(Vector2 pos);
    Vector2 get_center() const;
    float get_left() const;
    float get_right() const;
    float get_top() const;
    float get_bottom() const;
    void inflate(float dx, float dy);
    bool in_group(SpriteGroup* group) const;
    void kill();
    virtual void update() {}
};

std::vector<Sprite*> spritecollide(Sprite* target, SpriteGroup& group);