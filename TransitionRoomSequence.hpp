#pragma once

#include "Sequence.hpp"

class TransitionBox;

class TransitionRoomSequence : public Sequence {
public:
    TransitionBox* transition;

    TransitionRoomSequence(GameManager* manager, TransitionBox* transition);

    void action() override;
};