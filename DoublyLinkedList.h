#pragma once
#include "Node.h"
#include <iostream>
#include <stdexcept>

template<typename T>
class DoublyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    std::shared_ptr<Node<T>> tail;
    int size;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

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
    friend std::ostream& operator<<(std::ostream& os, const DoublyLinkedList<U>& list);

private:
    std::shared_ptr<Node<T>> getNode(int index) const;
};

// ── Реалізація ──

template<typename T>
void DoublyLinkedList<T>::pushFront(const T& data) {
    auto newNode = std::make_shared<Node<T>>(data);
    if (!head) { head = tail = newNode; ++size; return; }
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
    ++size;
}

template<typename T>
void DoublyLinkedList<T>::pushBack(const T& data) {
    auto newNode = std::make_shared<Node<T>>(data);
    if (!tail) { head = tail = newNode; ++size; return; }
    newNode->prev = tail;
    tail->next = newNode;
    tail = newNode;
    ++size;
}

template<typename T>
void DoublyLinkedList<T>::insertAt(int index, const T& data) {
    if (index < 0 || index > size)
        throw std::out_of_range("Index out of range: " + std::to_string(index));
    if (index == 0)    { pushFront(data); return; }
    if (index == size) { pushBack(data);  return; }
    auto curr = getNode(index);
    auto newNode = std::make_shared<Node<T>>(data);
    auto prevNode = curr->prev.lock();
    newNode->next = curr;
    newNode->prev = prevNode;
    if (prevNode) prevNode->next = newNode;
    curr->prev = newNode;
    ++size;
}

template<typename T>
void DoublyLinkedList<T>::popFront() {
    if (isEmpty()) throw std::underflow_error("List is empty");
    if (size == 1) { head = tail = nullptr; --size; return; }
    head = head->next;
    head->prev.reset();
    --size;
}

template<typename T>
void DoublyLinkedList<T>::popBack() {
    if (isEmpty()) throw std::underflow_error("List is empty");
    if (size == 1) { head = tail = nullptr; --size; return; }
    tail = tail->prev.lock();
    tail->next = nullptr;
    --size;
}

template<typename T>
void DoublyLinkedList<T>::removeAt(int index) {
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range: " + std::to_string(index));
    if (index == 0)        { popFront(); return; }
    if (index == size - 1) { popBack();  return; }
    auto curr = getNode(index);
    auto prevNode = curr->prev.lock();
    if (prevNode) prevNode->next = curr->next;
    if (curr->next) curr->next->prev = prevNode;
    --size;
}

template<typename T>
T& DoublyLinkedList<T>::getAt(int index) {
    return getNode(index)->data;
}

template<typename T>
const T& DoublyLinkedList<T>::getAt(int index) const {
    return getNode(index)->data;
}

template<typename T>
int DoublyLinkedList<T>::find(const T& data) const {
    auto curr = head;
    int index = 0;
    while (curr) {
        if (curr->data == data) return index;
        curr = curr->next;
        ++index;
    }
    return -1;
}

template<typename T>
std::shared_ptr<Node<T>> DoublyLinkedList<T>::getNode(int index) const {
    if (index < 0 || index >= size)
        throw std::out_of_range("Index out of range: " + std::to_string(index));
    // Оптимізація — йти з хвоста якщо index ближче до кінця
    if (index < size / 2) {
        auto curr = head;
        for (int i = 0; i < index; ++i) curr = curr->next;
        return curr;
    } else {
        auto curr = tail;
        for (int i = size - 1; i > index; --i) curr = curr->prev.lock();
        return curr;
    }
}

template<typename U>
std::ostream& operator<<(std::ostream& os, const DoublyLinkedList<U>& list) {
    auto curr = list.head;
    os << "[";
    while (curr) {
        os << curr->data;
        if (curr->next) os << " <-> ";
        curr = curr->next;
    }
    os << "] (size: " << list.size << ")";
    return os;
}
