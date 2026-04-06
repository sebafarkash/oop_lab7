#include <iostream>
#include <string>
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"

int main() {
    std::cout << "===== LAB 7: Linked Lists =====\n\n";

    // ── Однозв'язний список (int) ──
    std::cout << "--- SinglyLinkedList<int> ---\n";
    SinglyLinkedList<int> slist;

    slist.pushBack(10);
    slist.pushBack(20);
    slist.pushBack(30);
    slist.pushFront(5);
    std::cout << "After pushBack(10,20,30) pushFront(5): " << slist << "\n";

    slist.insertAt(2, 15);
    std::cout << "After insertAt(2, 15):  " << slist << "\n";

    slist.popFront();
    std::cout << "After popFront():        " << slist << "\n";

    slist.popBack();
    std::cout << "After popBack():         " << slist << "\n";

    slist.removeAt(1);
    std::cout << "After removeAt(1):       " << slist << "\n";

    std::cout << "getAt(0): " << slist.getAt(0) << "\n";
    std::cout << "find(20): index = " << slist.find(20) << "\n";
    std::cout << "find(99): index = " << slist.find(99) << "\n";
    std::cout << "size: " << slist.getSize() << "\n";
    std::cout << "isEmpty: " << (slist.isEmpty() ? "Yes" : "No") << "\n";

    // ── Однозв'язний список (string) ──
    std::cout << "\n--- SinglyLinkedList<string> ---\n";
    SinglyLinkedList<std::string> strList;
    strList.pushBack("Laptop");
    strList.pushBack("Mouse");
    strList.pushBack("Keyboard");
    std::cout << strList << "\n";
    std::cout << "find(Mouse): index = " << strList.find("Mouse") << "\n";

    // ── Exception handling ──
    std::cout << "\n--- Exceptions ---\n";
    try {
        slist.getAt(100);
    } catch (const std::out_of_range& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }
    try {
        SinglyLinkedList<int> emptyList;
        emptyList.popFront();
    } catch (const std::underflow_error& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    // ── Двозв'язний список (int) ──
    std::cout << "\n--- DoublyLinkedList<int> ---\n";
    DoublyLinkedList<int> dlist;

    dlist.pushBack(10);
    dlist.pushBack(20);
    dlist.pushBack(30);
    dlist.pushFront(5);
    std::cout << "After pushBack(10,20,30) pushFront(5): " << dlist << "\n";

    dlist.insertAt(2, 15);
    std::cout << "After insertAt(2, 15):  " << dlist << "\n";

    dlist.popFront();
    std::cout << "After popFront():        " << dlist << "\n";

    dlist.popBack();
    std::cout << "After popBack():         " << dlist << "\n";

    dlist.removeAt(1);
    std::cout << "After removeAt(1):       " << dlist << "\n";

    std::cout << "getAt(0): " << dlist.getAt(0) << "\n";
    std::cout << "find(20): index = " << dlist.find(20) << "\n";
    std::cout << "size: " << dlist.getSize() << "\n";
    std::cout << "isEmpty: " << (dlist.isEmpty() ? "Yes" : "No") << "\n";

    // ── Двозв'язний список (double) ──
    std::cout << "\n--- DoublyLinkedList<double> ---\n";
    DoublyLinkedList<double> dblList;
    dblList.pushBack(1.1);
    dblList.pushBack(2.2);
    dblList.pushBack(3.3);
    std::cout << dblList << "\n";

    // ── Exception handling ──
    std::cout << "\n--- Exceptions DoublyLinkedList ---\n";
    try {
        dlist.insertAt(100, 999);
    } catch (const std::out_of_range& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }
    try {
        DoublyLinkedList<int> emptyList;
        emptyList.popBack();
    } catch (const std::underflow_error& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    std::cout << "\n===== END =====\n";
    return 0;
}
