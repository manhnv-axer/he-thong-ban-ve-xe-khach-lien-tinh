#ifndef QUEUE_H
#define QUEUE_H

#include <string>

struct WaitNode {
    std::string tripId;
    std::string userId;
    std::string phone;
    WaitNode* next;
};

struct Queue {
    WaitNode* front = nullptr;
    WaitNode* rear = nullptr;
};

inline bool isEmpty(const Queue& q) {
    return q.front == nullptr;
}

inline void enqueue(Queue& q, std::string tripId, std::string userId, std::string phone) {
    WaitNode* p = new WaitNode{tripId, userId, phone, nullptr};
    if (isEmpty(q)) q.front = q.rear = p;
    else { q.rear->next = p; q.rear = p; }
}

inline bool dequeue(Queue& q, WaitNode& out) {
    if (isEmpty(q)) return false;
    WaitNode* temp = q.front;
    out = *temp;
    q.front = q.front->next;
    if (!q.front) q.rear = nullptr;
    delete temp;
    return true;
}

#endif