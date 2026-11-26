#include "BoardLayout.hpp"
#include "Coordinates.hpp"
#include <cassert> // assert() in cellRect()

float BoardLayout::cellSize{};

    //Returns: Returns rectangle shape.
    //Overview: Calculates the rectangle covering all cells.
    //Arguments: None
    Rectangle BoardLayout::board() {
       return { BOARD_LEFT_PADDING, BOARD_TOP_PADDING, BoardModel::columns * cellSize, BoardModel::rows * cellSize };
    }

    //Returns: Returns rectangle shape.
    //Overview: Calculated rectangle for cell at zero-based position index.
    //Arguments: None
    Rectangle BoardLayout::cellRect(Coordinates coord) {
        //Assert that the coordinates are valid:
        assert((coord.x >= 0 && coord.x < BoardModel::columns) && (coord.y >= 0 && coord.y < BoardModel::rows));
        return { BOARD_LEFT_PADDING + coord.x * cellSize, BOARD_TOP_PADDING + coord.y * cellSize, cellSize, cellSize };
    }

    //Returns: Returns optional int if cell is valid.
    //Overview: Compares mouse position with the cells to see if they are colliding.
    //Arguments: Vector2 with the mouse position.
    std::optional<Coordinates> BoardLayout::cellAt(Vector2 point) {
       Rectangle b = board();
        //First checks if the mouse is inside the board itself.
        if (CheckCollisionPointRec(point, b)) {
            //If inside the board, will check each individual cell. 
            for (int i{ 0 }; i < BoardModel::rows; i++) { //Rows
                for (int j{ 0 }; j < BoardModel::columns; j++) { //Columns
                    Coordinates coord { j,i };
                    Rectangle ib = cellRect(coord);
                    if (CheckCollisionPointRec(point, ib)) {
                        return coord;
                    }
                }
            }
        }
        else {
            // Return nullopt only when the point is off the board.
            return std::nullopt;
        }
    }

    std::optional<bool> BoardLayout::CheckButtonPressed(Vector2 mousePos, Rectangle buttonPos) {      
        if (CheckCollisionPointRec(mousePos, buttonPos)) {
            return true;
        } else {
            // Return nullopt only when the point is off the board.
            return std::nullopt;
        }
    }

    
