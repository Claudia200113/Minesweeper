#pragma once
#include <array>
#include <vector>
#include "raylib.h"
#include "Cell.hpp"
#include "Coordinates.hpp"

class BoardModel {

public:
	static int columns;
	static int rows;

	static std::vector<std::vector<Cell>> board;

	enum GameState {Won, Lost, Playing, Paused};

	enum Difficulty { Beginner, Intermediate, Expert};

	Difficulty difficulty {};

	void initializeBoard(Difficulty);

	void assignMines(Coordinates&);

private:

	void assignNeighbors();

};
