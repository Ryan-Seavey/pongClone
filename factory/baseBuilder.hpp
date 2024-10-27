//
// Created by ryanseavey on 10/23/24.
//

#ifndef MORTALKOMBATR_BASEBUILDER_HPP
#define MORTALKOMBATR_BASEBUILDER_HPP
#include <memory>

template <class T>
class baseBuilder{
public:
    virtual ~baseBuilder() = default;
    virtual T stack() = 0;
    virtual std::shared_ptr<T> sharedPtr() = 0;
    virtual std::unique_ptr<T> uniquePtr() = 0;
    virtual std::weak_ptr<T> weakPtr() = 0;
    virtual T * rawPtr() = 0;
};

#endif //MORTALKOMBATR_BASEBUILDER_HPP
