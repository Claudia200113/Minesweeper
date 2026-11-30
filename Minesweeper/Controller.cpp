#include "Controller.hpp"
#include "raylib.h"
#include <iostream>


void Controller::handleInput(BoardModel& model) {

	//KeyBoard inputs
	const int key = GetKeyPressed();
	model.runTimer();

	model.initializeBoard(BoardModel::Beginner);
	std::optional<Coordinates> cellCoords = BoardLayout::cellAt(GetMousePosition());

	//Mouse inputs
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
		int isResetButton = ButtonsLayout::buttonAt(GetMousePosition());

		if (cellCoords != std::nullopt) {
			checkFirstClick(model, cellCoords);

			model.tryClick(cellCoords.value());
			ButtonsLayout::clicking = false;
		}		

		if (isResetButton == 1) {
			firstClick = false;
			BoardLayout::keyboardCoords = { 0,0 };
			model.resetBoard();
		}

		if (isResetButton == 2) {
			model.pauseGame();
		}
	}
	
	//Flag click
	if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
		if (cellCoords != std::nullopt) {
			checkFirstClick(model, cellCoords);
			model.tryFlag(cellCoords.value());
		}
	}

	//Chording click
	if (IsMouseButtonReleased(MOUSE_BUTTON_MIDDLE)) {
		if (cellCoords != std::nullopt) {
			if (firstClick) {
				model.tryChording(cellCoords.value());
			}
			ButtonsLayout::clicking = false;
		}
	}

	//Debug Key
	if (key == KEY_B) model.debugMode = true;
	if(IsKeyReleased(KEY_B)) model.debugMode = false;

	//Used to set emoji faces when playing
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) if (cellCoords != std::nullopt) ButtonsLayout::clicking = true;
	if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)) if (cellCoords != std::nullopt) ButtonsLayout::clicking = true;
		
	

	//----------------------- KEYBOARD
	
	if (key == KEY_R) {
		firstClick = false;
		BoardLayout::keyboardCoords = { 0,0 };
		model.resetBoard();
	}

	if (key == KEY_UP  || key == KEY_W) {
		if (BoardLayout::keyboardCoords.y > 0 && BoardLayout::keyboardCoords.y < model.rows) {
			BoardLayout::keyboardCoords.y --;
		} 
	}

	if (key == KEY_DOWN || key == KEY_S) {
		if (BoardLayout::keyboardCoords.y >= 0 && BoardLayout::keyboardCoords.y < model.rows) {
			BoardLayout::keyboardCoords.y ++;
		}
	}

	if (key == KEY_LEFT || key == KEY_A) {
		if (BoardLayout::keyboardCoords.x > 0 && BoardLayout::keyboardCoords.x < model.columns) {
			BoardLayout::keyboardCoords.x --;
		}
	}

	if (key == KEY_RIGHT || key == KEY_D) {
		if (BoardLayout::keyboardCoords.x >= 0 && BoardLayout::keyboardCoords.x < model.columns) {
			BoardLayout::keyboardCoords.x++;
		}
	}
	
	if (key == KEY_F) {
		checkFirstKey(model, BoardLayout::keyboardCoords);
		if (firstClick) {
			model.tryFlag(BoardLayout::keyboardCoords);
		}
	}

	if (key == KEY_SPACE) {
		checkFirstKey(model, BoardLayout::keyboardCoords);
		model.tryClick(BoardLayout::keyboardCoords);
	}
	
	if (key == KEY_ENTER) {
		checkFirstKey(model, BoardLayout::keyboardCoords);
		if (firstClick) {
			model.tryChording(BoardLayout::keyboardCoords);
		}
	} 
	
}

void Controller::checkFirstClick(BoardModel& model, std::optional<Coordinates>& cellCoords) {
	if (!firstClick) {
		model.assignMines(cellCoords.value());
		model.shouldRunTimer = true;
	}
	firstClick = true;
}

void Controller::checkFirstKey(BoardModel& model, Coordinates& c) {
	if (!firstClick) {
		model.assignMines(c);
		model.shouldRunTimer = true;
	}
	firstClick = true;
}
