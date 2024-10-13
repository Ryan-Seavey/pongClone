//
// Created by ryanseavey on 10/12/24.
//

#ifndef MORTALKOMBATR_GAME_HPP
#define MORTALKOMBATR_GAME_HPP


class Game {

    void ProcessInput();
    void UpdateGame();
    void GenerateOutput();

    class SDL_Window* Window;

    bool isRunning;

public:
    Game() : Window{nullptr}, isRunning{true} {}

    bool Initialize();

    void RunLoop();

    void Shutdown();


};


#endif //MORTALKOMBATR_GAME_HPP
