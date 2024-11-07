//
// Created by ryanseavey on 10/12/24.
//

#ifndef MORTALKOMBATR_GAME_HPP
#define MORTALKOMBATR_GAME_HPP
#include <memory>
#include <deque>
#include <unordered_map>
#include <SDL2/SDL.h>
#include "ryVertexArray.hpp"
#include "Shader.hpp"

template <class T> using sp = std::shared_ptr<T>;
template <class T> using wp = std::weak_ptr<T>;
template <class T> using up = std::unique_ptr<T>;

class Game {

    int WINDOW_H;
    int WINDOW_W;

    class SDL_Window* Window;

    //class SDL_Renderer* Renderma; Goodbye renderer, hello context!
    SDL_GLContext myContext;

    up<ryVertexArray> spriteVertices_;
    up<Shader> spriteShader_;

    bool isRunning;

    bool isUpdatingActors;
    bool initializationSuccessful;
    unsigned long TicksMinecraft;
    std::deque<std::shared_ptr<class ryActor>> workers, freeAgents;
    std::deque<sp<class rysprite3d>> sodaSprite;

    std::unordered_map<std::string, class SDL_Texture *> pictures;

    sp<class ship> rocket;
public:

    Game();
    bool isInitialized() const;

    void RunLoop();

    void Shutdown();

    void AddActor(std::shared_ptr<ryActor>&&);

    void removeActor(std::shared_ptr<ryActor>);

    void AddSprite(const sp<class rysprite3d>&);

    struct SDL_Texture* GetTexture(const std::string& fileName);

    bool loadShaders();
private:
    void ProcessInput();
    void UpdateGame();
    void GenerateOutput();

    //constructor helpers
    void SDLmaker3000() noexcept;
    void GameMaker4000() noexcept;
    void ShaderMaker5000() noexcept;
    void initSpriteVertices();
};


#endif //MORTALKOMBATR_GAME_HPP
