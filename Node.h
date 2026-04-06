#pragma once
#include <memory>

template<typename T>
struct Node {
    T data;
    std::shared_ptr<Node<T>> next;  // для однозв'язного
    std::weak_ptr<Node<T>>   prev;  // для двозв'язного

    explicit Node(const T& data) : data(data), next(nullptr) {}
};
