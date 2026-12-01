#include "SpriteGroup.hpp"
#include <algorithm>

void SpriteGroup::add(Sprite* sprite) {
    if (!sprite->in_group(this)) {
        items.push_back(sprite);
        sprite->groups.push_back(this);
    }
}

void SpriteGroup::remove(Sprite* sprite) {
    items.erase(std::remove(items.begin(), items.end(), sprite), items.end());
    sprite->groups.erase(std::remove(sprite->groups.begin(), sprite->groups.end(), this), sprite->groups.end());
}

const std::vector<Sprite*>& SpriteGroup::sprites() const {
    return items;
}

void SpriteGroup::update() {
    for (Sprite* i : items) {
        i->update();
    }
}