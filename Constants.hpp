#pragma once

#include <raylib.h>

// Undefine Raylib's built-in BLUE macro so we can use your exact BLUE constant
#undef BLUE

const int WIDTH = 900;
const int HEIGHT = 600;

const Color BG_COLOR = { 200, 200, 200, 255 };
const Color BLUE = { 0, 0, 255, 255 };

const float rect_width = 16.0f;
const float rect_height = 40.0f;