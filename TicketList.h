#ifndef TICKETLIST_H
#define TICKETLIST_H

#include <iostream>
#include <vector>

#include "Ticket.h"
#include "UserList.h"
#include "TripList.h"

using namespace std;

struct TicketList {
    vector<Ticket> data;
};

void createTicket(
    UserList& users,
    TripList& trips,
    TicketList& tickets
);

void printTickets(const TicketList& list);

#endif