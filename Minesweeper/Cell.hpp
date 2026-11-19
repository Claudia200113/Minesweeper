#pragma once
class Cell {
public:
	enum class CellState { Flagged, Unrevealed, Revealed};

	bool getIsMine() const;

	int getNeighbors() const;

	CellState getCellState() const;

private:
	
	bool isMine;

	int neighbors;
};