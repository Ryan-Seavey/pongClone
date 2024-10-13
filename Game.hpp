//
// Created by ryanseavey on 10/12/24.
//

#ifndef MORTALKOMBATR_GAME_HPP
#define MORTALKOMBATR_GAME_HPP


class Game {

    int WINDOW_H;
    int WINDOW_W;

    void ProcessInput();
    void UpdateGame();
    void GenerateOutput();

    class SDL_Window* Window;
    class SDL_Renderer* Renderma;

    bool isRunning;
    bool initializationSuccessful;

public:
    Game();

    bool isInitialized() const;

    void RunLoop();

    void Shutdown();


};


#endif //MORTALKOMBATR_GAME_HPP
