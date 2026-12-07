#include "raylib.h"
#include "raymath.h"
#include "View.hpp"
#include "Controller.hpp"
#include "Audio.hpp"
#include <iostream>


int main()
{
    Audio audio;
    BoardModel model;
    Controller controller;
    View view;

    {   
        InitWindow(view.windowW, view.windowH, "Ultimate Minesweeper");
        InitAudioDevice();
        SetTargetFPS(60);
        view.loadTextures();
        audio.loadSounds();

        while (!WindowShouldClose()) {
            controller.handleInput(model);
            audio.updateBackGroundMusic();
            BeginDrawing();
            view.draw(model);
            EndDrawing();
        }
    } 

    audio.unloadSounds();
    view.unloadTextures();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}


