//
// Created by ryanseavey on 10/12/24.
//

#include "Game.hpp"
#include <SDL2/SDL.h>

bool Game::Initialize() {
    //go to the theatre
    int sdlResult = SDL_Init(SDL_INIT_VIDEO);
    if(sdlResult){
        SDL_Log("Uh oh! SDL couldn't even start! %s", SDL_GetError());
        return false;
    }
    //open the curtains
    Window = SDL_CreateWindow(
            "Choose your destiny.",
            100,
            100,
            1024,
            768,
            0
            );
    if(not Window){
        SDL_Log("O captain! My captain, the Window ship hath not even left port! %s", SDL_GetError());
        return false;
    }














    return true;
}

void Game::RunLoop() {
    while(isRunning){
        ProcessInput();
        UpdateGame();
        GenerateOutput();
    }
}

void Game::Shutdown() {
    SDL_DestroyWindow(Window);
    SDL_Quit();
}

void Game::ProcessInput() {

}

void Game::UpdateGame() {

}

void Game::GenerateOutput() {

}
