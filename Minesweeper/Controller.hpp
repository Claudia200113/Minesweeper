#pragma once
#include "BoardModel.hpp"
#include "BoardLayout.hpp"
#include "ButtonsLayout.hpp"

class Controller {
public:
	void handleInput(BoardModel& model);

private:

	bool firstClick{ false };

	void checkFirstClick(BoardModel& model, std::optional<Coordinates>& cellCoords);

	void checkFirstKey(BoardModel& model, Coordinates& cellCoords);

};