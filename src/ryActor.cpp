//
// Created by ryanseavey on 10/13/24.
//

#include <algorithm>
#include "../include/ryActor.hpp"
#include "../components/proletariat.hpp"

void ryActor::update(float dT) {
    if(myState == Dead) return;
    updateComponents(dT);
    updateActor(dT);
}

void ryActor::updateComponents(float dT) {
    for(const auto& comp : components){
        comp->update(dT);
    }

}

void ryActor::updateActor(float dT) {

}

void ryActor::addComponent(const std::shared_ptr<proletariat>& newHire) {
    auto iter = std::ranges::lower_bound(
            components, newHire,
            [](const sp<proletariat>& a, const sp<proletariat>& b) {
                return a->getUpdateOrder() < b->getUpdateOrder();
            });
    components.insert(iter, newHire);
}

void ryActor::removeComponent(const std::shared_ptr<proletariat>& youAreFired) {
    if(auto iter = std::ranges::find(components, youAreFired); iter != components.end())
        components.erase(iter);
}

void ryActor::computeWorldTransform() {
    if (not recomputeWorldTransformNeeded_) return;
    recomputeWorldTransformNeeded_ = false;
    worldTransform_ = Matrix4::CreateScale(scale);
    worldTransform_ = Matrix4::CreateRotationZ(radRotation);
    worldTransform_ = Matrix4::CreateTranslation(
            Vector3{position.x, position.y, 0.0f}
            );
}
