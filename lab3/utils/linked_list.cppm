export module linked_list;

import std;

export template <typename T>
struct node {
    T value;
    node* prev;
    node* next;

    node(const T& v, node* p, node* n)
        : value(v), prev(p), next(n) {}
};

export template <typename T>
class linked_list {
private:
    node<T>* head_;
    node<T>* tail_;
    std::size_t size_;

    void clear() {
        while (head_ != nullptr) {
            node<T>* next = head_->next;
            delete head_;
            head_ = next;
        }

        tail_ = nullptr;
        size_ = 0;
    }

public:
    linked_list()
        : head_(nullptr), tail_(nullptr), size_(0) {}

    ~linked_list() {
        clear();
    }

    linked_list(const linked_list& other)
        : head_(nullptr), tail_(nullptr), size_(0) {
        for (const node<T>* current = other.head_; current != nullptr; current = current->next) {
            push_tail(current->value);
        }
    }

    linked_list& operator=(const linked_list& other) {
        if (this != &other) {
            linked_list tmp(other);

            clear();

            head_ = tmp.head_;
            tail_ = tmp.tail_;
            size_ = tmp.size_;

            tmp.head_ = nullptr;
            tmp.tail_ = nullptr;
            tmp.size_ = 0;
        }

        return *this;
    }

    void push_tail(const T& value) {
        node<T>* new_node = new node<T>(value, tail_, nullptr);

        if (tail_ != nullptr) {
            tail_->next = new_node;
        } else {
            head_ = new_node;
        }

        tail_ = new_node;
        ++size_;
    }

    node<T>* head() {
        return head_;
    }

    std::size_t size() const {
        return size_;
    }
};