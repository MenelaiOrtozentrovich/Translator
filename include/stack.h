#pragma once
#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename T>
class Stack {
    int top;
    std::vector<T> data;

public:
    Stack() : top(-1) {}

    size_t Size() const noexcept { return static_cast<size_t>(top + 1); }
    bool IsEmpty() const noexcept { return top == -1; }

    void Pop() {
        if (top == -1)
            throw std::out_of_range("Stack::Pop(): empty stack");
        data.pop_back();
        --top;
    }

    void Push(const T& item) {
        data.push_back(item);
        ++top;
    }

    const T& Top() const {
        if (top == -1)
            throw std::out_of_range("Stack::Top(): empty stack");
        return data.back();
    }

    T& Top() {
        if (top == -1)
            throw std::out_of_range("Stack::Top(): empty stack");
        return data.back();
    }
};
