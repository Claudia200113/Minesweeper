#include "Cell.hpp"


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
	state = CellState::Revealed;
}

void Cell::flagCell() {
	state = CellState::Flagged;
}

void Cell::unrevealCell() {
	state = CellState::Unrevealed;
}