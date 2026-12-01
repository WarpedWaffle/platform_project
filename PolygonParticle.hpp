#pragma once

#include "Particle.hpp"

class PolygonParticle : public Particle {
public:
    int shape;
    Color color;
    float rotation;
    float rotation_vel;
    float rotation_acc;

    PolygonParticle(int shape, Color color, int time, float size, float size_vel, float size_acc,
                    Vector2 pos, Vector2 vel, Vector2 acc, float rotation, float rotation_vel, float rotation_acc);

    void update(Vector2 wind) override;
    void draw(Vector2 camerapos) override;
};