#ifndef TICKET_LIST_H
#define TICKET_LIST_H

#include "../Algorithm/DoublyLinkedList.h"
#include "../Algorithm/Queue.h"
#include "../User/UserList.h"
#include "../Trip/TripList.h"

struct TicketList {
    DoublyLinkedList tickets;
    Queue waitlist;
};

void loadTickets(TicketList& tl);
void saveTickets(const TicketList& tl);
void bookTicket(TicketList& tl, UserList& ul, TripList& trl);
void cancelTicket(TicketList& tl);
void showTickets(const TicketList& tl);

#endif