#pragma once
#include "BoardModel.hpp"

class Controller {
public:
	void handleInput(BoardModel& model);

private:

	bool firstClick{ false };

};