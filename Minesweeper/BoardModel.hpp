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
	int mines{0};
	bool shouldRunTimer{ false };
	float dt{0};
	int leftClicks{ 0 };
	int rightClicks{ 0 };
	int usefulChords{0};
	int wastedChords{0};

	bool debugMode{false};

	static std::vector<std::vector<Cell>> board;

	enum GameState {Won, Lost, Playing, Paused, Menu};

	enum Difficulty { Beginner, Intermediate, Expert};

	Difficulty difficulty {};

	void initializeBoard(Difficulty);

	void assignMines(const Coordinates&);

	void tryClick(const Coordinates&);

	void tryFlag(const Coordinates& c);

	void tryChording(const Coordinates& c);

	GameState getState() const;

	void runTimer();

	void resetBoard();

	void pauseGame();

private:

	int clearedCells{0};

	GameState state{ Playing };

	void assignNeighbors();

	void lost(const Coordinates& c);

	void won();

	void floodFill(const Coordinates& c);

};
