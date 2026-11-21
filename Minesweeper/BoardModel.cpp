#include "BoardModel.hpp"
#include "BoardLayout.hpp"
#include <iostream>
#include <random>


int BoardModel::columns{9};
int BoardModel::rows{9};
int mines{10};

std::vector<std::vector <Cell>> BoardModel::board;



void BoardModel::initializeBoard(BoardModel::Difficulty dif) {
	difficulty = dif;
	switch (difficulty) {
	case BoardModel::Difficulty::Beginner:
		columns = 9;
		rows = 9;
		mines = 10;
		break;
	case BoardModel::Difficulty::Intermediate:
		columns = 16;
		rows = 16;
		mines = 40;
		break;
	case BoardModel::Difficulty::Expert:
		columns = 30;
		rows = 16;
		mines = 99;
		break;
	}

	board.resize(rows);

	for (int i = 0; i < rows; i++) {
		board[i].resize(columns);
	}
}

void BoardModel::assignMines(Coordinates& coords) {

	int mineCount{0};

	while (mineCount < mines)
	{
		std::random_device rd;
		std::mt19937 gen(rd());

		std::uniform_int_distribution<> distX(0, columns - 1);
		std::uniform_int_distribution<> distY(0, rows - 1);

		int randomX = distX(gen);
		int randomY = distY(gen);

		if (randomX == coords.x && randomY == coords.y) {
			std::cout << "Mine was same as click at: " << randomX << "," << randomY << "\n";
			continue;
		} 

		if (board[randomX][randomY].getIsMine()) {
			continue;
			std::cout << "Mine already at: " << randomX << "," << randomY << "\n";
		}
		else {
			board[randomX][randomY].setAsMine();
			mineCount++;
			std::cout << "Mine at: " << randomX << "," << randomY << "\n";
		}
	
	}

	
}

