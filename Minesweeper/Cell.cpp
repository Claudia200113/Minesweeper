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

void Cell::sumNeighbor() {
	neighbors++;
}