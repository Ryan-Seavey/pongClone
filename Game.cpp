//
// Created by ryanseavey on 10/12/24.
//

#include "Game.hpp"
#include <SDL2/SDL.h>

Game::Game() : initializationSuccessful{true}, isRunning{} {
    //go to the theatre
    int sdlResult = SDL_Init(SDL_INIT_VIDEO);
    if(sdlResult){
        SDL_Log("Uh oh! SDL couldn't even start! %s", SDL_GetError());
        initializationSuccessful = false;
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
        initializationSuccessful = false;
    }
    //Turn on the lights
    Renderma = SDL_CreateRenderer(
            Window,
            -1,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if(not Renderma){
        SDL_Log("O captain! My captain, the renderer initializes not! %s", SDL_GetError());
        initializationSuccessful = false;
    }













}

bool Game::isInitialized() const{
    return initializationSuccessful;
}

void Game::RunLoop() {
    isRunning = true;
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
    SDL_SetRenderDrawColor(
            Renderma,
            '!',      //R
            155,  //G
            'a', //B
            255 //A
            );
    SDL_RenderClear(Renderma);

    //TODO ... draw everything...

    SDL_RenderPresent(Renderma);
}
