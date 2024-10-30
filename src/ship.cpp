//
// Created by ryanseavey on 10/18/24.
//

#include <utility>
#include <SDL2/SDL.h>
#include "../include/ship.hpp"
#include "../components/animated.hpp"
#include "../include/Game.hpp"


void ship::updateActor(float dT) {
    ryActor::updateActor(dT);
}

ship::ship(Game * boss) :
ryActor(boss), rightSpeed{}, downSpeed{} {
    std::shared_ptr<animated> asc = std::make_shared<animated>(this, 5);
    std::vector<SDL_Texture*> anims = {
            boss->GetTexture("../zAssets/Ship01.png"),
            boss->GetTexture("../zAssets/Ship02.png"),
            boss->GetTexture("../zAssets/Ship03.png"),
            boss->GetTexture("../zAssets/Ship04.png"),
    };
    for (const auto& tex : anims) {
        if (!tex) {
            SDL_Log("Failed to load ship texture!");
        } else {
            SDL_Log("Rocket's animationFrames size is: %zu",anims.size());
        }
    }
    asc->setAnimTextures(std::move(anims));
    addComponent(asc);
    boss->AddSprite(asc);
}

