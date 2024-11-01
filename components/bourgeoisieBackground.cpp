//
// Created by ryanseavey on 10/17/24.
//

#include <SDL2/SDL.h>
#include "bourgeoisieBackground.hpp"
#include "../include/ryActor.hpp"

void bourgeoisieBackground::update(float dT) {
    proletariat::update(dT);
    for(auto& texture : textures){
        texture.offset.x += scrollSpeed * dT;
        if(texture.offset.x < -screenSize.x){
            texture.offset.x = (textures.size() -  1ul)* screenSize.x -1ul;
        }
    }
}

void bourgeoisieBackground::Draw(struct SDL_Renderer *renderer) {
    for (auto& bg : textures){
        SDL_Rect r;

        r.w = static_cast<int>(screenSize.x);
        r.h = static_cast<int>(screenSize.y);

        r.x = static_cast<int>(Boss->getPos().x - r.w / 2 + bg.offset.x);
        r.y = static_cast<int>(Boss->getPos().y - r.h / 2 + bg.offset.y);

        SDL_RenderCopy(
                renderer,
                bg.myTexture,
                nullptr,
                &r
                );
    }
}

void bourgeoisieBackground::setBGTextures(const std::vector<SDL_Texture *> & x) {
    unsigned count{};
    for(auto tex : x){
        BGTexture temp;
        temp.myTexture = tex;
        temp.offset.x = count * screenSize.x;
        temp.offset.y = 0;
        textures.emplace_back(temp);
        ++count;
    }
}
