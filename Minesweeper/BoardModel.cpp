#include "BoardModel.hpp"
#include "BoardLayout.hpp"
#include "Audio.hpp"
#include <iostream>
#include <random>
#include <algorithm>
#include <iterator>


int BoardModel::columns{9};
int BoardModel::rows{9};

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
	std::vector<int> xNearPlayer;
	std::vector<int> yNearPlayer;

	//Stores the cells around the clicked cell so no mines are set. Ensures cascade on the first click.
	for (int xOff = -1; xOff <= 1; xOff++) {
		for (int yOff = -1; yOff <= 1; yOff++) {
			int k = coords.x + xOff; //Columns
			xNearPlayer.push_back(k);
			int l = coords.y + yOff; //Rows
			yNearPlayer.push_back(l);
		}
	}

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

		if (std::find(std::begin(xNearPlayer), std::end(xNearPlayer), randomX) != std::end(xNearPlayer)
		&& std::find(std::begin(yNearPlayer), std::end(yNearPlayer), randomY) != std::end(yNearPlayer)) {
			std::cout << "Mine close to player: " << randomX << "," << randomY << "\n";
			continue;
		}

		if (board[randomY][randomX].getIsMine()) {
			std::cout << "Mine already at: " << randomX << "," << randomY << "\n";
			continue;
		}
		
	

		board[randomY][randomX].setAsMine();
		board[randomY][randomX].setNeighbors(-1);
		std::cout << "Mine at: " << randomX << "," << randomY << "\n";
		mineCount++;
		
	}

	assignNeighbors();
	xNearPlayer.clear();
	yNearPlayer.clear();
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
	if(state == Playing){
		leftClicks++;
		Cell& currentCell = board[c.y][c.x];
		if (currentCell.getCellState() == Cell::CellState::Revealed || currentCell.getCellState() == Cell::CellState::Flagged) {
			std::cout << "Already Revealed/Flagged " << "\n";
			return;
		}
		else if (((currentCell.getCellState() == Cell::CellState::Unrevealed || currentCell.getCellState() == Cell::CellState::Marked)) && !currentCell.getIsMine()) {
			Audio::playSound(Audio::soundID::Reveal);
			currentCell.revealCell();
			clearedCells++;
			if(currentCell.getNeighbors() == 0) floodFill(c);
		}
		else if (currentCell.getIsMine()) {
			lost(c);
		}
		won();
	}

}

void BoardModel::tryFlag(const Coordinates& c) {
	if (state == Playing) {
		Cell& currentCell = board[c.y][c.x];
		if (state == BoardModel::Playing) {
			rightClicks++;
			if (currentCell.getCellState() == Cell::CellState::Flagged) {
				currentCell.markCell();
			}
			else if (currentCell.getCellState() == Cell::CellState::Marked) {
				currentCell.unrevealCell();
			}
			else if (currentCell.getCellState() == Cell::CellState::Unrevealed) {
				currentCell.flagCell();
				flags++;
			}
		}
	}
}

void BoardModel::tryChording(const Coordinates& c) {
	int mines = board[c.y][c.x].getNeighbors();
	std::vector<Coordinates> unrevealCells{};
	int flags{0};
	if (board[c.y][c.x].getCellState() == Cell::CellState::Revealed){
		for (int xOff = -1; xOff <= 1; xOff++) {
			for (int yOff = -1; yOff <= 1; yOff++) {
				int k = c.x + xOff; //Columns
				int l = c.y + yOff; //Rows
				//Makes sure that cells are inside the board. This applies for cells in the permitter.
				if (k > -1 && k < columns && l > -1 && l < rows) {
					if (board[l][k].getCellState() == Cell::CellState::Flagged) {
						flags++;
					}
					if (board[l][k].getCellState() == Cell::CellState::Unrevealed || board[l][k].getCellState() == Cell::CellState::Marked) {
						unrevealCells.push_back({k,l});
					}
				}
			}
		}
	

		if (mines == flags) {
			usefulChords++;
			for (int m{ 0 }; m < unrevealCells.size(); m++) {
				Cell& c = board[unrevealCells[m].y][unrevealCells[m].x];
				c.revealCell();
				if (c.getNeighbors() == 0) {
					floodFill(unrevealCells[m]); 
					std::cout << "Called flood: " << unrevealCells[m].x << "," << unrevealCells[m].y << "\n";
				} 
				if (c.getIsMine()) {
					lost({ unrevealCells[m] });
				} 
			}
		}
		else {
			//Handles when chording is called, but the number of flag around the cell does not match the neighbors shown.
			wastedChords++;
		}
	}
	else {
		//Handles when click is not valid. Ex: Cell is flagged/marked/unrevealed.
		wastedChords++;
	}

	unrevealCells.clear();
	
}

BoardModel::GameState BoardModel::getState() const{
	return state;
}

void BoardModel::lost(const Coordinates& c) {
	state = Lost;
	shouldRunTimer = false;
	Audio::playSound(Audio::soundID::Explosion);
	//Highlights clicked cell
	for (int i{ 0 }; i < rows; i++) { //Rows - Y
		for (int j{ 0 }; j < columns; j++) { //Columns - X

			//Reveals all cells
			if (board[i][j].getIsMine()) {
				board[i][j].revealCell();
			}

			//Highlights wrongly flagged cells
			if (!board[i][j].getIsMine() && board[i][j].getCellState() == Cell::Flagged) {
				board[i][j].highlight = true;
			}
		}
	}
	board[c.y][c.x].highlight = true;
}

void BoardModel::won() {
	if (clearedCells + mines == rows * columns) {
		Audio::playSound(Audio::soundID::Win);
		state = Won;
		shouldRunTimer = false;
		for (int i{ 0 }; i < rows; i++) { //Rows - Y
			for (int j{ 0 }; j < columns; j++) { //Columns - X
				if (board[i][j].getIsMine() && board[i][j].getCellState() == Cell::Unrevealed) {
					board[i][j].flagCell();
				}
			}
		}
	}


}

void BoardModel::floodFill(const Coordinates& c) {
	for (int xOff = -1; xOff <= 1; xOff++) {
		for (int yOff = -1; yOff <= 1; yOff++) {
			int k = c.x + xOff; //Columns
			int l = c.y + yOff; //Rows
			//Makes sure that cells are inside the board. This applies for cells in the permiter.
			if (k > -1 && k < columns && l > -1 && l < rows) {
				if (!board[l][k].getIsMine() && board[l][k].getCellState() == Cell::CellState::Unrevealed) {
					board[l][k].revealCell();
					clearedCells++;
					if (board[l][k].getNeighbors() == 0) {
						floodFill({k,l});
					}
				}
			}
		}
	}
}

void BoardModel::runTimer() {
	if(shouldRunTimer) dt += GetFrameTime();
}

void BoardModel::resetBoard() {
	shouldRunTimer = false;
	clearedCells = 0;
	dt = 0;
	flags = 0;
	rightClicks = 0;
	leftClicks = 0;
	state = Playing;
	for (int i{ 0 }; i < rows; i++) { //Rows - Y
		for (int j{ 0 }; j < columns; j++) { //Columns - X
			board[i][j].resetCell();
		}
	}
}

void BoardModel::pauseGame() {
	//Handles if the game was already paused
	if (state == Paused) {
		shouldRunTimer = true;
		state = Playing;
	}
	//Handles pausing the game 
	else {
		state = Paused;
		shouldRunTimer = false;
	}
}