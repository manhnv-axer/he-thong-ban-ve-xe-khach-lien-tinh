#pragma once

// Danh sach lien ket don (tu cai dat, khong dung std::list / std::forward_list)
// Dung luu danh sach ve da ban cua moi chuyen va chuoi va cham (bucket) cua bang bam.
template <typename T>
class SinglyLinkedList {
public:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& value) : data(value), next(nullptr) {}
    };

private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int count_ = 0;

public:
    SinglyLinkedList() = default;

    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    SinglyLinkedList(SinglyLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), count_(other.count_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.count_ = 0;
    }

    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_;
            tail_ = other.tail_;
            count_ = other.count_;
            other.head_ = nullptr;
            other.tail_ = nullptr;
            other.count_ = 0;
        }
        return *this;
    }

    ~SinglyLinkedList() {
        clear();
    }

    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (!tail_) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++count_;
    }

    template <typename Predicate>
    bool removeFirst(Predicate pred, T* outRemoved = nullptr) {
        Node* prev = nullptr;
        Node* cur = head_;
        while (cur) {
            if (pred(cur->data)) {
                if (outRemoved) *outRemoved = cur->data;
                if (prev) prev->next = cur->next;
                else head_ = cur->next;
                if (cur == tail_) tail_ = prev;
                delete cur;
                --count_;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    template <typename Predicate>
    T* findFirst(Predicate pred) {
        Node* cur = head_;
        while (cur) {
            if (pred(cur->data)) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    template <typename Predicate>
    const T* findFirst(Predicate pred) const {
        const Node* cur = head_;
        while (cur) {
            if (pred(cur->data)) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    void clear() {
        Node* cur = head_;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_ = tail_ = nullptr;
        count_ = 0;
    }

    Node* head() { return head_; }
    const Node* head() const { return head_; }
    int size() const { return count_; }
    bool empty() const { return count_ == 0; }
};
