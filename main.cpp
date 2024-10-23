#include <iostream>
#include "include/Game.hpp"

//Y'know if y'think aboot it,
//main really just purely is the entry point into this whole debacle,
//don't ya know?
int main() {
    sp<Game> game = std::make_shared<Game>();
    game->RunLoop();
    game->Shutdown();
    return EXIT_SUCCESS;
}
