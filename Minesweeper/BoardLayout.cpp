#include "BoardLayout.hpp"
#include <cassert> // assert() in cellRect()

float BoardLayout::cellSize{};
/*
    //Returns: Returns rectangle shape.
    //Overview: Calculates the rectangle covering all cells.
    //Arguments: None
    Rectangle BoardLayout::board() {
       // return { LeftPadding, TopPadding, BoardModel::BoardSize * CellSize, CellSize };
    }

    //Returns: Returns rectangle shape.
    //Overview: Calculated rectangle for cell at zero-based position index.
    //Arguments: None
    Rectangle BoardLayout::cellRect(int index) {
        // Assert that the index is valid:
       // assert(index >= 0 && index < BoardModel::BoardSize);
        return { LeftPadding + index * CellSize, TopPadding, CellSize, CellSize };
    }

    //Returns: Returns optional int if cell is valid.
    //Overview: Compares mouse position with the cells to see if they are colliding.
    //Arguments: Vector2 with the mouse position.
    std::optional<int> BoardLayout::cellAt(Vector2 point) {
      /*  Rectangle b = board();
        //First checks if the mouse is inside the board itself.
        if (CheckCollisionPointRec(point, b)) {
            //If inside the board, will check each individual cell. 
            for (int i = 0; i < BoardModel::BoardSize; i++) {
                Rectangle ib = cellRect(i);
                if (CheckCollisionPointRec(point, ib)) {
                    return i;
                }
            }
        }
        else {
            // Return nullopt only when the point is off the board.
            return std::nullopt;
        }
    }*/
