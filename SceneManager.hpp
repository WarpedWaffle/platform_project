#pragma once

#include "SimpleScene.hpp"

class Sprite;
class SpriteGroup;

class SceneManager {
public:
    SimpleScene* current_scene = nullptr;

    void load_scene(SimpleScene* scene);
    void unload_scene();
    void change_scene(SimpleScene* scene);
    void run_layout_function();
    void create_inpersistent_sprite(Sprite* sprite, SpriteGroup* group);
    void create(Sprite* sprite, SpriteGroup* group);
};