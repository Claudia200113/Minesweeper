#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"


void Controller::handleInput(BoardModel& model) {

	//KeyBoard inputs
	const int key = GetKeyPressed();
	bool firstClick{false};

	model.initializeBoard(BoardModel::Beginner);

	//Mouse inputs
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		std::optional<Coordinates> cellCoords = BoardLayout::cellAt(GetMousePosition());
		if (cellCoords != std::nullopt) {
			if (!firstClick) {
			
				model.assignMines(cellCoords.value());
			}
			firstClick = true;
		}		
	}
	
}
