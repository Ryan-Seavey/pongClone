//
// Created by ryanseavey on 10/12/24.
//

#include "../include/Game.hpp"
#include "../include/ryvec2.hpp"
#include "../include/ryActor.hpp"
#include "../include/rysprite.hpp"
#include "../include/ship.hpp"
#include "../include/bourgeoisieBackground.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <algorithm>

#define WHITE 255,255,255,255
#define thickness 30
#define paddleH 250

Game::Game()
: initializationSuccessful{true}, isRunning{},
WINDOW_H{255}, WINDOW_W{400},
TicksMinecraft{}, paddleDir{}, isUpdatingActors{} {
    SDLmaker3000();
    GameMaker4000();

}

void Game::SDLmaker3000() noexcept {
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

    IMG_Init(IMG_INIT_PNG);
}

void Game::GameMaker4000() noexcept {
    rocket = std::make_shared<ship>(shared_from_this());
    rocket->getPos() = {200.f, 384.f};
    rocket->getScale() = 1.5f;

    sp<ryActor> temp = std::make_shared<ryActor>(shared_from_this());
    temp->getPos() = {512.f, 384.f};

    auto bg = std::make_unique<bourgeoisieBackground>(temp);
    bg->setScreenSize({1024.0f, 768.0f});
    bg->setBGTextures({GetTexture("Assets/Farback01.png"), GetTexture("Assets/Farback02.png")});
    bg->setScrollSpeed(-200.f);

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

    paddleDir = 0;
    if(state[SDL_SCANCODE_W]){
        paddleDir = - 1;
    }
    if(state[SDL_SCANCODE_S]){
        paddleDir = 1;
    }

}

void Game::UpdateGame() {
    const unsigned long timeout = TicksMinecraft + 16;
    while(SDL_GetTicks64() < timeout);

    float deltaTiempo{(SDL_GetTicks64() - TicksMinecraft) / 1000.f};
    if(deltaTiempo > 0.05f) deltaTiempo = 0.05f;

    isUpdatingActors = true;
    for(const auto& actor : workers){
        actor->update(deltaTiempo);
    }
    isUpdatingActors = false;

    for(auto& pending : freeAgents){
        workers.push_back(std::move(pending));
    }
    freeAgents.clear();

    erase_if(workers, [](const std::shared_ptr<ryActor>& f){
        return f->getState() == ryActor::Dead;
    });

    if(paddleDir){
        paddlePos->y += paddleDir * 300.f * deltaTiempo;

        if(paddlePos->y < (paddleH/2) + thickness) paddlePos->y = (paddleH/2) + thickness;
        if(paddlePos->y > (WINDOW_H - paddleH/2) - thickness) paddlePos->y = (WINDOW_H - paddleH/2) - thickness;

    }

    ballPos->x += ballVel->x * deltaTiempo;
    ballPos->y += ballVel->y * deltaTiempo;

    //Collision detection
    if((ballPos->y <= thickness && ballVel->y < 0.f) || (ballPos->y >= WINDOW_H - thickness && ballVel-> y > 0.f)) ballVel->y *= -1;
    float diff = std::abs(ballPos->y - paddlePos->y);
    if(ballPos -> x < - thickness) ResetBall();
    if(
            (ballPos-> x <= paddlePos->x + thickness &&
            diff <= paddleH /2.0f) ||
            ballPos-> x >= WINDOW_W-thickness
            )
        ballVel->x *= -1.f;



    TicksMinecraft = SDL_GetTicks64();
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

    SDL_Rect ball(
            static_cast<int>(ballPos->x - thickness/2.0f),
            static_cast<int>(ballPos->y - thickness/2.0f),
            thickness,
            thickness
            );
    SDL_Rect paddle(
            static_cast<int>(paddlePos->x - thickness/2.0f),
            static_cast<int>(paddlePos->y - paddleH/2.0f),
            thickness,
            paddleH
    );
    SDL_RenderFillRect(Renderma, &ball);
    SDL_RenderFillRect(Renderma, &paddle);



    SDL_RenderPresent(Renderma);
}

void Game::ResetBall() {
    ballPos->x = WINDOW_W/2;
    ballPos->y = WINDOW_H/2;
    ballVel->x = -200.0f;
    ballVel->y = 235.0f;
}

void Game::AddActor(std::shared_ptr<ryActor>&& a) {
    if (isUpdatingActors) {
        freeAgents.push_back(std::move(a));
    } else {
        workers.push_back(std::move(a));
    }
}

void Game::AddSprite(const sp<rysprite>& ptr) {
        auto iter = pictures.rbegin();
        for(; iter != pictures.rend() && ptr->getDrawOrder() < (*iter)->getDrawOrder(); ++iter);
        pictures.insert(iter.base(), ptr);
}

void Game::removeActor(std::shared_ptr<ryActor>) {

}

SDL_Texture * Game::GetTexture(const std::string &fileName) {
    return nullptr;
}
