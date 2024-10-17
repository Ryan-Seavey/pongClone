//
// Created by ryanseavey on 10/12/24.
//

#ifndef MORTALKOMBATR_GAME_HPP
#define MORTALKOMBATR_GAME_HPP
#include <memory>
#include <deque>
template <class T> using sp = std::shared_ptr<T>;
template <class T> using wp = std::weak_ptr<T>;
template <class T> using up = std::unique_ptr<T>;

class Game {

    int WINDOW_H;
    int WINDOW_W;

    void ProcessInput();
    void UpdateGame();
    void GenerateOutput();
    void ResetBall();

    class SDL_Window* Window;
    class SDL_Renderer* Renderma;

    std::shared_ptr<class ryvec2> ballPos, paddlePos, ballVel;
    int paddleDir;

    bool isRunning;
    bool isUpdatingActors;
    bool initializationSuccessful;
    unsigned long TicksMinecraft;

    std::deque<std::shared_ptr<class ryActor>> workers, freeAgents;
    std::deque<sp<class rysprite>> pictures;

public:
    Game();

    bool isInitialized() const;

    void RunLoop();

    void Shutdown();

    void AddActor(std::shared_ptr<ryActor>&&);

    void removeActor(std::shared_ptr<ryActor>);

    void AddSprite(const sp<class rysprite>&);
};


#endif //MORTALKOMBATR_GAME_HPP
