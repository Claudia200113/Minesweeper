#include "Controller.hpp"

void Controller::handleInput(BoardModel& model) {

	//KeyBoard inputs
	const int key = GetKeyPressed();
	int index{ 0 };

	//Mouse inputs
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		model.initializeBoard(model.Beginner);
	}
	
}
