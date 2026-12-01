#pragma once

#include "Sequence.hpp"
#include <vector>

class TransitionBox;

class GameManager {
public:
    std::vector<Sequence*> sequences;

    bool game_running = true;
    bool paused = false;
    bool loading = false;

    bool allow_conduit_control = true;
    bool allow_events = true;

    TransitionBox* transition = nullptr;

    bool advance_game();
    void add_sequence(Sequence* sequence);
    bool should_control_conduit();
    void manage();
    void seize_conduit() {}
    void transition_scene(TransitionBox* trans);
};