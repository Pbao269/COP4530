#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <cstddef>
#include <functional>

/*
 * SinglyLinkedList<T> - Template singly-linked list.
 * API: pushBack, printAll, size, isEmpty.
 */

template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n) : data(d), next(n) {}
    };

    Node* head_;
    Node* tail_;
    size_t count_;

public:
    // Constructs an empty list.
    SinglyLinkedList() : head_(nullptr), tail_(nullptr), count_(0) {}

    // Frees all nodes.
    ~SinglyLinkedList() {
        Node* curr = head_;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    // Appends element to the back.
    void pushBack(const T& value) {
        Node* node = new Node(value, nullptr);
        if (tail_) {
            tail_->next = node;
        } else {
            head_ = node;
        }
        tail_ = node;
        ++count_;
    }

    // Traverses list and calls printer on each element.
    void printAll(std::function<void(const T&)> printer) const {
        Node* curr = head_;
        while (curr) {
            printer(curr->data);
            curr = curr->next;
        }
    }

    // Returns element count.
    size_t size() const { return count_; }

    // Returns true if list is empty.
    bool isEmpty() const { return count_ == 0; }
};

#endif
