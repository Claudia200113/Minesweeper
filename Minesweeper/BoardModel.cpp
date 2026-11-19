#include "BoardModel.hpp"

int columns{9};
int rows{9};
int mines{10};

void initializeBoard(BoardModel::Difficulty dif) {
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

	for (int i = 0; i < columns; i++) {
		for (int j = 0; j < rows; j++) {
			//BoardModel::board[i][j] = Cell();
		}
	}
}

void assignMines() {

}

