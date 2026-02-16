#ifndef CIRCULAR_LINKED_LIST_H
#define CIRCULAR_LINKED_LIST_H

#include <cstddef>
#include <stdexcept>

/*
 * CircularLinkedList<T> - Template circular linked list for rotation.
 * API: pushBack, current, rotateNext, isEmpty, size.
 */

template <typename T>
class CircularLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n) : data(d), next(n) {}
    };

    Node* head_;
    Node* tail_;
    Node* current_;
    size_t count_;

public:
    // Constructs an empty circular list.
    CircularLinkedList()
        : head_(nullptr), tail_(nullptr), current_(nullptr), count_(0) {}

    // Frees all nodes.
    ~CircularLinkedList() {
        if (!head_) return;
        Node* curr = head_;
        do {
            Node* next = curr->next;
            delete curr;
            curr = next;
        } while (curr != head_);
    }

    CircularLinkedList(const CircularLinkedList&) = delete;
    CircularLinkedList& operator=(const CircularLinkedList&) = delete;

    // Appends element to the back; first node becomes current.
    void pushBack(const T& value) {
        Node* node = new Node(value, head_);
        if (!head_) {
            head_ = node;
            tail_ = node;
            current_ = node;
            node->next = head_;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++count_;
    }

    // Returns data at current position; throws if empty.
    const T& current() const {
        if (!current_) throw std::runtime_error("CircularLinkedList is empty");
        return current_->data;
    }

    // Advances current to the next node in the circle.
    void rotateNext() {
        if (!current_) return;
        current_ = current_->next;
    }

    // Returns true if list is empty.
    bool isEmpty() const { return count_ == 0; }

    // Returns element count.
    size_t size() const { return count_; }
};

#endif
