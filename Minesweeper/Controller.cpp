#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include <iostream>

void Controller::handleInput(BoardModel& model) {

	//KeyBoard inputs
	const int key = GetKeyPressed();

	model.initializeBoard(BoardModel::Intermediate);

	//Mouse inputs
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		std::optional<Coordinates> cellCoords = BoardLayout::cellAt(GetMousePosition());
		if (cellCoords != std::nullopt) {
			if (!firstClick) {
				model.assignMines(cellCoords.value());
			}
			firstClick = true;
			model.tryClick(cellCoords.value());
		}		
	}
	
	if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
		std::optional<Coordinates> cellCoords = BoardLayout::cellAt(GetMousePosition());
		if (cellCoords != std::nullopt) {
			if (!firstClick) {
				model.assignMines(cellCoords.value());
			}
			firstClick = true;
			model.tryFlag(cellCoords.value());
		}
	}

}
