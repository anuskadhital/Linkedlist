#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>

template <typename T>
class LinkedList {
private:
    // Node structure
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;  // pointer to the first node
    Node* tail;  // pointer to the last node
    size_t count; // number of elements (for O(1) length)

public:
    // Constructor: create an empty list
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    // Destructor: delete all nodes
    ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    // Insert value into the list in sorted order
    void insert(const T value) {
        Node* newNode = new Node(value);
        count++;

        if (!head) { // empty list
            head = tail = newNode;
            return;
        }

        Node* current = head;
        while (current && current->data < value) {
            current = current->next;
        }

        if (!current) { // insert at end
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        } else if (current == head) { // insert at beginning
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        } else { // insert in middle
            newNode->next = current;
            newNode->prev = current->prev;
            current->prev->next = newNode;
            current->prev = newNode;
        }
    }

    // Remove one occurrence of value
    bool remove(const T value) {
        Node* current = head;
        while (current && current->data != value) {
            current = current->next;
        }

        if (!current) return false; // value not found

        count--;

        if (current == head && current == tail) { // only one node
            head = tail = nullptr;
        } else if (current == head) { // remove first node
            head = head->next;
            head->prev = nullptr;
        } else if (current == tail) { // remove last node
            tail = tail->prev;
            tail->next = nullptr;
        } else { // remove middle node
            current->prev->next = current->next;
            current->next->prev = current->prev;
        }

        delete current;
        return true;
    }

    // Check if value is in the list
    bool contains(const T value) const {
        Node* current = head;
        while (current) {
            if (current->data == value) return true;
            current = current->next;
        }
        return false;
    }

    // Return number of elements
    size_t length() const {
        return count;
    }

    // Print list forwards
    void print_forwards() const {
        Node* current = head;
        while (current) {
            std::cout << " " << current->data;
            current = current->next;
        }
        std::cout << std::endl;
    }

    // Print list backwards
    void print_backwards() const {
        Node* current = tail;
        while (current) {
            std::cout << " " << current->data;
            current = current->prev;
        }
        std::cout << std::endl;
    }
};

#endif // LINKEDLIST_H