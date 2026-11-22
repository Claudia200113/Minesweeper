#include "View.hpp"
#include "BoardLayout.hpp"
#include <iostream>
#include "String"

int leftB = BoardLayout::LEFT_PADDING;
int topB = BoardLayout::TOP_PADDING;
float lineThickness = 0.5;

void View::draw(const BoardModel& model) {
	ClearBackground(BLACK);
	Rectangle background{ 25,25,windowW - 50,windowH - 50 };
	Rectangle playArea{ 75,100,windowW - 150 ,windowH - 300 };
	Rectangle statsArea{ 75,windowH - 180,windowW - 150,130};

	DrawRectangleRounded(background, 0.05, 8, SKYBLUE);
	DrawRectangleRounded(playArea, 0.05, 8, BLUE);
	DrawRectangleRounded(statsArea, 0.05, 8, ORANGE);
	drawText(230, 40, "MINESWEEPER", 50, BLACK);
	drawGrid(model);
	drawInidividualCells(model);
	//debug(model);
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


	BoardLayout::cellSize = cellS; //PREGUNTAR si esta bien definir esto aqui. No queria que el model conociera o asignara el tamano de ls cells,
	// decidi definirlo en el view y luego asignarlo en el boardlayout.
	for (int i { 0 };i < model.rows; i ++) { //Rows
		for (int j{ 0 }; j < model.columns; j++) { //Columns
			Rectangle r{ j * cellS + leftB, i * cellS + topB, cellS, cellS };
			DrawRectangleRec(r, GRAY);
			DrawRectangleLinesEx(r, lineThickness, BLACK);
		}
	}


	//Draw highlighted cell
	if (coords != std::nullopt) {
		//Retrieves the used cell and draws a yellow rectangle on it
		Rectangle r = BoardLayout::cellRect(coords.value());
		DrawRectangleRec(r, YELLOW);
		DrawRectangleLinesEx(r, lineThickness, BLACK);
	}

}

void View::debug(const BoardModel& model) {
	//int leftB = BoardLayout::LEFT_PADDING;
	//int topB = BoardLayout::TOP_PADDING;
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
				int neig = model.board[i][j].getNeighbors();	
				switch (neig) {
				case 0:
					c = WHITE;
					s = "";
					break;
				case 1:
					c = BLUE;
					s = "1";
					//DrawRectangleRec(r, BLUE);
					break;
				case 2:
					c = LIME;
					s = "2";
					//DrawRectangleRec(r, LIME);
					break;
				case 3:
					c = MAROON;
					s = "3";
					//DrawRectangleRec(r, MAROON);
					break;
				case 4:
					c = DARKBLUE;
					s = "4";
					//DrawRectangleRec(r, DARKBLUE);
					break;
				case 5:
					c = BROWN;
					s = "5";
					//DrawRectangleRec(r, BROWN);
					break;
				case 6:
					c = SKYBLUE;
					s = "6";
					//DrawRectangleRec(r, SKYBLUE);
					break;
				case 7:
					c = BLACK;
					s = "7";
					//DrawRectangleRec(r, BLACK);
					break;
				case 8:
					c = GRAY;
					s = "8";
					//DrawRectangleRec(r, GRAY);
					break;
				}
				drawText(r.x + cellS / 3, r.y + cellS / 3, s, fontSize, c);
				DrawRectangleLinesEx(r, lineThickness, BLACK);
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
	Color c = BLACK;
	std::string s{};
	DrawRectangleRec(r, LIGHTGRAY);
	DrawRectangleLinesEx(r, .5, BLACK);

	switch (neighbors) {
	case -1: //PREGUNTAR. Cuando se general las minas se les asigna -1 y aqui hago un switch pero no se si deberia estar asi.
		//PREGUNTAR si deberia tener un game manager.
		DrawCircle(r.x + cellS / 2, r.y + cellS / 2, 5, RED);
		break;
	case 1:
		c = BLUE;
		s = "1";
		break;
	case 2:
		c = LIME;
		s = "2";
		break;
	case 3:
		c = MAROON;
		s = "3";
		break;
	case 4:
		c = DARKBLUE;
		s = "4";
		break;
	case 5:
		c = BROWN;
		s = "5";
		break;
	case 6:
		c = SKYBLUE;
		s = "6";
		break;
	case 7:
		c = BLACK;
		s = "7";
		break;
	case 8:
		c = GRAY;
		s = "8";
		break;
	}
	drawText(r.x + cellS / 3, r.y + cellS / 3, s, 20, c);
}

void View::drawFlag(const Coordinates& coords) {
	Rectangle r = BoardLayout::cellRect(coords);
	DrawRectangleRec(r, LIGHTGRAY);
	DrawRectangleLinesEx(r, .5, BLACK);
	DrawLine(r.x + cellS/3, r.y, r.x + cellS/3, r.y + cellS, BLACK);
	DrawRectangleRec({r.x + cellS / 3, r.y, (float)cellS/2,(float)cellS / 2 }, RED);
}
