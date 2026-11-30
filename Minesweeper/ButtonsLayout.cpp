#include "ButtonsLayout.hpp"
#include "Coordinates.hpp"
#include <cassert> // assert() in cellRect()

Rectangle ButtonsLayout::resetButton;
Rectangle ButtonsLayout::pauseButton;
bool ButtonsLayout::clicking{false};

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


