export module linked_list;

import std;

export template <typename T>
struct Node {
    T value;
    Node* next;
};

export template <typename T>
class LinkedList {
private:
    Node<T>* head_;
    Node<T>* tail_;
    std::size_t size_;

    void clear() {
        while (head_ != nullptr) {
            Node<T>* next = head_->next;
            delete head_;
            head_ = next;
        }

        tail_ = nullptr;
        size_ = 0;
    }

public:
    LinkedList()
        : head_(nullptr), tail_(nullptr), size_(0) {}

    LinkedList(
        std::size_t count,
        const T& lower,
        const T& upper,
        std::mt19937::result_type seed
    )
        : head_(nullptr), tail_(nullptr), size_(0) {
        std::mt19937 gen(seed);

        for (std::size_t i = 0; i < count; ++i) {
            if constexpr (std::is_integral_v<T>) {
                std::uniform_int_distribution<T> dist(lower, upper);
                push_tail(dist(gen));
            } else if constexpr (std::is_floating_point_v<T>) {
                std::uniform_real_distribution<T> dist(lower, upper);
                push_tail(dist(gen));
            } else {
                static_assert(
                    std::is_arithmetic_v<T>,
                    "Random constructor supports arithmetic types only"
                );
            }
        }
    }

    ~LinkedList() {
        clear();
    }

    LinkedList(const LinkedList& other)
        : head_(nullptr), tail_(nullptr), size_(0) {
        for (Node<T>* current = other.head_; current != nullptr; current = current->next) {
            push_tail(current->value);
        }
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();

            for (Node<T>* current = other.head_; current != nullptr; current = current->next) {
                push_tail(current->value);
            }
        }

        return *this;
    }

    void push_tail(const T& value) {
        Node<T>* node = new Node<T>{value, nullptr};

        if (tail_ != nullptr) {
            tail_->next = node;
        } else {
            head_ = node;
        }

        tail_ = node;
        ++size_;
    }

    void push_tail(const LinkedList& other) {
        for (Node<T>* current = other.head_; current != nullptr; current = current->next) {
            push_tail(current->value);
        }
    }


    std::size_t size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }

    void print(std::ostream& os) const {
        for (Node<T>* current = head_; current != nullptr; current = current->next) {
            if (current != head_) {
                os << ' ';
            }

            os << current->value;
        }
    }

};

export template <typename T>
std::ostream& operator<<(std::ostream& os, const LinkedList<T>& list) {
    list.print(os);
    return os;
}