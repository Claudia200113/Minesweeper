#pragma once
#include <array>
#include <vector>
#include "raylib.h"
#include "Cell.hpp"

class BoardModel {

public:
	static int columns;
	static int rows;

	static std::vector<std::vector<Cell>> board;

	enum GameState {Won, Lost, Playing, Paused};

	enum Difficulty { Beginner, Intermediate, Expert};

	void initializeBoard(Difficulty);

	Difficulty diff {};
private:
	


	//POR HACER: Recibir la posiscion del mouse para saber donde fue el primer click
	void assignMines();
};
