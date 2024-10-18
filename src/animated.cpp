//
// Created by ryanseavey on 10/17/24.
//

#include <utility>

#include "../include/animated.hpp"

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

animated::animated(std::weak_ptr<ryActor> owner, int uO) : rysprite(std::move(owner), uO) {

}
