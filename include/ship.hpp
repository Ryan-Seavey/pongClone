//
// Created by ryanseavey on 10/18/24.
//

#ifndef MORTALKOMBATR_SHIP_HPP
#define MORTALKOMBATR_SHIP_HPP


#include "ryActor.hpp"

class ship : public ryActor {
public:
    ship(const std::weak_ptr<Game>& boss);
    ~ship() override = default;

    void updateActor(float dT) override;

private:
    float rightSpeed;
    float downSpeed;
};


#endif //MORTALKOMBATR_SHIP_HPP
