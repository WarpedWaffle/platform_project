#include "EllipseParticle.hpp"

EllipseParticle::EllipseParticle(Color color, int time, float size, float size_vel, float size_acc,
                                 Vector2 pos, Vector2 vel, Vector2 acc, float squishiness, Vector2 origin_vel)
    : Particle(time, size, size_vel, size_acc, pos, vel, acc),
      color(color), squishiness(squishiness), origin_vel(origin_vel) {}

void EllipseParticle::update(Vector2 wind) {
    _update(wind);
}