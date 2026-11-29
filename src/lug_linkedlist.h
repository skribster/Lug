#pragma once

#include <type_traits>

namespace Lug {

struct LinkedNode {
    LinkedNode* previousNode;
    LinkedNode* nextNode;

    void Unlink() {
        if (previousNode) previousNode->nextNode = nextNode;
        if (nextNode) nextNode->previousNode = previousNode;
        previousNode = nullptr;
        nextNode = nullptr;
    }
};


/**
 * Basic implementation of an intrusive doubly linked list. :-)
 */
template<typename T>
class LinkedList {
private:
    static_assert(std::is_base_of_v<LinkedNode, T>, "T must inherit from Node");
    LinkedNode* head = nullptr;

public:
    class Iterator {
    private:
        LinkedNode* node;
    public:
        Iterator(LinkedNode* node = nullptr) : node(node) {}

        T& operator*() const { return *static_cast<T*>(node); }

        Iterator& operator++() {
            node = node->nextNode;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return node != other.node;
        }
    };

    void PushFront(T& item) {
        LinkedNode* node = static_cast<LinkedNode*>(&item);

        /*
            Let's attach a new item to the list.
                 [ newItem ] -> [ oldHead ][ 1 ][ 2 ]...
            newItem.next = oldHead

            ? <- [ newItem ][ oldHead ][ 1 ][ 2 ]...
            newItem.previous = nullptr;
        */

        node->nextNode = head;
        node->previousNode = nullptr;

        //      [ newItem ] <- [ oldHead ][ 1 ][ 2 ]...
        if (head != nullptr) head->previousNode = node;

        //      [ newHead ][ oldHead ][ 1 ][ 2 ]
        head = node;
    }

    void InsertAfter(T& position, T& item) {
        LinkedNode* positionNode = static_cast<LinkedNode*>(&position);
        LinkedNode* node = static_cast<LinkedNode*>(&item);

        node->previousNode = positionNode;
        node->nextNode = positionNode->nextNode;

        if (positionNode->nextNode) positionNode->nextNode->previousNode = node;

        positionNode->nextNode = node;
    }

    void Remove(T& item) {
        LinkedNode* node = static_cast<LinkedNode*>(&item);
        if (node == head) head = node->nextNode;
        node->Unlink();
    }

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(); }

    T* Head() { return static_cast<T*>(head); }
};

}