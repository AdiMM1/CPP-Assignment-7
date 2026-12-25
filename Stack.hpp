#pragma once
#include "Container.hpp"

namespace containers {

template <typename T>
class Stack : public Container<T> {
private:
    void ensureNotEmpty() const {
        if (this->isEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
    }

public:
    using Container<T>::Container;

    void push(const T& value) { 
        this->add(value); 
    }
    
    int size() const noexcept { 
        return this->getCount(); 
    }

    T& top() {
        ensureNotEmpty();
        return this->get(size() - 1);
    }

    const T& top() const {
        ensureNotEmpty();
        return this->get(size() - 1);
    }

    T pop() {
        T value = top();
        this->removeAt(size() - 1);
        return value;
    }
};

} // namespace containers
