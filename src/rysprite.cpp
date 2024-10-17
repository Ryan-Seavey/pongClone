//
// Created by ryanseavey on 10/16/24.
//

#include "../include/rysprite.hpp"
#include "../include/ryActor.hpp"
#include <SDL2/SDL.h>

void rysprite::SetTexture(SDL_Texture *texture) {
    myTexture = texture;
    SDL_QueryTexture(texture, nullptr, nullptr, &width, &height);
}

void rysprite::Draw(SDL_Renderer *renderer) {
    auto ptr = Boss.lock();
    if(not ptr && not myTexture) return;

    SDL_Rect r;
    r.w = static_cast<int>(width * ptr->getScale());
    r.h = static_cast<int>(height * ptr->getScale());
    r.x = static_cast<int>(ptr->getPos().x - r.w /2);
    r.y = static_cast<int>(ptr->getPos().y - r.h /2);

    SDL_RenderCopyEx(renderer,
                     myTexture,
                     nullptr,
                     &r,
                     ptr->getRotationDeg(),
                     nullptr,
                     SDL_FLIP_NONE);
}
