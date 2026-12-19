#include "Trip.h"

WaitRequest::WaitRequest(const std::string& requestId,
                         const std::string& tripId,
                         const std::string& passengerName,
                         const std::string& phone,
                         const DateTime& createdAt)
    : requestId(requestId),
      tripId(tripId),
      passengerName(passengerName),
      phone(phone),
      createdAt(createdAt) {}

Trip::Trip(const std::string& tripId,
           const std::string& route,
           const DateTime& departure,
           const std::string& licensePlate,
           int totalSeats,
           long long price)
    : tripId(tripId),
      route(route),
      departure(departure),
      licensePlate(licensePlate),
      totalSeats(totalSeats),
      price(price) {
    initSeatMap(seatMap, tripId, totalSeats);
}

int Trip::bookedCount() const {
    return countBookedSeats(seatMap);
}

int Trip::emptyCount() const {
    return countEmptySeats(seatMap);
}

double Trip::occupancyRate() const {
    return getOccupancyRate(seatMap);
}

long long Trip::totalRevenue() const {
    return tickets.totalRevenue();
}
