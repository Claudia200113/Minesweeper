#include "ButtonsLayout.hpp"
#include "Coordinates.hpp"
#include <cassert> // assert() in cellRect()

Rectangle ButtonsLayout::resetButton;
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
    // Return nullopt only when the point is off the board.
    return 0;
    
}


