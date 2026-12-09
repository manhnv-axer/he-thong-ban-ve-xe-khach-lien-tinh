#ifndef TICKET_H
#define TICKET_H

#include <iostream>
#include <string>

using namespace std;

struct Ticket {
    string ticketId;
    string userId;
    string tripId;

    Ticket(string ticketId = "", string userId = "", string tripId = "");
};

#endif