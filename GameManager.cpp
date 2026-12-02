#include "GameManager.hpp"
#include "TransitionRoomSequence.hpp"

bool GameManager::advance_game() {
    return !paused && !loading;
}

void GameManager::add_sequence(Sequence* sequence) {
    sequences.push_back(sequence);
}

bool GameManager::should_control_conduit() {
    return allow_conduit_control && advance_game();
}

void GameManager::manage() {
    for (size_t i = 0; i < sequences.size(); ) {
        Sequence* sequence = sequences[i];
        if (sequence->category == "loader" && !paused) {
            sequence->action();
            if (sequence->ended) {
                delete sequence;
                sequences.erase(sequences.begin() + i);
                continue;
            }
        }
        ++i;
    }
}

void GameManager::transition_scene(TransitionBox* trans) {
    allow_events = false;
    add_sequence(new TransitionRoomSequence(this, *trans));
}