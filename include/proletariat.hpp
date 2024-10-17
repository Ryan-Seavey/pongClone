//
// Created by ryanseavey on 10/15/24.
//

#ifndef MORTALKOMBATR_PROLETARIAT_HPP
#define MORTALKOMBATR_PROLETARIAT_HPP
#include <memory>
template <class T> using sp = std::shared_ptr<T>;
template <class T> using wp = std::weak_ptr<T>;
template <class T> using up = std::unique_ptr<T>;

class proletariat {
public:
    proletariat(class std::weak_ptr<class ryActor> owner, int uO = 100);

    virtual ~proletariat() = default;

    virtual void update(float dT);
    int getUpdateOrder() const { return updateOrder; }

protected:
    std::weak_ptr<ryActor> Boss;

    int updateOrder;
};


#endif //MORTALKOMBATR_PROLETARIAT_HPP
