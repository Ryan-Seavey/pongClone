//
// Created by ryanseavey on 10/17/24.
//

#include "../include/bourgeoisieBackground.hpp"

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
    rysprite::Draw(renderer);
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
