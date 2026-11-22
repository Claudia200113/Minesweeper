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

	enum GameState {Won, Lost, Playing, Paused, Menu};

	enum Difficulty { Beginner, Intermediate, Expert};

	Difficulty difficulty {};

	void initializeBoard(Difficulty);

	void assignMines(const Coordinates&);

	void tryClick(const Coordinates&);

	GameState getState() const;

private:
	
	GameState state{ Playing };

	void assignNeighbors();

	void revealAllMines();
};
