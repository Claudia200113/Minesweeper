#pragma once
#include <array>
#include <vector>
#include "raylib.h"
#include "Cell.hpp"

class BoardModel {

public:

	static std::vector<std::vector<Cell>> board;

	enum GameState {Won, Lost, Playing, Paused};

	enum Difficulty { Beginner, Intermediate, Expert};

private:
	
	void initializeBoard(Difficulty);

	//POR HACER: Recibir la posiscion del mouse para saber donde fue el primer click
	void assignMines();
};
