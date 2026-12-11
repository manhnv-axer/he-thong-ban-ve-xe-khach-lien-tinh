#include "TicketList.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>

using namespace std;

string genTicketId() {
    return "T_" + to_string(100000 + rand() % 900000);
}

void loadTickets(TicketList& tl) {
    ifstream f("Data/tickets.txt");
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Ticket t;
        string seatStr, priceStr;
        getline(ss, t.id, '|');
        getline(ss, t.tripId, '|');
        getline(ss, t.userId, '|');
        getline(ss, seatStr, '|');
        getline(ss, priceStr, '|');
        getline(ss, t.status, '|');
        t.seat = stoi(seatStr);
        t.price = stod(priceStr);
        addTicketNode(tl.tickets, t);
    }
}

void saveTickets(const TicketList& tl) {
    ofstream f("Data/tickets.txt");
    for (TicketNode* p = tl.tickets.head; p; p = p->next) {
        f << p->data.id << "|" << p->data.tripId << "|" << p->data.userId << "|"
          << p->data.seat << "|" << (long long)p->data.price << "|" << p->data.status << "\n";
    }
}

bool isSeatTaken(const TicketList& tl, string tripId, int seat) {
    for (TicketNode* p = tl.tickets.head; p; p = p->next) {
        if (p->data.tripId == tripId && p->data.seat == seat && p->data.status == "BOOKED")
            return true;
    }
    return false;
}

int countBooked(const TicketList& tl, string tripId) {
    int cnt = 0;
    for (TicketNode* p = tl.tickets.head; p; p = p->next) {
        if (p->data.tripId == tripId && p->data.status == "BOOKED") cnt++;
    }
    return cnt;
}

void bookTicket(TicketList& tl, UserList& ul, TripList& trl) {
    string phone, tripId;
    cout << "Nhap SDT khach hang: "; getline(cin, phone);
    User* u = ul.findByPhone(phone); // Goi ham tim khach ben module User
    if (!u) { cout << "Khong tim thay khach hang!\n"; return; }

    cout << "Nhap ma chuyen xe: "; getline(cin, tripId);
    Trip* tr = trl.findById(tripId); // Goi ham tim chuyen ben module Trip
    if (!tr) { cout << "Khong tim thay chuyen xe!\n"; return; }

    // Het ghe -> Dua vao hang doi FIFO
    if (countBooked(tl, tripId) >= tr->totalSeats) {
        cout << "Chuyen da het ghe! Vao hang cho? (1: Co / 0: Khong): ";
        int c; cin >> c; cin.ignore();
        if (c == 1) {
            enqueue(tl.waitlist, tripId, u->id, u->phone);
            cout << "Da them vao hang cho!\n";
        }
        return;
    }

    int seat;
    cout << "Chon so ghe (1 - " << tr->totalSeats << "): ";
    cin >> seat; cin.ignore();

    if (seat < 1 || seat > tr->totalSeats || isSeatTaken(tl, tripId, seat)) {
        cout << "Ghe khong hop le hoac da dat!\n";
        return;
    }

    Ticket t{genTicketId(), tripId, u->id, seat, tr->price, "BOOKED"};
    addTicketNode(tl.tickets, t);
    saveTickets(tl);
    cout << "Dat ve thanh cong! Ma ve: " << t.id << "\n";
}

void cancelTicket(TicketList& tl) {
    string id;
    cout << "Nhap ma ve can huy: "; getline(cin, id);

    TicketNode* target = nullptr;
    for (TicketNode* p = tl.tickets.head; p; p = p->next) {
        if (p->data.id == id && p->data.status == "BOOKED") {
            target = p;
            break;
        }
    }
    if (!target) { cout << "Khong tim thay ve!\n"; return; }

    target->data.status = "CANCELLED";
    cout << "Da huy ve " << id << " (Ghe " << target->data.seat << ").\n";

    // Kiem tra hang cho de don khach len ghe vua huy
    Queue temp;
    WaitNode item;
    bool done = false;
    while (dequeue(tl.waitlist, item)) {
        if (!done && item.tripId == target->data.tripId) {
            Ticket newT{genTicketId(), item.tripId, item.userId, target->data.seat, target->data.price, "BOOKED"};
            addTicketNode(tl.tickets, newT);
            cout << "Tu dong cap ghe cho khach hang cho: " << item.phone << " | Ma ve: " << newT.id << "\n";
            done = true;
        } else {
            enqueue(temp, item.tripId, item.userId, item.phone);
        }
    }
    tl.waitlist = temp;
    saveTickets(tl);
}

void showTickets(const TicketList& tl) {
    for (TicketNode* p = tl.tickets.head; p; p = p->next) {
        cout << p->data.id << " | Chuyen: " << p->data.tripId
             << " | KH: " << p->data.userId << " | Ghe: " << p->data.seat
             << " | " << p->data.status << "\n";
    }
}