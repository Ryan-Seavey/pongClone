//
// Created by ryanseavey on 10/13/24.
//

#ifndef MORTALKOMBATR_RYACTOR_HPP
#define MORTALKOMBATR_RYACTOR_HPP
#include <memory>
#include <utility>
#include <vector>
#include "../util/ryvec2.hpp"
#include "../util/ryMath.hpp"

class ryActor : public std::enable_shared_from_this<ryActor> {
public:
    enum State{
        Active,
        Paused,
        Dead
    };

    ryActor(class Game * chief) : boss{chief}, recomputeWorldTransformNeeded_{true} {} ;
    virtual ~ryActor() = default;

    void update(float dT);

    void updateComponents(float dT);

    virtual void updateActor(float dT);

    void addComponent(const std::shared_ptr<class proletariat>&);
    void removeComponent(const std::shared_ptr<proletariat>&);

    void computeWorldTransform();

    State getState() const{ return myState; }
    ryvec2 getPos() const { return position; }
    ryvec2& getPos() { return position; }
    float getScale() const { return scale; }
    void setScale(float n) { scale = n; }
    float getRotation() const { return radRotation; }
    float getRotationDeg() const { return radRotation toDeg; }

private:
    State myState{Active};

    ryvec2 position;
    float scale{};
    float radRotation{};

    Game * boss;
    std::vector<std::shared_ptr<proletariat>> components;

    bool recomputeWorldTransformNeeded_;
    Matrix4 worldTransform_;
};


#endif //MORTALKOMBATR_RYACTOR_HPP
