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
    Vector3 getForward() const { return Vector3::Transform(Vector3::UnitX, rotation_); }
//    ryvec2 getPos() const { return position; }
//    ryvec2& getPos() { return position; }
//    float getScale() const { return scale; }
//    void setScale(float n) { scale = n; }
    Quaternion getRotation() const { return rotation_; }
    Quaternion & getRotation() { return rotation_; }
private:
    State myState{Active};

    //float radRotation{};
    //ryvec2 position;

    Game * boss;
    std::vector<std::shared_ptr<proletariat>> components;

    bool recomputeWorldTransformNeeded_;
    Matrix4 worldTransform_;

    Vector3 position_;
    Quaternion rotation_;
    float scale_{};
    float angularSpeed_;
};


#endif //MORTALKOMBATR_RYACTOR_HPP
