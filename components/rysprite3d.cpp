//
// Created by ryanseavey on 11/7/24.
//

#include <SDL2/SDL.h>
#include "rysprite3d.hpp"
#include "../include/Shader.hpp"

void rysprite3d::SetTexture(SDL_Texture *texture) {
    myTexture = texture;
    SDL_QueryTexture(texture, nullptr, nullptr, &width, &height);
}

void rysprite3d::Draw(Shader  *renderer) {
    glDrawElements(
            GL_TRIANGLES, //type of polygon to draw
            6,                         //number o' indices in the index buffer
            GL_UNSIGNED_INT, //type of each index.
            nullptr
            );
}

void rysprite3d::update(float dT) {
    proletariat::update(dT);
}