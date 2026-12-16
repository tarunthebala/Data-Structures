/*
* Author: Tarun Balasubramaniam
* Assignment Title: LinkedList
* Assignment Description: Instantiating LinkedList.h
* Due Date: 9/20/2026
* Date Created: 9/17/2026
* Date Last Modified: 9/19/2026
*/
#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

template <typename T>
class LinkedList {
public:
    //description: constructs an empty list
    //return: none
    //precondition: none
    //postcondition: head and tail are nullptr, elementCount is 0
    LinkedList() : head(nullptr), tail(nullptr), elementCount(0) {}

    //description: destructs the list and frees allocated memory
    //return: none
    //precondition: none
    //postcondition: all nodes are deleted, list is empty
    ~LinkedList() {
        clear();
    }

    //description: constructs a deep copy of another list
    //return: none
    //precondition: other is a valid LinkedList instance
    //postcondition: a new list deep-copied from other is created
    LinkedList(const LinkedList& other)
        : head(nullptr), tail(nullptr), elementCount(0) {
        Node* curr = other.head;
        while (curr != nullptr) {
            pushBack(curr->value);
            curr = curr->next;
        }
    }

    //description: move constructs a list by stealing resources
    //return: none
    //precondition: other is a valid rvalue reference
    //postcondition: resources are transferred, other is left empty
    LinkedList(LinkedList&& other) noexcept
        : head(other.head), tail(other.tail),
        elementCount(other.elementCount) {
        other.head = nullptr;
        other.tail = nullptr;
        other.elementCount = 0;
    }

