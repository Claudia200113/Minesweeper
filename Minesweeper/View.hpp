#pragma once
#include "raylib.h"
#include "BoardModel.hpp"
#include "BoardLayout.hpp"
#include "Cell.hpp"
#include <string>


class View{
public:
    static constexpr int windowW = 800;
    static constexpr int windowH = 800;


    void draw(const BoardModel& model);

private:
    int cellS{};

    void drawGrid(const BoardModel& model);

    void drawText(const float& posX, const float& posY, const std::string text, const float& fontSize, const Color color);
    
    void debug(const BoardModel& model);

    void drawInidividualCells(const BoardModel& model);

    void drawRevealedCells(const Coordinates& coords, const BoardModel& model);

    void drawFlag(const Coordinates& coords);
};