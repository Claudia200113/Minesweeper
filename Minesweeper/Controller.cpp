#include "Controller.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include "ButtonsLayout.hpp"
#include <iostream>

void Controller::handleInput(BoardModel& model) {

	//KeyBoard inputs
	const int key = GetKeyPressed();
	model.runTimer();

	model.initializeBoard(BoardModel::Beginner);

	//Mouse inputs
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
		std::optional<Coordinates> cellCoords = BoardLayout::cellAt(GetMousePosition());
		bool isResetButton = ButtonsLayout::buttonAt(GetMousePosition());

		if (cellCoords != std::nullopt) {
			if (!firstClick) {
				model.assignMines(cellCoords.value());
				model.shouldRunTimer = true;
			}
			firstClick = true;
			model.tryClick(cellCoords.value());
			ButtonsLayout::clicking = false;
		}		

		if (isResetButton) {
			firstClick = false;
			model.resetBoard();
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

	//Debug Key
	if (key == KEY_B) model.debugMode = true;
	if(IsKeyReleased(KEY_B)) model.debugMode = false;
	//Used to set emoji faces when playing
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		std::optional<Coordinates> cellCoords = BoardLayout::cellAt(GetMousePosition());

		if (cellCoords != std::nullopt) {
			ButtonsLayout::clicking = true;
		}
	}


	//Reset Game
	if (key == KEY_R) {
		firstClick = false;
		model.resetBoard();
	}
}
