#include "TicketList.h"
using namespace std;
void TicketList::pushBack(const Ticket& tk) {
    list_.pushBack(tk);
}

bool TicketList::removeById(const string& ticketId, Ticket* outRemoved) {
    return list_.removeFirst(
        [&](const Ticket& t) { return t.ticketId == ticketId; },
        outRemoved
    );
}

Ticket* TicketList::findById(const string& ticketId) {
    return list_.findFirst([&](const Ticket& t) { return t.ticketId == ticketId; });
}

const Ticket* TicketList::findById(const string& ticketId) const {
    return list_.findFirst([&](const Ticket& t) { return t.ticketId == ticketId; });
}

const Ticket* TicketList::findBySeat(int seatNo) const {
    return list_.findFirst([&](const Ticket& t) { return t.seatNo == seatNo; });
}

bool TicketList::containsId(const string& ticketId) const {
    return findById(ticketId) != nullptr;
}

long long TicketList::totalRevenue() const {
    long long sum = 0;
    const SinglyLinkedList<Ticket>::Node* cur = list_.head();
    while (cur) {
        sum += cur->data.price;
        cur = cur->next;
    }
    return sum;
}

void TicketList::clear() {
    list_.clear();
}
