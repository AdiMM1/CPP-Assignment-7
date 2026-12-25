#pragma once
#include "Container.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace containers {

template <typename T>
void print(const Container<T>& container, std::ostream& out = std::cout) {
    out << '[';
    bool first = true;
    for (const T& value : container) {
        if (!first) {
            out << ", ";
        }
        out << value;
        first = false;
    }
    out << ']';
}

template <typename T>
void print(const Stack<T>& stack, std::ostream& out = std::cout) {
    out << "Stack(bottom -> top): ";
    print(static_cast<const Container<T>&>(stack), out);
}

template <typename T>
void print(const Queue<T>& queue, std::ostream& out = std::cout) {
    out << "Queue(front -> back): ";
    print(static_cast<const Container<T>&>(queue), out);
}

template <typename T>
int find(const Container<T>& container, const T& target) {
    for (int i = 0; i < container.getCount(); ++i) {
        if (container.get(i) == target) {
            return i;
        }
    }
    return -1;
}

template <typename T>
int count(const Container<T>& container, const T& target) {
    int matches = 0;
    for (const T& value : container) {
        if (value == target) {
            ++matches;
        }
    }
    return matches;
}

template <typename T>
bool contains(const Container<T>& container, const T& target) {
    return find(container, target) != -1;
}

template <typename T>
T sum(const Container<T>& container) {
    T result{};
    for (const T& value : container) {
        result = result + value;
    }
    return result;
}

template <typename T>
T min(const Container<T>& container) {
    if (container.isEmpty()) {
        throw std::underflow_error("Container is empty");
    }
    T result = container.get(0);
    for (const T& value : container) {
        if (value < result) {
            result = value;
        }
    }
    return result;
}

template <typename T>
T max(const Container<T>& container) {
    if (container.isEmpty()) {
        throw std::underflow_error("Container is empty");
    }
    T result = container.get(0);
    for (const T& value : container) {
        if (result < value) {
            result = value;
        }
    }
    return result;
}

template <typename T, typename Function>
void transform(Container<T>& container, Function function) {
    for (T& value : container) {
        function(value);
    }
}

template <typename T, typename Predicate>
Container<T> filter(const Container<T>& container, Predicate predicate) {
    Container<T> result;
    for (const T& value : container) {
        if (predicate(value)) {
            result.add(value);
        }
    }
    return result;
}

template <typename T>
void reverse(Container<T>& container) {
    for (int i = 0; i < container.getCount() / 2; ++i) {
        std::swap(container.get(i), container.get(container.getCount() - 1 - i));
    }
}

template <typename T>
std::string toString(const Container<T>& container) {
    std::ostringstream out;
    print(container, out);
    return out.str();
}

} // namespace containers
