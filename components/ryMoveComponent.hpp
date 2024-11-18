//
// Created by ryanseavey on 11/14/24.
//

#ifndef MORTALKOMBATR_RYMOVECOMPONENT_HPP
#define MORTALKOMBATR_RYMOVECOMPONENT_HPP


#include "proletariat.hpp"

class ryMoveComponent : public proletariat {
public:
    ryMoveComponent(PRO_DEFAULT_ARGS) : proletariat(owner, uO) {}

    ~ryMoveComponent() override = default;

    void update(float dT) override;

private:
    float angularSpeed_
};


#endif //MORTALKOMBATR_RYMOVECOMPONENT_HPP
