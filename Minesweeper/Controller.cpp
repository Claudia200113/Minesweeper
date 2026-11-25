#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include <iostream>

void Controller::handleInput(BoardModel& model) {

	//KeyBoard inputs
	const int key = GetKeyPressed();
	model.runTimer();

	model.initializeBoard(BoardModel::Beginner);

	//Mouse inputs
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		std::optional<Coordinates> cellCoords = BoardLayout::cellAt(GetMousePosition());
		if (cellCoords != std::nullopt) {
			if (!firstClick) {
				model.assignMines(cellCoords.value());
				model.shouldRunTimer = true;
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
				model.shouldRunTimer = true;
			}
			firstClick = true;
			model.tryFlag(cellCoords.value());
		}
	}

	if (key == KEY_B) model.debugMode = true;
	if(IsKeyReleased(KEY_B)) model.debugMode = false;

	if (key == KEY_R) {
		firstClick = false;
		model.resetBoard();
	}
}
