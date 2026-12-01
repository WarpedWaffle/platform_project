#include "Scenes.hpp"
#include "SceneManager.hpp"
#include "TransitionBox.hpp"
#include "Platform.hpp"
#include "CameraBox.hpp"
#include "SimpleEnemy.hpp"
#include "Globals.hpp"
#include <raylib.h>
#include <optional>
#include <string>

void MainRoom_sfunc(SceneManager* manager) {
    manager->create(new TransitionBox({ 500, 0 }, { 50, 50 }, "up", { &OtherRoom, { 500, -200 }, "up" }), &Transitions);
    manager->create(new TransitionBox({ 800, 420 }, { 20, 80 }, "right", { &Corridor_Right, { 30, 80 }, "right" }), &Transitions);

    manager->create(new Platform({ 250, 400 }, { 400, 50 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 270, 270 }, { 80, 80 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 500, 300 }, { 180, 16 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 350, 175 }, { 125, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 280, 75 }, { 180, 16 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 800, 0 }, { 20, 600 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 750, 500 }, { 60, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 625, 560 }, { 32, 32 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 500, 580 }, { 32, 32 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 375, 560 }, { 32, 32 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 250, 540 }, { 32, 32 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 225, 440 }, { 25, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 450, 220 }, { 50, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 680, 220 }, { 50, 10 }, true, false, false, false), &Scaffolds);

    manager->create(new Platform({ 0, 350 }, { 100, 32 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ -200, 400 }, { 100, 32 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ -400, 325 }, { 100, 32 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ -50, 500 }, { 75, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ -275, 500 }, { 75, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ -750, 525 }, { 300, 32 }, true, true, true, true), &Platforms);

    manager->create(new CameraBox({ -1000, -1000 }, { 2900, 2600 }, Vector2{ -750, -50 }, Vector2{ 820, 700 }, std::nullopt, std::nullopt, std::nullopt, 1, "general"), &CameraGrabbers);
    manager->create(new CameraBox({ -750, 325 }, { 300, 232 }, std::nullopt, std::nullopt, Vector2{ -600, 250 }, Vector2{ 0.8f, 0.8f }, Vector2{ 0, 1000 }, 2, "general"), &CameraGrabbers);
}

void Corridor_Right_sfunc(SceneManager* manager) {
    manager->create(new TransitionBox({ -16, 0 }, { 16, 80 }, "right", { &MainRoom, { 770, 500 }, "right" }), &Transitions);

    manager->create(new Platform({ 0, -320 }, { 20, 320 }, false, true, false, true), &Platforms);
    manager->create(new Platform({ 0, 260 }, { 1030, 20 }, true, false, false, true), &Platforms);
    manager->create(new Platform({ 1280, -320 }, { 320, 240 }, false, true, true, false), &Platforms);
    manager->create(new Platform({ 0, 80 }, { 600, 180 }, true, false, false, true), &Platforms);
    manager->create(new Platform({ 0, -320 }, { 1200, 240 }, false, true, false, true), &Platforms);
    manager->create(new Platform({ 1580, -320 }, { 20, 320 }, false, true, true, false), &Platforms);
    manager->create(new Platform({ 800, -120 }, { 40, 280 }, false, true, true, true), &Platforms);
    manager->create(new Platform({ 600, 90 }, { 200, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 672, 170 }, { 24, 24 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 600, 177 }, { 48, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 950, 40 }, { 80, 220 }, true, false, true, true), &Platforms);
    manager->create(new Platform({ 920, 200 }, { 30, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 840, 130 }, { 30, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 1280, 80 }, { 320, 200 }, true, false, true, false), &Platforms);
    manager->create(new Platform({ 1105, 140 }, { 100, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 1240, -10 }, { 60, 10 }, true, false, false, false), &Scaffolds);

    manager->create(new CameraBox({ -1000, -1000 }, { 2900, 2600 }, Vector2{ 0, -320 }, Vector2{ 1600, 280 }, std::nullopt, std::nullopt, std::nullopt, 1, "general"), &CameraGrabbers);
}

void Corridor_Left_sfunc(SceneManager* manager) {}

void OtherRoom_sfunc(SceneManager* manager) {
    manager->create(new Platform({ 250, 400 }, { 400, 50 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 500, 290 }, { 400, 20 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 200, 180 }, { 400, 20 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 0, 500 }, { 125, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 0, 400 }, { 125, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 0, 300 }, { 125, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 0, 200 }, { 125, 10 }, true, false, false, false), &Scaffolds);
    manager->create(new Platform({ 630, 380 }, { 20, 20 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 250, 350 }, { 20, 50 }, true, true, true, true), &Platforms);
    manager->create(new Platform({ 230, 440 }, { 440, 10 }, true, false, false, false), &Scaffolds);

    for (int i = 0; i < 8; ++i) {
        int b1 = GetRandomValue(0, 1);
        std::string b2 = (b1 == 0) ? "right" : "left";
        SimpleEnemy* thing = new SimpleEnemy(
            b2,
            { (float)GetRandomValue(260, 640), (float)GetRandomValue(0, 300) },
            { 0.0f, 0.0f },
            { (float)GetRandomValue(10, 30), (float)GetRandomValue(10, 30) },
            GetRandomValue(50, 100) / 100.0f
        );
        thing->color = {
            (unsigned char)GetRandomValue(0, 255),
            (unsigned char)GetRandomValue(0, 255),
            (unsigned char)GetRandomValue(0, 255),
            255
        };
        manager->create(thing, &Entities);
    }
}