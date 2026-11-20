#pragma once
#include <optional>
#include "raylib.h"
#include "BoardModel.hpp"


    struct BoardLayout {
        static constexpr float GameArea = 400.0f;
        static float cellSize;
        static constexpr float LeftPadding = 110.0f;
        static constexpr float TopPadding = 150.0f;
        
/*
        static Rectangle board();

        static Rectangle cellRect(int index);

        
        static std::optional<int> cellAt(Vector2 point);

        
   */

    };
