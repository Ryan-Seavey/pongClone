//
// Created by ryanseavey on 10/18/24.
//

#include <utility>
#include <SDL2/SDL.h>
#include "../include/ship.hpp"
#include "../components/rysprite3d.hpp"
#include "../include/Game.hpp"


void ship::updateActor(float dT) {
    ryActor::updateActor(dT);
}

ship::ship(Game * boss) :
ryActor(boss), rightSpeed{}, downSpeed{} {
    std::shared_ptr<rysprite3d> asc = std::make_shared<rysprite3d>(this, 5);
        auto tex = boss->GetTexture("../zAssets/Ship01.png");
        if (!tex) {
            SDL_Log("Failed to load ship texture!");
        }
    addComponent(asc);
    boss->AddSprite(asc);
}

