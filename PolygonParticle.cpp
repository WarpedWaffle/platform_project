#include "PolygonParticle.hpp"
#include <vector>
#include <cmath>

PolygonParticle::PolygonParticle(int shape, Color color, int time, float size, float size_vel, float size_acc,
                                 Vector2 pos, Vector2 vel, Vector2 acc, float rotation, float rotation_vel, float rotation_acc)
    : Particle(time, size, size_vel, size_acc, pos, vel, acc),
      shape(shape), color(color), rotation(rotation), rotation_vel(rotation_vel), rotation_acc(rotation_acc) {}

void PolygonParticle::update(Vector2 wind) {
    _update(wind);
    rotation_vel += rotation_acc;
    rotation += rotation_vel;
}

void PolygonParticle::draw(Vector2 camerapos) {
    if (shape < 3 || size <= 0.0f) return;
    std::vector<Vector2> points;
    points.reserve(shape + 2);
    Vector2 center = { (float)(int)(pos.x - (int)camerapos.x), (float)(int)(pos.y - (int)camerapos.y) };
    points.push_back(center);
    // Wind counter-clockwise in screen space (+Y down) so Raylib renders all vertices
    for (int i = shape; i >= 0; --i) {
        float angle = 2.0f * PI * (((float)i / (float)shape) + (rotation / 360.0f));
        points.push_back({
            center.x + size * cosf(angle),
            center.y + size * sinf(angle)
        });
    }
    DrawTriangleFan(points.data(), (int)points.size(), color);
}