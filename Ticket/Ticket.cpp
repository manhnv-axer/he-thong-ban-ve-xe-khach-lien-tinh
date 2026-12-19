#include "Ticket.h"
#include "../Utils/Helper.h"
#include <iomanip>
#include <iostream>
using namespace std;
Ticket::Ticket(const string& ticketId,
               const string& tripId,
               const string& passengerName,
               const string& phone,
               int seatNo,
               long long price)
    : ticketId(ticketId),
      tripId(tripId),
      passengerName(passengerName),
      phone(phone),
      seatNo(seatNo),
      price(price) {}

void Ticket::hienThi() const {
    cout << left
              << setw(12) << ticketId
              << setw(10) << tripId
              << setw(24) << passengerName
              << setw(14) << phone
              << setw(6)  << seatNo
              << setw(14) << Helper::formatCurrency(price)
              << "\n";
}

string Ticket::toFileString() const {
    return ticketId + "|" + tripId + "|" + passengerName + "|" +
           phone + "|" + to_string(seatNo) + "|" + to_string(price);
}
