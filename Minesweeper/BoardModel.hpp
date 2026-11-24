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
	int flags{0};
	int mines{ 10 };

	static std::vector<std::vector<Cell>> board;

	enum GameState {Won, Lost, Playing, Paused, Menu};

	enum Difficulty { Beginner, Intermediate, Expert};

	Difficulty difficulty {};

	void initializeBoard(Difficulty);

	void assignMines(const Coordinates&);

	void tryClick(const Coordinates&);

	void tryFlag(const Coordinates& c);

	GameState getState() const;

private:
	
	GameState state{ Playing };

	void assignNeighbors();

	void revealAllMines();

	void floodFill(const Coordinates& c);
};
