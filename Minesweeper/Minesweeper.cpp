#include "raylib.h"
#include "raymath.h"
#include "View.hpp"
#include "Controller.hpp"
#include <iostream>


int main()
{
    BoardModel model;
    Controller controller;
    View view;

    {   
        InitWindow(view.windowW, view.windowH, "Ultimate Minesweeper");
        SetTargetFPS(60);
        view.loadTextures();

        while (!WindowShouldClose()) {
            controller.handleInput(model);

            BeginDrawing();
            view.draw(model);
            EndDrawing();
        }
    } 

    view.unloadTextures();
    CloseWindow();
    return 0;
}


