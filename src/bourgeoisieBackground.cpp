//
// Created by ryanseavey on 10/17/24.
//

#include "../include/bourgeoisieBackground.hpp"

void bourgeoisieBackground::update(float dT) {
    proletariat::update(dT);
}

void bourgeoisieBackground::Draw(struct SDL_Renderer *renderer) {
    rysprite::Draw(renderer);
}
