#include "Particle.hpp"

Particle::Particle(int time, float size, float size_vel, float size_acc, Vector2 pos, Vector2 vel, Vector2 acc)
    : size(size), size_vel(size_vel), size_acc(size_acc), time(time), pos(pos), vel(vel), acc(acc) {}

void Particle::_update(Vector2 wind) {
    if (time <= 0) {
        dead = true;
        return;
    }
    time -= 1;
    size_vel += size_acc;
    size += size_vel;
    vel = { vel.x + acc.x + wind.x, vel.y + acc.y + wind.y };
    pos = { pos.x + vel.x, pos.y + vel.y };
}

void Particle::update(Vector2 wind) {
    _update(wind);
}