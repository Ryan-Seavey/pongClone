//
// Created by ryanseavey on 10/16/24.
//

#include "rysprite.hpp"
#include "../include/ryActor.hpp"
#include <SDL2/SDL.h>

void rysprite::SetTexture(SDL_Texture *texture) {
    myTexture = texture;
    SDL_QueryTexture(texture, nullptr, nullptr, &width, &height);
}

void rysprite::Draw(SDL_Renderer *renderer) {

    SDL_Rect r;
    r.w = static_cast<int>(width * Boss->getScale());
    r.h = static_cast<int>(height * Boss->getScale());
    r.x = static_cast<int>(Boss->getPos().x - r.w /2);
    r.y = static_cast<int>(Boss->getPos().y - r.h /2);
    SDL_Log("Drawing sprite at position: %d,%d with size: %d,%d", r.x, r.y, r.w, r.h);
    if (0 != SDL_RenderCopyEx(renderer,
                     myTexture,
                     nullptr,
                     &r,
                     Boss->getRotationDeg(),
                     nullptr,
                     SDL_FLIP_NONE)) std::abort();
}

void rysprite::update(float dT) {
    proletariat::update(dT);
}
