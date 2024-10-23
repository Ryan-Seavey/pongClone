//
// Created by ryanseavey on 10/13/24.
//

#include <algorithm>
#include "../include/ryActor.hpp"
#include "../components/proletariat.hpp"

void ryActor::update(float dT) {
    if(myState not_eq Active) return;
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
    auto iter = std::ranges::upper_bound(
            components, newHire->getUpdateOrder(), {},
            [](const sp<proletariat>& hire){
                    return hire->getUpdateOrder();
                }
            );
    components.insert(iter, newHire);
}

void ryActor::removeComponent(const std::shared_ptr<proletariat>& youAreFired) {
    if(auto iter = std::ranges::find(components, youAreFired); iter != components.end())
        components.erase(iter);
}
