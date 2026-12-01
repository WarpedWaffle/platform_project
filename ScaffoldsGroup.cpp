#include "ScaffoldsGroup.hpp"

void ScaffoldsGroup::update() {
    for (Sprite* i : items) {
        i->color = { 75, 75, 75, 255 };
        i->update();
    }
}