    //description: assigns a deep copy of another list
    //return: reference to this list
    //precondition: other is a valid LinkedList instance
    //postcondition: contents replaced with deep copy of other
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            LinkedList temp(other);
            std::swap(head, temp.head);
            std::swap(tail, temp.tail);
            std::swap(elementCount, temp.elementCount);
        }
        return *this;
    }

    //description: move assigns another list to this list
    //return: reference to this list
    //precondition: other is a valid rvalue reference
    //postcondition: resources transferred, other is left empty
    LinkedList& operator=(LinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            elementCount = other.elementCount;
            other.head = nullptr;
            other.tail = nullptr;
            other.elementCount = 0;
        }
        return *this;
    }

    //description: checks whether the list is empty
    //return: true if empty, false otherwise
    //precondition: none
    //postcondition: returns true if elementCount is 0
    bool empty() const {
        return elementCount == 0;
    }

    //description: gets the number of elements in the list
    //return: count of elements stored
    //precondition: none
    //postcondition: elementCount is returned
    std::size_t size() const {
        return elementCount;
    }

    //description: removes all elements from the list
    //return: none
    //precondition: none
    //postcondition: list is empty, head and tail are nullptr
    void clear() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        elementCount = 0;
    }

    //description: accesses the first element
    //return: reference to first element
    //precondition: list is not empty
    //postcondition: returns reference to head value
    T& front() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        return head->value;
    }

    //description: accesses the first element (const version)
    //return: const reference to first element
    //precondition: list is not empty
    //postcondition: returns const reference to head value
    const T& front() const {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        return head->value;
    }

    //description: accesses the last element
    //return: reference to last element
    //precondition: list is not empty
    //postcondition: returns reference to tail value
    T& back() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        return tail->value;
    }

    //description: accesses the last element (const version)
    //return: const reference to last element
    //precondition: list is not empty
    //postcondition: returns const reference to tail value
    const T& back() const {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        return tail->value;
    }

    //description: accesses element at given index
    //return: reference to element at index
    //precondition: index < elementCount
    //postcondition: returns reference to value at index
    T& at(std::size_t index) {
        if (index >= elementCount) {
            throw std::out_of_range("Index out of range");
        }
        return findNode(index)->value;
    }

    //description: accesses element at given index (const version)
    //return: const reference to element at index
    //precondition: index < elementCount
    //postcondition: returns const reference to value at index
    const T& at(std::size_t index) const {
        if (index >= elementCount) {
            throw std::out_of_range("Index out of range");
        }
        return findNode(index)->value;
    }

    //description: adds an element to the front (lvalue copy)
    //return: none
    //precondition: val is valid
    //postcondition: val inserted at front, elementCount increased
    void pushFront(const T& val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        if (empty()) {
            head = tail = newNode;
        }
        else {
            head->previous = newNode;
            head = newNode;
        }
        ++elementCount;
    }

    //description: adds an element to the front (rvalue move)
    //return: none
    //precondition: val is movable
    //postcondition: val moved to front, elementCount increased
    void pushFront(T&& val) {
        Node* newNode = new Node(std::move(val));
        newNode->next = head;
        if (empty()) {
            head = tail = newNode;
        }
        else {
            head->previous = newNode;
            head = newNode;
        }
        ++elementCount;
    }

    //description: adds an element to the back (lvalue copy)
    //return: none
    //precondition: val is valid
    //postcondition: val inserted at back, elementCount increased
    void pushBack(const T& val) {
        Node* newNode = new Node(val);
        newNode->previous = tail;
        if (empty()) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        ++elementCount;
    }

    //description: adds an element to the back (rvalue move)
    //return: none
    //precondition: val is movable
    //postcondition: val moved to back, elementCount increased
    void pushBack(T&& val) {
        Node* newNode = new Node(std::move(val));
        newNode->previous = tail;
        if (empty()) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        ++elementCount;
    }

    //description: inserts an element at specified index (lvalue)
    //return: none
    //precondition: index <= elementCount
    //postcondition: val inserted at index, elementCount increased
    void insert(std::size_t index, const T& val) {
        if (index > elementCount) {
            throw std::out_of_range("Index out of range");
        }
        if (index == 0) {
            pushFront(val);
        }
        else if (index == elementCount) {
            pushBack(val);
        }
        else {
            Node* target = findNode(index);
            Node* newNode = new Node(val);
            newNode->previous = target->previous;
            newNode->next = target;
            target->previous->next = newNode;
            target->previous = newNode;
            ++elementCount;
        }
    }

    //description: inserts an element at specified index (rvalue)
    //return: none
    //precondition: index <= elementCount
    //postcondition: val moved to index, elementCount increased
    void insert(std::size_t index, T&& val) {
        if (index > elementCount) {
            throw std::out_of_range("Index out of range");
        }
        if (index == 0) {
            pushFront(std::move(val));
        }
        else if (index == elementCount) {
            pushBack(std::move(val));
        }
        else {
            Node* target = findNode(index);
            Node* newNode = new Node(std::move(val));
            newNode->previous = target->previous;
            newNode->next = target;
            target->previous->next = newNode;
            target->previous = newNode;
            ++elementCount;
        }
    }

    //description: removes the first element
    //return: none
    //precondition: list is not empty
    //postcondition: head node removed, elementCount decreased
    void popFront() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        Node* temp = head;
        if (elementCount == 1) {
            head = tail = nullptr;
        }
        else {
            head = head->next;
            head->previous = nullptr;
        }
        delete temp;
        --elementCount;
    }

    //description: removes the last element
    //return: none
    //precondition: list is not empty
    //postcondition: tail node removed, elementCount decreased
    void popBack() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        Node* temp = tail;
        if (elementCount == 1) {
            head = tail = nullptr;
        }
        else {
            tail = tail->previous;
            tail->next = nullptr;
        }
        delete temp;
        --elementCount;
    }

    //description: removes element at specified index
    //return: none
    //precondition: index < elementCount
    //postcondition: node at index removed, elementCount decreased
    void erase(std::size_t index) {
        if (index >= elementCount) {
            throw std::out_of_range("Index out of range");
        }
        if (index == 0) {
            popFront();
        }
        else if (index == elementCount - 1) {
            popBack();
        }
        else {
            Node* target = findNode(index);
            target->previous->next = target->next;
            target->next->previous = target->previous;
            delete target;
            --elementCount;
        }
    }

    //description: outputs formatted elements to stream
    //return: none
    //precondition: os stream is valid
    //postcondition: list formatted as [val1, val2] printed to os
    void print(std::ostream& os) const {
        os << "[";
        Node* curr = head;
        while (curr != nullptr) {
            os << curr->value;
            if (curr->next != nullptr) {
                os << ", ";
            }
            curr = curr->next;
        }
        os << "]";
    }

private:
    struct Node {
        T value;
        Node* previous;
        Node* next;

        //description: constructs a node with given value
        //return: none
        //precondition: none
        //postcondition: node is initialized with value and nullptr pointers
        explicit Node(const T& value)
            : value(value), previous(nullptr), next(nullptr) {
        }

        //description: constructs a node moving given value
        //return: none
        //precondition: value is movable
        //postcondition: node is initialized with moved value and 
        //nullptr pointers
        explicit Node(T&& value)
            : value(std::move(value)), previous(nullptr), next(nullptr) {
        }
    };

    Node* head;
    Node* tail;
    std::size_t elementCount;

    //description: finds and returns a pointer to node at index
    //return: pointer to node at given index
    //precondition: index is valid (0 <= index < elementCount)
    //postcondition: node pointer at specified index is returned
    Node* findNode(std::size_t index) const {
        Node* current = nullptr;
        if (index < elementCount / 2) {
            current = head;
            for (std::size_t i = 0; i < index; ++i) {
                current = current->next;
            }
        }
        else {
            current = tail;
            for (std::size_t i = elementCount - 1; i > index; --i) {
                current = current->previous;
            }
        }
        return current;
    }
};

#endif