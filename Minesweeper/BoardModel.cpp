#include "BoardModel.hpp"
#include "BoardLayout.hpp"

int columns{9};
int rows{9};
int mines{10};

std::vector<std::vector <Cell>> BoardModel::board;

void BoardModel::initializeBoard(BoardModel::Difficulty dif) {
	switch (dif) {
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

	BoardLayout::cellSize = BoardLayout::GameArea / BoardModel::board[0].size();
}

void BoardModel::assignMines() {

}

