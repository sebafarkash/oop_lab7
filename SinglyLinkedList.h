#pragma once
#include "Node.h"
#include <iostream>
#include <stdexcept>

template<typename T>
class SinglyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    int size;

public:
    SinglyLinkedList() : head(nullptr), size(0) {}

    // Додавання
    void pushFront(const T& data);
    void pushBack(const T& data);
    void insertAt(int index, const T& data);

    // Видалення
    void popFront();
    void popBack();
    void removeAt(int index);

    // Доступ
    T& getAt(int index);
    const T& getAt(int index) const;

    // Пошук
    int find(const T& data) const;

    // Інфо
    int  getSize()  const { return size; }
    bool isEmpty()  const { return size == 0; }

    // Вивід
    template<typename U>
    friend std::ostream& operator<<(std::ostream& os, const SinglyLinkedList<U>& list);

private:
    std::shared_ptr<Node<T>> getNode(int index) const;
};

// ── Реалізація ──

template<typename T>
void SinglyLinkedList<T>::pushFront(const T& data) {
    auto newNode = std::make_shared<Node<T>>(data);
    newNode->next = head;
    head = newNode;
    ++size;
}

template<typename T>
void SinglyLinkedList<T>::pushBack(const T& data) {
    auto newNode = std::make_shared<Node<T>>(data);
    if (!head) { head = newNode; ++size; return; }
    auto curr = head;
    while (curr->next) curr = curr->next;
    curr->next = newNode;
    ++size;
}

template<typename T>
void SinglyLinkedList<T>::insertAt(int index, const T& data) {
    if (index < 0 || index > size)
        throw std::out_of_range("Index out of range: " + std::to_string(index));
    if (index == 0) { pushFront(data); return; }
    auto prev = getNode(index - 1);
    auto newNode = std::make_shared<Node<T>>(data);
    newNode->next = prev->next;
    prev->next = newNode;
    ++size;
}

template<typename T>
void SinglyLinkedList<T>::popFront() {
    if (isEmpty()) throw std::underflow_error("List is empty");
    head = head->next;
    --size;
}

template<typename T>
void SinglyLinkedList<T>::popBack() {
    if (isEmpty()) throw std::underflow_error("List is empty");
    if (size == 1) { head = nullptr; --size; return; }
    auto curr = head;
    while (curr->next->next) curr = curr->next;
    curr->next = nullptr;
    --size;
}

template<typename T>
void SinglyLinkedList<T>::removeAt(int index) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range: " + std::to_string(index));
    if (index == 0) { popFront(); return; }
    auto prev = getNode(index - 1);
    prev->next = prev->next->next;
    --size;
}

template<typename T>
T& SinglyLinkedList<T>::getAt(int index) {
    return getNode(index)->data;
}

template<typename T>
const T& SinglyLinkedList<T>::getAt(int index) const {
    return getNode(index)->data;
}

template<typename T>
int SinglyLinkedList<T>::find(const T& data) const {
    auto curr = head;
    int index = 0;
    while (curr) {
        if (curr->data == data) return index;
        curr = curr->next;
        ++index;
    }
    return -1; // не знайдено
}

template<typename T>
std::shared_ptr<Node<T>> SinglyLinkedList<T>::getNode(int index) const {
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range: " + std::to_string(index));
    auto curr = head;
    for (int i = 0; i < index; ++i) curr = curr->next;
    return curr;
}

template<typename U>
std::ostream& operator<<(std::ostream& os, const SinglyLinkedList<U>& list) {
    auto curr = list.head;
    os << "[";
    while (curr) {
        os << curr->data;
        if (curr->next) os << " -> ";
        curr = curr->next;
    }
    os << "] (size: " << list.size << ")";
    return os;
}
