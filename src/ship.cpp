//
// Created by ryanseavey on 10/18/24.
//

#include <utility>

#include "../include/ship.hpp"
#include "../include/animated.hpp"
#include "../include/Game.hpp"


void ship::updateActor(float dT) {
    ryActor::updateActor(dT);
}

ship::ship(std::weak_ptr<Game> boss) :
ryActor(std::move(boss)), rightSpeed{}, downSpeed{} {
    std::shared_ptr<animated> asc = std::make_shared<animated>(shared_from_this());
    auto game = boss.lock();
    if(not game) return;
    std::vector<SDL_Texture*> anims = {
            //game->GetTexture("zAssets/rocket.png");
    };
}

