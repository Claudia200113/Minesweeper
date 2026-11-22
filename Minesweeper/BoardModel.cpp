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

void BoardModel::assignMines(const Coordinates& coords) {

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
			board[randomY][randomX].setNeighbors(-1);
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
			int ms = 0;
			//Check the cell is not a mine 
			if (!board[i][j].getIsMine()) {
				//Loop going through neighbor cells. Assigns int neighbors to all cells, including mines.
				for (int xOff = -1; xOff <= 1; xOff++) {
					for (int yOff = -1; yOff <= 1; yOff++) {
						int k = j + xOff; //Columns
						int l = i + yOff; //Rows
						//Makes sure that cells are inside the board. This applies for cells in the permiter.
						if (k > -1 && k < columns && l > -1 && l < rows) {
							if (board[l][k].getIsMine()) {
								ms++;
							}
						}
					}
				}
				board[i][j].setNeighbors(ms);
			}

		}
	}
}

void BoardModel::tryClick(const Coordinates& c) {
	Cell& currentCell = board[c.y][c.x];
	//COMENTARIOS
	if (currentCell.getCellState() == Cell::CellState::Revealed || currentCell.getCellState() == Cell::CellState::Flagged) {
		std::cout << "Already Revealed/Flagged " << "\n";
		return;
	}
	else if ((currentCell.getCellState() == Cell::CellState::Unrevealed) && !currentCell.getIsMine()) {
		std::cout << "Revealed " << "\n";
		currentCell.revealCell();
	}
	else if (currentCell.getIsMine()) {
		std::cout << "Lost, revelaing all mines " << "\n";
		revealAllMines();
		GameState::Lost;
	}
}

void BoardModel::tryFlag(const Coordinates& c) {
	Cell& currentCell = board[c.y][c.x];
	if (currentCell.getCellState() == Cell::CellState::Revealed || currentCell.getCellState() == Cell::CellState::Flagged) {
		currentCell.unrevealCell();
		//return;
	}
	else if (currentCell.getCellState() == Cell::CellState::Unrevealed) {
		currentCell.flagCell();
		std::cout << "Flagged " << "\n";
		flags++;
	}
}

BoardModel::GameState BoardModel::getState() const{
	return GameState::Playing;
}

void BoardModel::revealAllMines() {
	for (int i{ 0 }; i < rows; i++) { //Rows - Y
		for (int j{ 0 }; j < columns; j++) { //Columns - X
			if (board[i][j].getIsMine()) {
				board[i][j].revealCell();
			}
		}
	}
}