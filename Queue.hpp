#pragma once
#include "Container.hpp"

namespace containers {

template <typename T>
class Queue : public Container<T> {
private:
    void ensureNotEmpty() const {
        if (this->isEmpty()) {
            throw std::underflow_error("Queue is empty");
        }
    }

public:
    using Container<T>::Container;

    void enqueue(const T& value) { 
        this->add(value); 
    }
    
    int size() const noexcept { 
        return this->getCount(); 
    }

    T& front() {
        ensureNotEmpty();
        return this->get(0);
    }

    const T& front() const {
        ensureNotEmpty();
        return this->get(0);
    }

    T& back() {
        ensureNotEmpty();
        return this->get(size() - 1);
    }

    const T& back() const {
        ensureNotEmpty();
        return this->get(size() - 1);
    }

    T dequeue() {
        T value = front();
        this->removeAt(0);
        return value;
    }
};

} // namespace containers
