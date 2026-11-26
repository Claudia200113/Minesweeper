#include "View.hpp"
#include "BoardLayout.hpp"
#include <iostream>
#include "String"



void View::draw(const BoardModel& model) {
	ClearBackground(BLACK);
	Rectangle background{ 25,25,windowW - 50,windowH - 50 };
	Rectangle playArea{ 75,100,windowW - 150 ,windowH - 300 };
	Rectangle statsArea{ 75,windowH - 180,windowW - 150,130 };


	DrawRectangleRounded(background, 0.05, 8, SKYBLUE);
	DrawRectangleRounded({playArea.x - 8, playArea.y - 8, playArea.width +16, playArea.height + 16}, 0.05, 8, DARKBLUE);
	DrawRectangleRounded(playArea, 0.05, 8, BLUE);
	DrawRectangleRounded({ statsArea.x - 5, statsArea.y - 5, statsArea.width + 10, statsArea.height + 10 }, 0.05, 8, MAROON);
	DrawRectangleRounded(statsArea, 0.05, 8, ORANGE);
	drawText(230, 40, "MINESWEEPER", 50, BLACK);
	drawGrid(model);
	drawInidividualCells(model);
	drawStats(model);
	drawState(model);
	debug(model);
}


void View::drawGrid(const BoardModel& model) {
	Vector2 mp = GetMousePosition();
	std::optional<Coordinates> coords = BoardLayout::cellAt(mp);

	switch (model.difficulty) {
	case model.Beginner:
		cellS = 400 / model.columns;
		break;
	case model.Intermediate:
		cellS = 400 / model.columns;
		break;
	case model.Expert:
		cellS = 600 / model.columns;
		break;
	}


	BoardLayout::cellSize = cellS; 
	for (int i { 0 };i < model.rows; i ++) { //Rows
		for (int j{ 0 }; j < model.columns; j++) { //Columns
			Rectangle r{ j * cellS + leftB, i * cellS + topB, cellS, cellS };
			DrawRectangleRec(r, GRAY);
			DrawRectangleLinesEx(r, lineThickness, BLACK);
		}
	}


	//Draw highlighted cell
	if (model.getState() == BoardModel::Playing) {
		if (coords != std::nullopt) {
			//Retrieves the used cell and draws a yellow square on it
			Rectangle r = BoardLayout::cellRect(coords.value());
			DrawRectangleRec(r, YELLOW);
			DrawRectangleLinesEx(r, lineThickness, BLACK);
		}
	}

}

void View::debug(const BoardModel& model) {
	if (model.debugMode) {

		int fontSize = 20;
		Color c = BLACK;
		std::string s{};

		for (int i{ 0 }; i < model.rows; i++) { //Rows
			for (int j{ 0 }; j < model.columns; j++) { //Columns
				Rectangle r{ j * cellS + leftB, i * cellS + topB, cellS, cellS };
				if (model.board[i][j].getIsMine()) {
					DrawRectangleRec(r, RED);
				}
				else {
					drawText(r.x + cellS / 3, r.y + cellS / 3, s, fontSize, c);
					DrawRectangleLinesEx(r, lineThickness, BLACK);
					int neighbors = model.board[i][j].getNeighbors();
					DrawRectangleRec(r, LIGHTGRAY);
					DrawRectangleLinesEx(r, .5, BLACK);

					if (neighbors == -1) {
						DrawCircle(r.x + cellS / 2, r.y + cellS / 2, 5, RED);
					}
					else if (neighbors >= 1) {
						drawText(r.x + cellS / 3, r.y + cellS / 3, std::to_string(neighbors), 20, numberColors[neighbors - 1]);
					}
				}

			}
		}
	}
}

void View::drawText(const float& posX, const float& posY, const std::string text, const float& fontSize, const Color color) {
	Font font = GetFontDefault();
	DrawTextEx(font, text.c_str(), { posX, posY }, fontSize, 1.0f, color);
}

