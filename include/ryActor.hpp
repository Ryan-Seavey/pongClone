//
// Created by ryanseavey on 10/13/24.
//

#ifndef MORTALKOMBATR_RYACTOR_HPP
#define MORTALKOMBATR_RYACTOR_HPP
#include <memory>
#include <utility>
#include <vector>
#include "../util/ryvec2.hpp"

class ryActor : public std::enable_shared_from_this<ryActor> {
public:
    enum State{
        Active,
        Paused,
        Dead
    };

    ryActor(std::weak_ptr<class Game> chief) : boss{std::move(chief)} {} ;
    virtual ~ryActor() = default;

    void update(float dT);

    void updateComponents(float dT);

    virtual void updateActor(float dT);

    void addComponent(const std::shared_ptr<class proletariat>&);
    void removeComponent(const std::shared_ptr<proletariat>&);

    State getState() const{ return myState; }
    ryvec2 getPos() const { return position; }
    ryvec2& getPos() { return position; }
    float getScale() const { return scale; }
    float& getScale() { return scale; }
    float getRotation() const { return radRotation; }
    float getRotationDeg() const { return radRotation toDeg; }

private:
    State myState;

    ryvec2 position;
    float scale{};
    float radRotation{};

    std::weak_ptr<Game> boss;
    std::vector<std::shared_ptr<proletariat>> components;
};


#endif //MORTALKOMBATR_RYACTOR_HPP
