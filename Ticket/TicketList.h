#pragma once
#include <string>
#include "Ticket.h"
#include "../Algorithm/SinglyLinkedList.h"
using namespace std;
// Danh sach ve da ban dung DSLK don tu cai dat (DA BO vector)
class TicketList {
private:
    SinglyLinkedList<Ticket> list_;

public:
    TicketList() = default;

    void pushBack(const Ticket& tk);
    bool removeById(const string& ticketId, Ticket* outRemoved = nullptr);
    Ticket* findById(const string& ticketId);
    const Ticket* findById(const string& ticketId) const;
    const Ticket* findBySeat(int seatNo) const;
    bool containsId(const string& ticketId) const;

    long long totalRevenue() const;
    void clear();

    const SinglyLinkedList<Ticket>::Node* head() const { return list_.head(); }
    int size() const { return list_.size(); }
    bool empty() const { return list_.empty(); }
};
