#pragma once

#include <cstddef>
#include <limits>
#include <vector>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace containers {

template <typename T>
class Container {
private:
    static constexpr int defaultCapacity = 4;
    int capacity_;
    int count_ = 0;
    std::vector<T> data_;

    static std::vector<T> allocate(int capacity) {
        if (capacity <= 0) {
            throw std::invalid_argument("Capacity must be positive");
        }
        return std::vector<T>(static_cast<std::size_t>(capacity));
    }

    T& element(int index) {
        return data_.at(static_cast<std::size_t>(index));
    }

    const T& element(int index) const {
        return data_.at(static_cast<std::size_t>(index));
    }

    void checkIndex(int index) const {
        if (index < 0 || index >= count_) {
            throw std::out_of_range("Index out of range");
        }
    }

    void swap(Container& other) noexcept {
        std::swap(capacity_, other.capacity_);
        std::swap(count_, other.count_);
        data_.swap(other.data_);
    }

public:
    explicit Container(int capacity = defaultCapacity)
        : capacity_(capacity), data_(allocate(capacity)) {}

    Container(const Container& other) : Container(other.capacity_) {
        for (int i = 0; i < other.count_; ++i) {
            element(i) = other.element(i);
        }
        count_ = other.count_;
    }

    Container& operator=(const Container& other) {
        if (this != &other) {
            Container copy(other);
            swap(copy);
        }
        return *this;
    }

    virtual ~Container() = default;

    int getCount() const noexcept { return count_; }
    int getCapacity() const noexcept { return capacity_; }
    bool isEmpty() const noexcept { return count_ == 0; }

    T& get(int index) {
        checkIndex(index);
        return element(index);
    }

    const T& get(int index) const {
        checkIndex(index);
        return element(index);
    }

    void add(const T& value) {
        if (count_ == capacity_) {
            if (capacity_ > std::numeric_limits<int>::max() / 2) {
                throw std::length_error("Capacity overflow");
            }
            // Copy into a temporary first, including value (which can alias data_).
            Container expanded(capacity_ * 2);
            for (int i = 0; i < count_; ++i) {
                expanded.element(i) = element(i);
            }
            expanded.element(count_) = value;
            expanded.count_ = count_ + 1;
            swap(expanded);
        } else {
            element(count_) = value;
            ++count_;
        }
    }

    void removeAt(int index) {
        checkIndex(index);
        for (int i = index; i < count_ - 1; ++i) {
            element(i) = std::move(element(i + 1));
        }
        element(count_ - 1) = T{};
        --count_;
    }

    void clear() {
        while (!isEmpty()) {
            removeAt(count_ - 1);
        }
    }

    template <bool IsConst>
    class BasicIterator {
    private:
        using Owner = std::conditional_t<IsConst, const Container, Container>;
        Owner* owner_;
        int index_;

    public:
        using Reference = std::conditional_t<IsConst, const T&, T&>;

        BasicIterator(Owner& owner, int index) noexcept
            : owner_(&owner), index_(index) {}

        Reference operator*() const { return owner_->get(index_); }

        BasicIterator& operator++() noexcept {
            ++index_;
            return *this;
        }

        bool operator==(const BasicIterator& other) const noexcept {
            return owner_ == other.owner_ && index_ == other.index_;
        }

        bool operator!=(const BasicIterator& other) const noexcept {
            return !(*this == other);
        }
    };

    using Iterator = BasicIterator<false>;
    using ConstIterator = BasicIterator<true>;

    Iterator begin() noexcept { return Iterator(*this, 0); }
    Iterator end() noexcept { return Iterator(*this, count_); }
    ConstIterator begin() const noexcept { return ConstIterator(*this, 0); }
    ConstIterator end() const noexcept { return ConstIterator(*this, count_); }
};

} // namespace containers
