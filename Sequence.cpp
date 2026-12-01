#include "Sequence.hpp"

Sequence::Sequence(GameManager* manager) : manager(manager) {}

void Sequence::next_step() {
    switch_step += 1;
    time = 0;
}

void Sequence::set_step(int step, int t) {
    switch_step = step;
    time = t;
}