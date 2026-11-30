#include "View.hpp"
#include "BoardLayout.hpp"
#include "ButtonsLayout.hpp"
#include <iostream>
#include "String"

void View::draw(const BoardModel& model) {
	ClearBackground(BLACK);
	Rectangle background{ 25,25,windowW - 50,windowH - 50 };
	View::playArea = {75,100,windowW - 150 ,windowH - 300 };
	Rectangle statsArea{ 75,windowH - 180,windowW - 150,130 };
	View::mp = GetMousePosition();
	View::coords = BoardLayout::cellAt(mp);

	DrawRectangleRounded(background, 0.05, 8, SKYBLUE);
	DrawRectangleRounded({playArea.x - 8, playArea.y - 8, playArea.width +16, playArea.height + 16}, 0.05, 8, DARKBLUE);
	DrawRectangleRounded(playArea, 0.05, 8, BLUE);
	DrawRectangleRounded({ statsArea.x - 5, statsArea.y - 5, statsArea.width + 10, statsArea.height + 10 }, 0.05, 8, MAROON);
	DrawRectangleRounded(statsArea, 0.05, 8, ORANGE);
	drawText(230, 40, "MINESWEEPER", 50, BLACK);
	drawGrid(model);
	drawInidividualCells(model);
	drawStats(model);
	drawStateReset(model);
	drawHighlitedCell(model);
	drawPause(model);
	debug(model);
}


