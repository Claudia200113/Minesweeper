#pragma once
class Cell {
public:
	enum class CellState { Flagged, Unrevealed, Revealed};

	bool getIsMine() const;

	int getNeighbors() const;

	CellState getCellState() const;

	void setNeighbors(int n);

	void setAsMine();
	
	void revealCell();

	void flagCell();

	void unrevealCell();

private:
	
	bool isMine {false};

	int neighbors {0};

	CellState state {CellState::Unrevealed};
};