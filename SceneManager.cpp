#include "SceneManager.hpp"
#include "Sprite.hpp"
#include "SpriteGroup.hpp"
#include "Globals.hpp"
#include <vector>

void SceneManager::load_scene(SimpleScene* scene) {
    current_scene = scene;
    run_layout_function();
}

void SceneManager::unload_scene() {
    current_scene = nullptr;
    std::vector<Sprite*> to_delete = InpersistentSprites.sprites();
    for (Sprite* i : to_delete) {
        i->kill();
        delete i;
    }
}

void SceneManager::change_scene(SimpleScene* scene) {
    unload_scene();
    load_scene(scene);
}

void SceneManager::run_layout_function() {
    if (current_scene && current_scene->layout_function) {
        current_scene->layout_function(this);
    }
}

void SceneManager::create_inpersistent_sprite(Sprite* sprite, SpriteGroup* group) {
    InpersistentSprites.add(sprite);
    if (group != nullptr) {
        group->add(sprite);
    }
}

void SceneManager::create(Sprite* sprite, SpriteGroup* group) {
    create_inpersistent_sprite(sprite, group);
}