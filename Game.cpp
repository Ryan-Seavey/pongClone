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
            400,
            225,
            SDL_WINDOW_FULLSCREEN_DESKTOP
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
    SDL_Event evento;

    while(SDL_PollEvent(&evento)){
        switch (evento.type){
            case SDL_QUIT:
                isRunning = false;
                break;
        }
    }
    const Uint8 * state = SDL_GetKeyboardState(nullptr);

    if(state[SDL_SCANCODE_ESCAPE]){
        isRunning = false;
    }


}

void Game::UpdateGame() {

}

void Game::GenerateOutput() {

}
