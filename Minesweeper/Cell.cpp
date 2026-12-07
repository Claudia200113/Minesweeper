#include "Cell.hpp"
#include "Audio.hpp"

bool Cell::getIsMine() const {

	return isMine;
}

int Cell::getNeighbors() const {
	return neighbors;
}

Cell::CellState Cell::getCellState() const {
	return state;
}

void Cell::setAsMine() {
	isMine = true;
}

void Cell::setNeighbors(int n) {
	neighbors = n;
}

void Cell::revealCell() {
	state = Revealed;
}

void Cell::flagCell() {
	Audio::playSound(Audio::soundID::Flag);
	state = Flagged;
}

void Cell::unrevealCell() {
	state = Unrevealed;
}

void Cell::markCell() {
	state = Marked;
}

void Cell::resetCell() {
	state = Unrevealed;
	neighbors = 0;
	isMine = false;
	highlight = false;
}
