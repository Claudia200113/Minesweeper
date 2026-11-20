#pragma once
#include <optional>
#include "raylib.h"
#include "BoardModel.hpp"
#include "Coordinates.hpp"


    struct BoardLayout {
        static float cellSize;
        static constexpr float LEFT_PADDING = 100.0f;
        static constexpr float TOP_PADDING = 150.0f;
       
        static Rectangle board();
        static Rectangle cellRect(Coordinates coord);      
        static std::optional<Coordinates> cellAt(Vector2 point);
    };
