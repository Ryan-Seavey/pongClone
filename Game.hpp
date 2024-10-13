//
// Created by ryanseavey on 10/12/24.
//

#ifndef MORTALKOMBATR_GAME_HPP
#define MORTALKOMBATR_GAME_HPP
#include <memory>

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
    bool initializationSuccessful;
    unsigned long TicksMinecraft;

public:
    Game();

    bool isInitialized() const;

    void RunLoop();

    void Shutdown();


};


#endif //MORTALKOMBATR_GAME_HPP
