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

    void push_head(const T& value) {
        Node<T>* node = new Node<T>{value, head_};
        head_ = node;

        if (tail_ == nullptr) {
            tail_ = node;
        }

        ++size_;
    }

    void push_head(const LinkedList& other) {
        LinkedList<T> prefix;

        for (Node<T>* current = other.head_; current != nullptr; current = current->next) {
            prefix.push_tail(current->value);
        }

        if (prefix.head_ == nullptr) {
            return;
        }

        prefix.tail_->next = head_;
        head_ = prefix.head_;

        if (tail_ == nullptr) {
            tail_ = prefix.tail_;
        }

        size_ += prefix.size_;

        prefix.head_ = nullptr;
        prefix.tail_ = nullptr;
        prefix.size_ = 0;
    }

    T pop_head() {
        if (head_ == nullptr) {
            throw std::out_of_range("List is empty");
        }

        Node<T>* old = head_;
        T value = old->value;

        head_ = old->next;

        if (head_ == nullptr) {
            tail_ = nullptr;
        }

        delete old;
        --size_;

        return value;
    }

    T pop_tail() {
        if (head_ == nullptr) {
            throw std::out_of_range("List is empty");
        }

        if (head_ == tail_) {
            T value = head_->value;

            delete head_;
            head_ = nullptr;
            tail_ = nullptr;
            --size_;

            return value;
        }

        Node<T>* previous = head_;

        while (previous->next != tail_) {
            previous = previous->next;
        }

        T value = tail_->value;

        delete tail_;
        tail_ = previous;
        tail_->next = nullptr;
        --size_;

        return value;
    }

    void delete_node(const T& value) {
        Node<T>* current = head_;
        Node<T>* previous = nullptr;

        while (current != nullptr) {
            if (current->value == value) {
                Node<T>* next = current->next;

                if (previous == nullptr) {
                    head_ = next;
                } else {
                    previous->next = next;
                }

                if (current == tail_) {
                    tail_ = previous;
                }

                delete current;
                --size_;

                current = next;
            } else {
                previous = current;
                current = current->next;
            }
        }
    }

    T& operator[](std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }

        Node<T>* current = head_;

        for (std::size_t i = 0; i < index; ++i) {
            current = current->next;
        }

        return current->value;
    }

    const T& operator[](std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }

        Node<T>* current = head_;

        for (std::size_t i = 0; i < index; ++i) {
            current = current->next;
        }

        return current->value;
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