void View::drawInidividualCells(const BoardModel& model) {
		
	for (int i{ 0 }; i < model.rows; i++) { //Rows
		for (int j{ 0 }; j < model.columns; j++) { //Columns
			switch (model.board[i][j].getCellState()) {
			case Cell::CellState::Flagged:
				drawFlag({j,i});
				break;
			case Cell::CellState::Unrevealed:

				break;
			case Cell::CellState::Revealed:
				drawRevealedCells({ j,i }, model);
				break;
			}
		}
	}	
}

void View::drawRevealedCells(const Coordinates& coords, const BoardModel& model) {
	int neighbors = model.board[coords.y][coords.x].getNeighbors();
	Rectangle r = BoardLayout::cellRect(coords);
	DrawRectangleRec(r, LIGHTGRAY);
	DrawRectangleLinesEx(r, .5, BLACK);
	
	if (neighbors == -1) {
		DrawCircle(r.x + cellS / 2, r.y + cellS / 2, 5, RED);
	}
	else if (neighbors >= 1){
		//TO DO: Center text so it looks nice
		drawText(r.x + cellS / 4, r.y + cellS / 8, std::to_string(neighbors),20, numberColors[neighbors-1]);
	}
}

void View::drawFlag(const Coordinates& coords) {
	Rectangle r = BoardLayout::cellRect(coords);
	DrawRectangleRec(r, LIGHTGRAY);
	DrawRectangleLinesEx(r, .5, BLACK);
	DrawLine(r.x + cellS/3, r.y + cellS / 5, r.x + cellS/3, r.y + cellS, BLACK);
	DrawRectangleRec({r.x + cellS / 3, r.y + cellS/5, (float)cellS/2,(float)cellS / 2 }, RED);
}

void View::drawStats(const BoardModel& model) {
	//Draw Mine Counter
	Coordinates mineCPos{ 95, windowH - 150 };
	DrawCircle(mineCPos.x, mineCPos.y, 8, RED);
	drawText(mineCPos.x + 15, mineCPos.y -10 , TextFormat("Mine Counter: %d", model.mines - model.flags), 20, BLACK);
	//Draw Time Elapsed
	Coordinates timerPos{ 95, windowH - 100 };
	DrawCircle(timerPos.x, timerPos.y, 8, WHITE);
	//DrawLine(timerPos.x, timerPos.y + model.dt, timerPos.x + model.dt, timerPos.y+4, BLACK); TO DO: Add lines to the clock 
	drawText(timerPos.x + 15, timerPos.y-10, TextFormat("Time Elapsed: %.1f",model.dt), 20, BLACK);
	
	
}

void View::drawState(const BoardModel& model) {
	//Set GameState
	Coordinates cMessage{windowW - 260, 150};
	if (model.difficulty == model.Expert) {
		cMessage.x = 105;
		cMessage.y = windowH - 310;
	}

	switch (model.getState()) {
	case model.Playing:
		drawText(cMessage.x, cMessage.y, "Reveal a cell!", 22, BLACK);
		//Draw Smiley Face Button
		DrawRectangleRec({ (float)cMessage.x + 40, (float)cMessage.y + 45, 60,60 }, DARKGRAY);
		DrawRectangleRec({(float)cMessage.x + 45, (float)cMessage.y + 50, 50,50}, GRAY);
		break;
	case model.Lost:
		drawText(cMessage.x, cMessage.y, "YOU LOST! :(", 22, BLACK);
		break;
	case model.Won:
		//TO DO: Add screen shake and fireworks
		winningCelebration();
		drawText(cMessage.x, cMessage.y, "YOU WON!! :)", 22, BLACK);
		drawText(cMessage.x, cMessage.y + 40, TextFormat("Left Clicks: %d", model.leftClicks), 19, BLACK);
		drawText(cMessage.x, cMessage.y + 80, TextFormat("Right Clicks: %d", model.rightClicks), 19, BLACK);
		break;
	}
}

void View::winningCelebration() {

}
