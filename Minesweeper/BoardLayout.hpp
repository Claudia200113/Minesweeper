#pragma once
#include <optional>
#include "raylib.h"
#include "BoardModel.hpp"
#include "Coordinates.hpp"


    struct BoardLayout {
        static float cellSize;
        static constexpr float BOARD_LEFT_PADDING = 100.0f;
        static constexpr float BOARD_TOP_PADDING = 150.0f;
       
        static Rectangle board();
        static Rectangle cellRect(Coordinates coord);      
        static std::optional<Coordinates> cellAt(Vector2 point);
        static std::optional<bool> CheckButtonPressed(Vector2 mousePos, Rectangle buttonPos);
    };
