#include "View.hpp"

void View::draw(const BoardModel& model) {
	ClearBackground(BLACK);
	Rectangle background{ 25,25,windowW - 50,windowH - 50 };
	Rectangle playArea{ 75,100,windowW - 150,windowH - 300 };
	Rectangle statsArea{ 75,windowH - 180,windowW - 150,130};


	DrawRectangleRounded(background, 0.05, 8, SKYBLUE);
	DrawRectangleRounded(playArea, 0.05, 8, BLUE);
	DrawRectangleRounded(statsArea, 0.05, 8, ORANGE);
	drawText(230, 40, "MINESWEEPER", 50, BLACK);
}


void View::drawGrid(const BoardModel& model) {
	/*for (model.board.max_size) {
		Rectangle(x, y, w, h);
	}*/

}

void View::drawSingleCell(Cell::CellState state, int neighbors) {

}

void View::drawText(const float& posX, const float& posY, const std::string text, const float& fontSize, const Color color) {
	Font font = GetFontDefault();
	DrawTextEx(font, text.c_str(), { posX, posY }, fontSize, 1.0f, color);
}
