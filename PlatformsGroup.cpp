#include "PlatformsGroup.hpp"

void PlatformsGroup::update() {
    for (Sprite* i : items) {
        i->color = { 0, 0, 0, 255 };
        i->update();
    }
}