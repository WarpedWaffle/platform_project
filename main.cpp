#include <raylib.h>
#include "Constants.hpp"
#include "Globals.hpp"

int main() {
    InitWindow(WIDTH, HEIGHT, "??????????????????????????????");
    SetExitKey(KEY_NULL); // Prevent ESC from closing window since ESC toggles pause
    SetTargetFPS(60);

    SceneMgr.load_scene(&MainRoom);

    int ticks = 0;
    int game_ticks = 0;

    bool hold_pause = false;
    bool hold_u = false;
    bool hold_i = false;

    bool debug = false;

    while (!WindowShouldClose()) {
        // INPUTS
        if (IsKeyDown(KEY_ESCAPE)) {
            if (!hold_pause) {
                Game.paused = !Game.paused;
            }
            hold_pause = true;
        } else {
            hold_pause = false;
        }

        if (IsKeyDown(KEY_U)) {
            if (!hold_u) {
                if (SceneMgr.current_scene == &MainRoom) {
                    SceneMgr.change_scene(&OtherRoom);
                } else {
                    SceneMgr.change_scene(&MainRoom);
                }
            }
            hold_u = true;
        } else {
            hold_u = false;
        }

        if (IsKeyDown(KEY_I)) {
            if (!hold_i) {
                if (debug) {
                    debug = false;
                } else {
                    debug = true;
                }
            }
            hold_i = true;
        } else {
            hold_i = false;
        }

        Game.manage();
        if (Game.advance_game()) {
            // PLAYER
            Player.update();

            if (Player.pos.y > HEIGHT + 450.0f) {
                Player.pos.x = ((Player.pos.x - (WIDTH / 2.0f)) * 1.0f) + (WIDTH / 2.0f);
                Player.pos.y = -450.0f;
                Player.last_pos.x = ((Player.pos.x - (WIDTH / 2.0f)) * 1.0f) + (WIDTH / 2.0f);
                Player.last_pos.y = -450.0f;
            }

            Cam.update(Player.get_center());

            Platforms.update();
            Scaffolds.update();
            Transitions.update();

            for (size_t i = 0; i < Particles.size(); ) {
                Particles[i]->update({ 0.0f, 0.0f });
                if (Particles[i]->dead) {
                    delete Particles[i];
                    Particles.erase(Particles.begin() + i);
                } else {
                    ++i;
                }
            }

            Entities.update();
            game_ticks += 1;
        }

        // SCREEN
        BeginDrawing();
        ClearBackground(BG_COLOR);

        for (Sprite* i : Platforms.sprites()) {
            Cam.blit(i);
        }
        for (Sprite* i : Scaffolds.sprites()) {
            Cam.blit(i);
        }
        for (Sprite* i : Transitions.sprites()) {
            Cam.blit(i);
        }

        Vector2 vc = Cam.get_visual_center();

        if (debug) {
            for (Sprite* i : CameraGrabbers.sprites()) {
                Vector2 tl = { i->get_left() - vc.x, i->get_top() - vc.y };
                Vector2 tr = { i->get_right() - vc.x, i->get_top() - vc.y };
                Vector2 bl = { i->get_left() - vc.x, i->get_bottom() - vc.y };
                Vector2 br = { i->get_right() - vc.x, i->get_bottom() - vc.y };
                Color box_blue = { 100, 140, 255, 255 };
                DrawLineEx(tl, tr, 4.0f, box_blue);
                DrawLineEx(bl, br, 4.0f, box_blue);
                DrawLineEx(tl, bl, 4.0f, box_blue);
                DrawLineEx(tr, br, 4.0f, box_blue);
            }
        }

        for (Particle* i : Particles) {
            i->draw(vc);
        }

        for (Sprite* i : Entities.sprites()) {
            Cam.blit(i);
        }

        float player_body_x = Player.get_body().x;
        float player_body_y = Player.get_body().y;
        float player_head_x = Player.get_head().x;
        float player_head_y = Player.get_head().y;

        DrawRectangle(
            (int)(Player.pos.x - (rect_width / 2.0f) + player_body_x - (int)vc.x),
            (int)(Player.pos.y - (rect_height / 2.0f) + player_body_y - (int)vc.y),
            (int)rect_width,
            (int)(rect_height / 2.0f),
            BLUE
        );
        DrawRectangle(
            (int)(Player.pos.x - (rect_width / 2.0f) + player_head_x - (int)vc.x),
            (int)(Player.pos.y - (rect_height / 2.0f) + player_head_y - (int)vc.y),
            (int)rect_width,
            (int)(rect_height / 2.0f),
            BLUE
        );

        if (screen_fade_alpha > 0.0f) {
            DrawRectangle(0, 0, WIDTH, HEIGHT, { 0, 0, 0, (unsigned char)screen_fade_alpha });
        }

        EndDrawing();
        ticks += 1;
    }

    // Cleanup remaining dynamic allocations
    SceneMgr.unload_scene();
    for (Particle* p : Particles) delete p;
    for (Sequence* s : Game.sequences) delete s;

    CloseWindow();
    return 0;
}