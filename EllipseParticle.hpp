#pragma once

#include "Particle.hpp"

class EllipseParticle : public Particle {
public:
    Color color;
    float squishiness;
    Vector2 origin_vel;

    EllipseParticle(Color color, int time, float size, float size_vel, float size_acc,
                    Vector2 pos, Vector2 vel, Vector2 acc, float squishiness, Vector2 origin_vel);

    void update(Vector2 wind) override;
    void draw(Vector2 camerapos) override {}
};