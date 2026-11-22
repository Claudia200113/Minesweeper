#pragma once
class Cell {
public:
	enum class CellState { Flagged, Unrevealed, Revealed};

	bool getIsMine() const;

	int getNeighbors() const;

	CellState getCellState() const;

	void sumNeighbor();

	void setAsMine();

private:
	
	bool isMine {false};

	int neighbors {0};

	CellState state {CellState::Unrevealed};
};