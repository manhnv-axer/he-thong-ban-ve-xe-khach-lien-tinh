#pragma once
#include <string>
using namespace std;
// Thong tin mot ve xe da ban (gan voi mot chuyen cu the)
struct Ticket {
    string ticketId;
    string tripId;
    string passengerName;
    string phone;
    int seatNo = 0;
    long long price = 0;

    Ticket() = default;
    Ticket(const string& ticketId,
           const string& tripId,
           const string& passengerName,
           const string& phone,
           int seatNo,
           long long price);

    void hienThi() const;
    string toFileString() const;
};
