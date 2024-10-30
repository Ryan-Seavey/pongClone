//
// Created by ryanseavey on 10/16/24.
//

#ifndef MORTALKOMBATR_RYSPRITE_HPP
#define MORTALKOMBATR_RYSPRITE_HPP


#include "proletariat.hpp"

class rysprite : public proletariat {
public:
    rysprite(PRO_DEFAULT_ARGS) : proletariat(owner, uO) {};
    ~rysprite() override = default;

    virtual void Draw(struct SDL_Renderer* renderer);
    virtual void SetTexture(struct SDL_Texture* texture);

    int getDrawOrder() const { return drawOrder; }

    int getWidth() const { return width; }

    int getHeight() const { return height; }

    virtual void update(float dT) override;

private:
    SDL_Texture* myTexture{};

    int drawOrder{100};

    int width{256}, height{256};
};


#endif //MORTALKOMBATR_RYSPRITE_HPP
