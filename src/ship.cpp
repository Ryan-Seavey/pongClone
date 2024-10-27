//
// Created by ryanseavey on 10/18/24.
//

#include <utility>

#include "../include/ship.hpp"
#include "../components/animated.hpp"
#include "../include/Game.hpp"


void ship::updateActor(float dT) {
    ryActor::updateActor(dT);
}

ship::ship(Game * boss) :
ryActor(boss), rightSpeed{}, downSpeed{} {
    std::shared_ptr<animated> asc = std::make_shared<animated>(this);
    std::vector<SDL_Texture*> anims = {
            boss->GetTexture("zAssets/rocket.png")
    };
}

