//
// Created by ryanseavey on 10/17/24.
//

#ifndef MORTALKOMBATR_ANIMATED_HPP
#define MORTALKOMBATR_ANIMATED_HPP


#include "rysprite.hpp"
#include <vector>
class animated : public rysprite {
public:
    animated(PRO_DEFAULT_ARGS) : rysprite(owner, uO) { };

    ~animated() override = default;

    void update(float dT) override;

    void setAnimTextures(const std::vector<up<SDL_Texture>>& txtr);
    float getFPS() const { return FPS; }
    void setFPS(float fps) { FPS = fps; }

private:
    std::vector<SDL_Texture*> animationFrames;
    float currentFrame;
    float FPS;
};


#endif //MORTALKOMBATR_ANIMATED_HPP
