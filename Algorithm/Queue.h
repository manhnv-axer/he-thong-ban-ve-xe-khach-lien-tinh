#pragma once

// Hang doi FIFO (tu cai dat bang DSLK don, khong dung std::queue)
// enqueue O(1), dequeue O(1), peek O(1).
template <typename T>
class Queue {
public:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& value) : data(value), next(nullptr) {}
    };

private:
    Node* front_ = nullptr;
    Node* rear_ = nullptr;
    int count_ = 0;

public:
    Queue() = default;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    Queue(Queue&& other) noexcept
        : front_(other.front_), rear_(other.rear_), count_(other.count_) {
        other.front_ = nullptr;
        other.rear_ = nullptr;
        other.count_ = 0;
    }

    Queue& operator=(Queue&& other) noexcept {
        if (this != &other) {
            clear();
            front_ = other.front_;
            rear_ = other.rear_;
            count_ = other.count_;
            other.front_ = nullptr;
            other.rear_ = nullptr;
            other.count_ = 0;
        }
        return *this;
    }

    ~Queue() {
        clear();
    }

    void enqueue(const T& value) {
        Node* node = new Node(value);
        if (!rear_) {
            front_ = rear_ = node;
        } else {
            rear_->next = node;
            rear_ = node;
        }
        ++count_;
    }

    bool dequeue(T& outValue) {
        if (!front_) return false;
        Node* temp = front_;
        outValue = temp->data;
        front_ = front_->next;
        if (!front_) rear_ = nullptr;
        delete temp;
        --count_;
        return true;
    }

    const T* peek() const {
        return front_ ? &front_->data : nullptr;
    }

    template <typename Predicate>
    bool contains(Predicate pred) const {
        const Node* cur = front_;
        while (cur) {
            if (pred(cur->data)) return true;
            cur = cur->next;
        }
        return false;
    }

    void clear() {
        Node* cur = front_;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        front_ = rear_ = nullptr;
        count_ = 0;
    }

    const Node* head() const { return front_; }
    int size() const { return count_; }
    bool empty() const { return count_ == 0; }
};
