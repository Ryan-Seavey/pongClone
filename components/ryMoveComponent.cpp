//
// Created by ryanseavey on 11/14/24.
//

#include "ryMoveComponent.hpp"
#include "../util/ryMath.hpp"
#include "../include/ryActor.hpp"

void ryMoveComponent::update(float dT) {
    if(Math::NearZero(angularSpeed_)) return;
    Quaternion & rot = Boss->getRotation();
    float angle = angularSpeed_* dT;
    Quaternion inc{Vector3::UnitZ, angle};
    rot = Quaternion::Concatenate(rot, inc);
}
