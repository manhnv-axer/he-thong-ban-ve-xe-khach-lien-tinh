#include "TicketMenu.h"
#include <iostream>

using namespace std;

void runTicketMenu(TicketList& tl, UserList& ul, TripList& trl) {
    int chon;
    do {
        cout << "\n--- MENU VE XE ---\n";
        cout << "1. Dat ve\n2. Huy ve\n3. Xem danh sach ve\n0. Quay lai\nChon: ";
        cin >> chon; cin.ignore();

        if (chon == 1) bookTicket(tl, ul, trl);
        else if (chon == 2) cancelTicket(tl);
        else if (chon == 3) showTickets(tl);
    } while (chon != 0);
}