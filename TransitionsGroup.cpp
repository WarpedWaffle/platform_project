#include "TransitionsGroup.hpp"

void TransitionsGroup::update() {
    for (Sprite* i : items) {
        i->color = { 200, 100, 100, 255 };
        i->update();
    }
}