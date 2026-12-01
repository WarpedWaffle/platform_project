#pragma once

#include "Sprite.hpp"
#include <vector>

class SpriteGroup {
public:
    std::vector<Sprite*> items;

    virtual ~SpriteGroup() = default;

    void add(Sprite* sprite);
    void remove(Sprite* sprite);
    const std::vector<Sprite*>& sprites() const;
    virtual void update();
};