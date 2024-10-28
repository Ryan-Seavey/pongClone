//
// Created by ryanseavey on 10/17/24.
//

#include <utility>

#include "animated.hpp"

void animated::update(float dT) {
    proletariat::update(dT);

    if(not animationFrames.empty()){
        currentFrame += FPS * dT;
    } else return;
    size_t animSize = animationFrames.size();
    while(currentFrame >= animSize){
        currentFrame -= animSize;
    }
}

void animated::setAnimTextures(std::vector<SDL_Texture *> &&txtr) {
    animationFrames = std::move(txtr);
    if(not animationFrames.empty()){
        currentFrame = 0.f;
        SetTexture(animationFrames[0]);
    }
}