void View::drawGrid(const BoardModel& model) {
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
					DrawRectangleLinesEx(r, .5, BLACK);

					if (neighbors == -1) {
						DrawCircle(r.x + cellS / 2, r.y + cellS / 2, 5, RED);
					}
					else if (neighbors >= 1) {
						drawText(r.x + cellS / 2.5, r.y + cellS / 4, std::to_string(neighbors), 20, numberColors[neighbors - 1]);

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

			Rectangle r = BoardLayout::cellRect({ j,i });
			switch (model.board[i][j].getCellState()) {
			case Cell::CellState::Flagged:
				drawFlag({ j,i });
				break;
			case Cell::CellState::Unrevealed:

				break;
			case Cell::CellState::Revealed:
			{
				int neighbors = model.board[i][j].getNeighbors();
				DrawRectangleRec(r, LIGHTGRAY);
				DrawRectangleLinesEx(r, .5, BLACK);

				if (neighbors == -1) {
					DrawCircle(r.x + cellS / 2, r.y + cellS / 2, 5, RED);
				}
				else if (neighbors >= 1) {
					//TO DO: Center text so it looks nice
					drawText(r.x + cellS / 2.5, r.y + cellS / 4, std::to_string(neighbors), 20, numberColors[neighbors - 1]);
				}
			}
				break;
			case Cell::CellState::Marked:
				drawText(r.x + cellS / 4, r.y + cellS / 4, "?", 20, WHITE);
				break;
			}

			//Highlights any flag wrongly assigned and the clicked mine
			if (model.board[i][j].highlight == true) {
				DrawRectangleRec(r, { 255,251,0,80 });
			}
		}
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

void View::drawStateReset(const BoardModel& model) {
	//Works with the button layout, sets reset button pos
	//Vector2 mp = GetMousePosition();
	float imageScale{0.2f};
	Coordinates cMessage{windowW - 260, 150};
	if (model.difficulty == model.Expert) {
		cMessage.x = 105;
		cMessage.y = windowH - 310;
	}
	//Creates reset button
	Rectangle resetB = { (float)cMessage.x + 45, (float)cMessage.y + 50, 50,50 };
	ButtonsLayout::resetButton = resetB;

	Vector2 imagePos{ resetB.x + resetB.width/5, resetB.y + resetB.height / 5 };
	int index = ButtonsLayout::buttonAt(mp);
	//Draw Smiley Face Button
	DrawRectangleRec({ (float)cMessage.x + 40, (float)cMessage.y + 45, 60,60 }, DARKGRAY);
	DrawRectangleRec(resetB, GRAY);

	switch (model.getState()) {
	case model.Playing:
		drawText(cMessage.x, cMessage.y, "Reveal a cell!", 22, BLACK);
		if (ButtonsLayout::clicking) {
			DrawTextureEx(clickingFace, imagePos, 0, imageScale, WHITE);

		}else{
			DrawTextureEx(playingFace, imagePos, 0, imageScale, WHITE);

		}
		break;
	case model.Lost:
		DrawPostGameStats(cMessage, model);
		drawText(cMessage.x, cMessage.y, "YOU LOST! :(", 22, BLACK);
		DrawTextureEx(lostFace, imagePos, 0, imageScale,WHITE);
		break;
	case model.Won:
		//TO DO: Add screen shake and fireworks
		winningCelebration();
		DrawPostGameStats(cMessage, model);
		DrawTextureEx(wonFace, imagePos, 0, imageScale, WHITE);
		drawText(cMessage.x, cMessage.y, "YOU WON!! :)", 22, BLACK);
		break;
	}

	

	//Draws a yellow rec on top of the reset button
	if (index == 1) DrawRectangleRec(resetB, { 255,251,0,80});
}

void View::winningCelebration() {

}

void View::unloadTextures() {
	UnloadTexture(wonFace);
	UnloadTexture(clickingFace);
	UnloadTexture(lostFace);
	UnloadTexture(playingFace);
}

void View::loadTextures() {
	View::wonFace = LoadTexture("../media/sunglasses.png");
	View::clickingFace = LoadTexture("../media/scream.png");
	View::lostFace = LoadTexture("../media/dizzy_face.png");
	View::playingFace = LoadTexture("../media/no_mouth.png");
	
}

void View::drawHighlitedCell(const BoardModel& model) {
	Rectangle r{};

	//Retrieves the used cell and draws a yellow square on it

	if (model.getState() == BoardModel::Playing) {
		//Handles Mouse input
		if (coords != std::nullopt) {
			r = BoardLayout::cellRect(coords.value());
		}
		//Handles Keyboard input
		else {
			r = BoardLayout::cellRect(BoardLayout::keyboardCoords);

		}

		DrawRectangleRec(r, {253,249,0,150});
		DrawRectangleLinesEx(r, lineThickness, BLACK);
	}

}

void View::drawPause(const BoardModel& model) {
	//Creates pause button
	Rectangle pauseB = { windowW - 100, 40, 30,30 };
	ButtonsLayout::pauseButton = pauseB;
	DrawRectangleRec({ pauseB.x - 4, pauseB.y - 4, pauseB.width + 8, pauseB.height + 8 }, DARKGRAY);
	DrawRectangleRec(pauseB, GRAY);
	DrawLineEx({ pauseB.x + pauseB.width / 3, pauseB.y + 5 }, { pauseB.x + pauseB.width / 3, pauseB.y + 25 }, 4, BLACK);
	DrawLineEx({pauseB.x + 20, pauseB.y + 5}, { pauseB.x + 20, pauseB.y + 25}, 4, BLACK);
	void DrawLineEx(Vector2 startPos, Vector2 endPos, float thick, Color color);

	int index = ButtonsLayout::buttonAt(mp);
	//Draws a yellow rec on top of the pause button
	if (index == 2) DrawRectangleRec(pauseB, { 255,251,0,80 });

	//Hides board when game is paused
	if (model.getState() == model.Paused) {
		DrawRectangleRec(playArea, BLACK);
		drawText(playArea.width/2 - 20, playArea.height/2 + 20, "PAUSED", 50, WHITE);
	}
}

void View::DrawPostGameStats(const Coordinates& cMessage, const BoardModel& model) {
	drawText(cMessage.x, cMessage.y + 150, TextFormat("Left Clicks: %d", model.leftClicks), 19, BLACK);
	drawText(cMessage.x, cMessage.y + 190, TextFormat("Right Clicks: %d", model.rightClicks), 19, BLACK);
	drawText(cMessage.x, cMessage.y + 230, TextFormat("Useful Chords: %d", model.usefulChords), 19, BLACK);
	drawText(cMessage.x, cMessage.y + 270, TextFormat("Wasted Chords: %d", model.wastedChords), 19, BLACK);
}