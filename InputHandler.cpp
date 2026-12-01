#include "InputHandler.hpp"
#include <raylib.h>

std::string InputHandler::get_x_dir() {
    if (IsKeyDown(KEY_A) && !IsKeyDown(KEY_D)) {
        return "left";
    } else if (IsKeyDown(KEY_D) && !IsKeyDown(KEY_A)) {
        return "right";
    } else if (IsKeyDown(KEY_A) && IsKeyDown(KEY_D)) {
        return "double";
    }
    return "none";
}

std::string InputHandler::get_y_dir() {
    if (IsKeyDown(KEY_W) && !IsKeyDown(KEY_S)) {
        return "up";
    } else if (IsKeyDown(KEY_S) && !IsKeyDown(KEY_W)) {
        return "down";
    } else if (IsKeyDown(KEY_W) && IsKeyDown(KEY_S)) {
        return "double";
    }
    return "none";
}