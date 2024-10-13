//
// Created by ryanseavey on 10/12/24.
//

#include "Game.hpp"
#include <SDL2/SDL.h>

#define WHITE 255,255,255,255

Game::Game()
: initializationSuccessful{true}, isRunning{},
WINDOW_H{255}, WINDOW_W{400} {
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
    } else {
        SDL_GetWindowSize(Window, &WINDOW_W, &WINDOW_H);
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
    SDL_SetRenderDrawColor(Renderma, WHITE);
    int thickness = 30;
    SDL_Rect ceiling{
        0, 0,
        WINDOW_W, thickness};
    SDL_Rect floor{
            0, WINDOW_H - thickness,
            WINDOW_W, thickness};
    SDL_Rect rwall{
            WINDOW_W - thickness, 0,
            thickness, WINDOW_H};
    SDL_RenderFillRect(Renderma, &ceiling);
    SDL_RenderFillRect(Renderma, &floor);
    SDL_RenderFillRect(Renderma, &rwall);


    SDL_RenderPresent(Renderma);
}
