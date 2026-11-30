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

    void loadTextures();


    void unloadTextures();

private:
    int cellS{};

    float lineThickness = 0.5;

    Texture wonFace{};
    Texture clickingFace{};
    Texture lostFace{};
    Texture playingFace{};

    Rectangle playArea{};
    
    std::vector<Color> numberColors{BLUE,LIME,MAROON,DARKBLUE,BROWN,SKYBLUE,BLACK,GRAY};

    int leftB = BoardLayout::BOARD_LEFT_PADDING;
    int topB = BoardLayout::BOARD_TOP_PADDING;

    std::optional<Coordinates> coords;
    Vector2 mp;

    void drawGrid(const BoardModel& model);

    void drawText(const float& posX, const float& posY, const std::string text, const float& fontSize, const Color color);
    
    void debug(const BoardModel& model);

    void drawInidividualCells(const BoardModel& model);

    void drawFlag(const Coordinates& coords);

    void drawStats(const BoardModel& model);

    void drawStateReset(const BoardModel& model);

    void winningCelebration();

    void drawHighlitedCell(const BoardModel& model);

    void drawPause(const BoardModel& model);

    void DrawPostGameStats(const Coordinates& cMessage, const BoardModel& model);
};