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

		if (board[randomY][randomX].getIsMine()) {
			std::cout << "Mine already at: " << randomX << "," << randomY << "\n";
			continue;
		}
		else {
			board[randomY][randomX].setAsMine();
			//board[randomY][randomX].setNeighbors(-1);
			std::cout << "Mine at: " << randomX << "," << randomY << "\n";
			mineCount++;
		}	
	}

	assignNeighbors();
}

void BoardModel::assignNeighbors() {
	//Loop going though the board
	for (int i{ 0 }; i < rows; i++) { //Rows - Y
		for (int j{ 0 }; j < columns; j++) { //Columns - X
			//Loop going through neighbor cells. Assigns int neighbors to all cells, including mines.
			for (int xOff = -1; xOff <= 1; xOff++) {
				for (int yOff = -1; yOff <= 1; yOff++) {
					int k = j + xOff;
					int l = i + yOff;
					//Makes sure that cells are inside the board. This applies for cells in the permiter.
					if (k > -1 && k < columns && l > -1 && l < rows) {
						if (board[l][k].getIsMine()) {
							board[i][j].sumNeighbor();
						}
					}
				}
			}

		}
	}
}
