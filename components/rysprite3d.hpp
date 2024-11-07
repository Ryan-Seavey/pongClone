//
// Created by ryanseavey on 11/7/24.
//

#ifndef MORTALKOMBATR_RYSPRITE3D_HPP
#define MORTALKOMBATR_RYSPRITE3D_HPP

#include "proletariat.hpp"

class rysprite3d  : public proletariat {
public:
    rysprite3d(PRO_DEFAULT_ARGS) : proletariat(owner, uO) {};
    ~rysprite3d() override = default;

    virtual void Draw(struct Shader * renderer);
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


#endif //MORTALKOMBATR_RYSPRITE3D_HPP
