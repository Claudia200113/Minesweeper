#pragma once
class Cell {
public:
	//As cells are the base units of the game I decided to keep the variables private and use getters and setters
	//rather than modifying the varibles directly. 

	enum CellState { Flagged, Unrevealed, Revealed, Marked};

	//Left as public since it wont affect the game logic, will only change the render of the cell.
	bool highlight{false};

	bool getIsMine() const;

	int getNeighbors() const;

	CellState getCellState() const;

	void setNeighbors(int n);

	void setAsMine();
	
	void revealCell();

	void flagCell();

	void unrevealCell();

	void resetCell();
	
	void markCell();


private:
	
	bool isMine {false};

	int neighbors {0};

	CellState state {Unrevealed};
};