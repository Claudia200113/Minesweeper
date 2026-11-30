#include "ButtonsLayout.hpp"
#include "Coordinates.hpp"
#include <cassert> // assert() in cellRect()

Rectangle ButtonsLayout::resetButton;
Rectangle ButtonsLayout::pauseButton;
bool ButtonsLayout::clicking{false};

/*Rectangle ButtonsLayout::cellRect(Coordinates coord) {
    //Assert that the coordinates are valid:
    assert((coord.x >= 0 && coord.x < BoardModel::columns) && (coord.y >= 0 && coord.y < BoardModel::rows));
    return { BOARD_LEFT_PADDING + coord.x * cellSize, BOARD_TOP_PADDING + coord.y * cellSize, cellSize, cellSize };
}*/


int ButtonsLayout::buttonAt(Vector2 point) {
    //First checks if the mouse is inside the board itself.
    if (CheckCollisionPointRec(point, resetButton)) {
        return 1;
    }
    else if (CheckCollisionPointRec(point, pauseButton)) {
        return 2;
    }
    return 0;
    
}


