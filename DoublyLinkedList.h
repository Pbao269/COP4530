#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <cstddef>
#include <functional>

/*
 * DoublyLinkedList<T> - Template doubly-linked list.
 * Interface: pushBack, pushFront, insertAfterLastIf, popFront, removeIf, findIf,
 *      printForward, printBackward, size, isEmpty.
 */

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& d, Node* p, Node* n) : data(d), prev(p), next(n) {}
    };

    Node* head_;
    Node* tail_;
    size_t count_;

public:
    // Constructs an empty list.
    DoublyLinkedList() : head_(nullptr), tail_(nullptr), count_(0) {}

    // Frees all nodes.
    ~DoublyLinkedList() {
        Node* curr = head_;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Appends element to the back.
    void pushBack(const T& value) {
        Node* node = new Node(value, tail_, nullptr);
        if (tail_) {
            tail_->next = node;
        } else {
            head_ = node;
        }
        tail_ = node;
        ++count_;
    }

    // Prepends element to the front.
    void pushFront(const T& value) {
        Node* node = new Node(value, nullptr, head_);
        if (head_) {
            head_->prev = node;
        } else {
            tail_ = node;
        }
        head_ = node;
        ++count_;
    }

    // Inserts value after the last matching node in the leading run; inserts at front if none.
    void insertAfterLastIf(std::function<bool(const T&)> pred, const T& value) {
        if (!head_) {
            pushFront(value);
            return;
        }

        Node* curr = head_;
        Node* lastMatch = nullptr;
        while (curr && pred(curr->data)) {
            lastMatch = curr;
            curr = curr->next;
        }

        if (!lastMatch) {
            pushFront(value);
            return;
        }

        Node* node = new Node(value, lastMatch, lastMatch->next);
        if (lastMatch->next) {
            lastMatch->next->prev = node;
        } else {
            tail_ = node;
        }
        lastMatch->next = node;
        ++count_;
    }

    // Removes and returns front element; returns false if empty.
    bool popFront(T& out) {
        if (!head_) return false;
        out = head_->data;
        Node* next = head_->next;
        delete head_;
        head_ = next;
        if (head_) {
            head_->prev = nullptr;
        } else {
            tail_ = nullptr;
        }
        --count_;
        return true;
    }

    // Removes first element matching predicate; returns true if removed.
    bool removeIf(std::function<bool(const T&)> pred) {
        Node* curr = head_;
        while (curr) {
            if (pred(curr->data)) {
                if (curr->prev) {
                    curr->prev->next = curr->next;
                } else {
                    head_ = curr->next;
                }
                if (curr->next) {
                    curr->next->prev = curr->prev;
                } else {
                    tail_ = curr->prev;
                }
                delete curr;
                --count_;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    // Returns pointer to first match or nullptr.
    T* findIf(std::function<bool(const T&)> pred) {
        Node* curr = head_;
        while (curr) {
            if (pred(curr->data)) {
                return &curr->data;
            }
            curr = curr->next;
        }
        return nullptr;
    }

    // Traverses forward, calling printer on each element.
    void printForward(std::function<void(const T&)> printer) const {
        Node* curr = head_;
        while (curr) {
            printer(curr->data);
            curr = curr->next;
        }
    }

    // Traverses backward, calling printer on each element.
    void printBackward(std::function<void(const T&)> printer) const {
        Node* curr = tail_;
        while (curr) {
            printer(curr->data);
            curr = curr->prev;
        }
    }

    // Returns element count.
    size_t size() const { return count_; }

    // Returns true if list is empty.
    bool isEmpty() const { return count_ == 0; }
};

#endif
