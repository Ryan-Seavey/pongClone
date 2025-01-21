//
// Created by ryanseavey on 10/12/24.
//

#include "../include/Game.hpp"
#include "../util/ryvec2.hpp"
#include "../include/ryActor.hpp"
#include "../components/rysprite3d.hpp"
#include "../include/ship.hpp"
#include "../components/bourgeoisieBackground.hpp"
#include "../components/animated.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <algorithm>
#include <GL/glew.h>
#include "../include/ryVertexArray.hpp"
#include "../include/Shader.hpp"

#define WHITE 255,255,255,255
#define thickness 30
#define paddleH 250

Game::Game()
: initializationSuccessful{}, isRunning{},
WINDOW_H{255}, WINDOW_W{400},
TicksMinecraft{}, isUpdatingActors{} {
    SDLmaker3000();
    GameMaker4000();
    ShaderMaker5000();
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
            SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_OPENGL
    );
    if(not Window){
        SDL_Log("O captain! My captain, the Window ship hath not even left port! %s", SDL_GetError());
        initializationSuccessful = false;
    } else {
        SDL_GetWindowSize(Window, &WINDOW_W, &WINDOW_H);
    }
    //Turn on the--now OpenGL--lights
    SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_PROFILE_MASK,
            SDL_GL_CONTEXT_PROFILE_CORE);

    //version 3.3
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

    //set colors' bits
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);

    //mmmm double buffering (I don't know what double buffering is)
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, true);
    //mmmm hardware acceleration...
    SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, true);

    myContext = SDL_GL_CreateContext(Window);

    glewExperimental = GL_TRUE;
    if(glewInit() != GLEW_OK){
        SDL_Log("Glew has fallen...");
    }
    glGetError();

    IMG_Init(IMG_INIT_PNG);
}

void Game::GameMaker4000() noexcept {

    // sp<ryActor> temp = std::make_shared<ryActor>(this);
    // temp->getPos() = {WINDOW_W/2.f, WINDOW_H/2.f};

//    auto bg = std::make_shared<bourgeoisieBackground>(temp.get());
//    bg->setScreenSize({static_cast<float>(WINDOW_W),static_cast<float>(WINDOW_H)});
//    bg->setBGTextures({GetTexture("../zAssets/Farback01.png"), GetTexture("../zAssets/Farback02.png")});
//    bg->setScrollSpeed(-100.f);
//    AddSprite(bg);
//    temp->addComponent(bg);
//
//    bg = std::make_shared<bourgeoisieBackground>(temp.get(), 50);
//    bg->setScreenSize({static_cast<float>(WINDOW_W), static_cast<float>(WINDOW_H)});
//    bg->setBGTextures({
//                              GetTexture("../zAssets/Stars.png"),
//                              GetTexture("../zAssets/Stars.png")
//                      });
//    bg->setScrollSpeed(-200.f);
//    AddSprite(bg);
//    temp->addComponent(bg);
//    AddActor(std::move(temp));

//   rocket = std::make_shared<ship>(this);
//   rocket->getPos() = {200.f, 384.f};
//   rocket->setScale(1.5f);
//   AddActor(std::move(rocket));

    initializationSuccessful = true;
}

void Game::ShaderMaker5000() noexcept {
    loadShaders();
    initSpriteVertices();
}

bool Game::isInitialized() const{
    return initializationSuccessful;
}

void Game::RunLoop() {
    //if(not initializationSuccessful) GameMaker4000();
    isRunning = true;
    while(isRunning){
        ProcessInput();
        UpdateGame();
        GenerateOutput();
    }
}

void Game::Shutdown() {
    SDL_GL_DeleteContext(myContext);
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



    TicksMinecraft = SDL_GetTicks64();
}

void Game::GenerateOutput() {
    glClearColor(
            '!'/255.f,      //R
            155/255.f,  //G
            'a'/255.f, //B
            1 //A
            );
    glClear(GL_COLOR_BUFFER_BIT);

    spriteShader_->setActive();
    spriteVertices_->setActive();

    for(const auto& sprite : sodaSprite)
        sprite->Draw(spriteShader_.get());


    //SDL_RenderPresent(Renderma);
    SDL_GL_SwapWindow(Window);
}



void Game::AddActor(std::shared_ptr<ryActor>&& a) {
    if (isUpdatingActors) {
        freeAgents.push_back(std::move(a));
    } else {
        workers.push_back(std::move(a));
    }
}

void Game::AddSprite(const sp<rysprite3d>& ptr) {
        auto iter = sodaSprite.rbegin();
        for(; iter != sodaSprite.rend() && ptr->getDrawOrder() < (*iter)->getDrawOrder(); ++iter);
        sodaSprite.insert(iter.base(), ptr);
}

void Game::removeActor(std::shared_ptr<ryActor>) {

}

SDL_Texture * Game::GetTexture(const std::string &fileName) {
    SDL_Texture * tex{};

    SDL_Surface * surf{IMG_Load(fileName.c_str())};
    if(not surf){
        SDL_Log("No textures here, ese %s", fileName.c_str());
        return nullptr;
    }
    //tex = SDL_CreateTextureFromSurface(Renderma, surf);
    SDL_FreeSurface(surf);

    pictures.emplace(fileName, tex);
    return nullptr;
}

void Game::initSpriteVertices() {
    float vertexBuffer[] = {
            -0.5f, 0.5f, 0.0f,
            0.5f, 0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            -0.5f, -0.5f, 0.0f
    };
    unsigned indexBuffer [] = {
            0, 1, 2,
            2, 3, 0
    };
    spriteVertices_ = std::make_unique<ryVertexArray>(vertexBuffer, 4, indexBuffer, 6);
}

bool Game::loadShaders() {
    spriteShader_ = std::make_unique<Shader>();
    bool stat = spriteShader_->load("../shaders/Basic.vert", "../shaders/Basic.frag");
    if(not stat){
        SDL_Log("loadShaders() in game failed!");
        exit(-1);
    }
    spriteShader_->setActive();
    return stat;
}