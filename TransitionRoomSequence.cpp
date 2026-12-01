#include "TransitionRoomSequence.hpp"
#include "GameManager.hpp"
#include "TransitionBox.hpp"
#include "SceneManager.hpp"
#include "Conduit.hpp"
#include "GameCamera.hpp"
#include "Globals.hpp"

TransitionRoomSequence::TransitionRoomSequence(GameManager* manager, TransitionBox* transition)
    : Sequence(manager), transition(transition) {
    category = "loader";
}

void TransitionRoomSequence::action() {
    if (switch_step == 0) {
        if (time == 0) {
            manager->allow_events = false;
            manager->allow_conduit_control = false;
        }
        time += 1;
        screen_fade_alpha = 255.0f * ((float)time / 12.0f);
        if (time >= 12) {
            next_step();
        }
    } else if (switch_step == 1) {
        manager->loading = true;
        SceneMgr.change_scene(transition->destination_scene);
        next_step();
    } else if (switch_step == 2) {
        if (time == 0) {
            Player.refresh(transition->destination_pos);
            Player.collide_modifiers();
            Cam.refresh(transition->destination_pos);
            manager->loading = false;
        }
        time += 1;
        screen_fade_alpha = 255.0f * ((12.0f - (float)time) / 12.0f);
        if (time >= 12) {
            next_step();
        }
    } else if (switch_step == 3) {
        manager->allow_events = true;
        manager->allow_conduit_control = true;
        next_step();
    } else {
        ended = true;
    }
}