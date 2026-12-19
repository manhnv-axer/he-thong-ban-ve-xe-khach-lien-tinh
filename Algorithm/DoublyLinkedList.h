#pragma once

// Danh sach lien ket kep (tu cai dat, khong dung std::list)
// Ho tro duyet xuoi (head -> tail), duyet nguoc (tail -> head),
// chen co thu tu theo ham so sanh, xoa nut O(1) khi da co con tro nut.
template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        explicit Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int count_ = 0;

public:
    DoublyLinkedList() = default;

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    DoublyLinkedList(DoublyLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), count_(other.count_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.count_ = 0;
    }

    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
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

    ~DoublyLinkedList() {
        clear();
    }

    template <typename Compare>
    Node* insertSorted(const T& value, Compare less) {
        Node* node = new Node(value);
        if (!head_) {
            head_ = tail_ = node;
            ++count_;
            return node;
        }
        if (less(value, head_->data)) {
            node->next = head_;
            head_->prev = node;
            head_ = node;
            ++count_;
            return node;
        }
        if (!less(value, tail_->data)) {
            node->prev = tail_;
            tail_->next = node;
            tail_ = node;
            ++count_;
            return node;
        }
        Node* cur = head_->next;
        while (cur && !less(value, cur->data)) {
            cur = cur->next;
        }
        Node* prevNode = cur->prev;
        node->prev = prevNode;
        node->next = cur;
        prevNode->next = node;
        cur->prev = node;
        ++count_;
        return node;
    }

    void removeNode(Node* node) {
        if (!node) return;
        if (node->prev) node->prev->next = node->next;
        else head_ = node->next;
        if (node->next) node->next->prev = node->prev;
        else tail_ = node->prev;
        delete node;
        --count_;
    }

    template <typename Predicate>
    Node* findNode(Predicate pred) {
        Node* cur = head_;
        while (cur) {
            if (pred(cur->data)) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    template <typename Predicate>
    const Node* findNode(Predicate pred) const {
        const Node* cur = head_;
        while (cur) {
            if (pred(cur->data)) return cur;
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
    Node* tail() { return tail_; }
    const Node* tail() const { return tail_; }
    int size() const { return count_; }
    bool empty() const { return count_ == 0; }
};
