#pragma once
#include <optional>
#include "raylib.h"
#include "BoardModel.hpp"
#include "Coordinates.hpp"

struct ButtonsLayout {
    static Rectangle resetButton;
    static Rectangle pauseButton;
    static bool clicking;

    static Rectangle board();
    static Rectangle cellRect(Coordinates coord);
    static int buttonAt(Vector2 point);
};
