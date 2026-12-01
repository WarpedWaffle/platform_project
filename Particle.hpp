#pragma once

#include <raylib.h>

class Particle {
public:
    float size;
    float size_vel;
    float size_acc;
    int time;
    Vector2 pos;
    Vector2 vel;
    Vector2 acc;
    bool dead = false;

    Particle(int time, float size, float size_vel, float size_acc, Vector2 pos, Vector2 vel, Vector2 acc);
    virtual ~Particle() = default;

    void _update(Vector2 wind);
    virtual void update(Vector2 wind);
    virtual void draw(Vector2 camerapos) {}
};