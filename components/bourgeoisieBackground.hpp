//
// Created by ryanseavey on 10/17/24.
//

#ifndef MORTALKOMBATR_BOURGEOISIEBACKGROUND_HPP
#define MORTALKOMBATR_BOURGEOISIEBACKGROUND_HPP


#include <vector>
#include "rysprite.hpp"
#include "../util/ryvec2.hpp"

class bourgeoisieBackground : public rysprite {
    struct BGTexture{
        SDL_Texture * myTexture;
        ryvec2 offset;
    };
public:

    bourgeoisieBackground(PRO_DEFAULT_ARGS) : rysprite(std::move(owner), uO) {};

    void update(float dT) override;

    void Draw(struct SDL_Renderer *renderer) override;

    void setBGTextures(const std::vector<SDL_Texture *>&);

    void setScreenSize(const ryvec2 &screenSize) {
        bourgeoisieBackground::screenSize = screenSize;
    }

    float getScrollSpeed() const {
        return scrollSpeed;
    }

    void setScrollSpeed(float scrollSpeed) {
        bourgeoisieBackground::scrollSpeed = scrollSpeed;
    }
private:
    std::vector<BGTexture> textures;
    ryvec2 screenSize;
    float scrollSpeed;
};


#endif //MORTALKOMBATR_BOURGEOISIEBACKGROUND_HPP
