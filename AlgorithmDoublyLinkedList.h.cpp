#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <string>

struct Ticket {
    std::string id;       // T_123456
    std::string tripId;
    std::string userId;
    int seat;
    double price;
    std::string status;   // "BOOKED" hoac "CANCELLED"
};

struct TicketNode {
    Ticket data;
    TicketNode* prev = nullptr;
    TicketNode* next = nullptr;
};

struct DoublyLinkedList {
    TicketNode* head = nullptr;
    TicketNode* tail = nullptr;
};

inline void addTicketNode(DoublyLinkedList& list, Ticket t) {
    TicketNode* p = new TicketNode{t, nullptr, nullptr};
    if (!list.head) list.head = list.tail = p;
    else { list.tail->next = p; p->prev = list.tail; list.tail = p; }
}

#endif