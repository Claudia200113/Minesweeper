#pragma once
class Cell {
public:
	enum class CellState { Flagged, Unrevealed, Revealed};

	bool getIsMine() const;

	int getNeighbors() const;

	CellState getCellState();

private:
	
	bool isMine;

	int neighbors;

	CellState state;
};