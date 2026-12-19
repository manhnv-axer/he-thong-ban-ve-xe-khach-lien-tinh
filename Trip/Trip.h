#pragma once
#include <string>
#include "DateTime.h"
#include "../Seat/Seat.h"
#include "../Ticket/TicketList.h"
#include "../Algorithm/Queue.h"

// Yeu cau cho ve trong hang doi FIFO khi chuyen xe da het ghe
struct WaitRequest {
    std::string requestId;
    std::string tripId;
    std::string passengerName;
    std::string phone;
    DateTime createdAt;

    WaitRequest() = default;
    WaitRequest(const std::string& requestId,
                const std::string& tripId,
                const std::string& passengerName,
                const std::string& phone,
                const DateTime& createdAt);
};

// Mot chuyen xe khach lien tinh:
// - Mang trang thai ghe (SeatMap: 40 hoac 45 ghe)
// - DSLK don ve da ban (TicketList)
// - Hang doi khach cho (Queue<WaitRequest>)
struct Trip {
    std::string tripId;
    std::string route;
    DateTime departure;
    std::string licensePlate;
    int totalSeats = SEAT_40;
    long long price = 0;

    SeatMap seatMap;
    TicketList tickets;
    Queue<WaitRequest> waitQueue;

    Trip(const std::string& tripId,
         const std::string& route,
         const DateTime& departure,
         const std::string& licensePlate,
         int totalSeats,
         long long price);

    Trip(const Trip&) = delete;
    Trip& operator=(const Trip&) = delete;

    int bookedCount() const;
    int emptyCount() const;
    double occupancyRate() const;
    long long totalRevenue() const;
};
