//
// Created by ryanseavey on 10/16/24.
//

#ifndef MORTALKOMBATR_RYSPRITE_HPP
#define MORTALKOMBATR_RYSPRITE_HPP


#include "proletariat.hpp"

class rysprite : public proletariat {
public:
    rysprite(sp<ryActor> owner,  int dO = 100);
    ~rysprite() = default;

    virtual void Draw(struct SDL_Renderer* renderer);
    virtual void SetTexture(struct SDL_Texture* texture);

    int getDrawOrder() const { return drawOrder; }

    int getWidth() const { return width; }

    int getHeight() const { return height; }

private:
    SDL_Texture* myTexture;

    int drawOrder;

    int width, height;
};


#endif //MORTALKOMBATR_RYSPRITE_HPP
