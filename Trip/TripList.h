#pragma once
#include <string>
#include "Trip.h"
#include "../Algorithm/DynamicArray.h"
#include "../Algorithm/DoublyLinkedList.h"
#include "../Algorithm/HashTable.h"
#include "../Seat/SeatList.h"
#include "../User/UserList.h"

const std::string TRIP_FILE_PATH     = "Data/trips.txt";
const std::string TICKET_FILE_PATH   = "Data/tickets.txt";
const std::string WAITLIST_FILE_PATH = "Data/waitlist.txt";

// Muc chi muc luu trong bang bam theo so dien thoai (O(1) trung binh)
struct TicketIndexEntry {
    std::string ticketId;
    std::string tripId;
    std::string route;
    DateTime departure;
    std::string passengerName;
    std::string phone;
    int seatNo = 0;
    long long price = 0;
    Trip* tripPtr = nullptr;
};

struct OpResult {
    bool success = false;
    std::string message;
};

struct BookResult {
    bool success = false;
    bool addedToWaitQueue = false;
    std::string message;
    std::string ticketId;
    std::string requestId;
    int assignedSeat = -1;
};

struct CancelResult {
    bool success = false;
    bool promotedWaiter = false;
    std::string message;
    std::string cancelledTicketId;
    int freedSeat = -1;
    Ticket promotedTicket;
};

struct TripSuggestion {
    Trip* trip = nullptr;
    int startSeat = -1;
    int count = 0;
    bool sameRow = false;
};

struct RouteStat {
    std::string route;
    int tripCount = 0;
    int totalSeats = 0;
    int bookedSeats = 0;
    long long totalRevenue = 0;
    double avgOccupancy() const {
        return totalSeats > 0 ? (static_cast<double>(bookedSeats) * 100.0) / totalSeats : 0.0;
    }
};

struct TripStat {
    std::string tripId;
    std::string route;
    DateTime departure;
    int bookedSeats = 0;
    int totalSeats = 0;
    int waitingCount = 0;
    double occupancyRate = 0.0;
    long long revenue = 0;
};

struct LoadSummary {
    int tripsLoaded = 0;
    int ticketsLoaded = 0;
    int waitlistLoaded = 0;
    int skippedLines = 0;
    bool tripsFileFound = false;
};

// Quan ly trung tam chuyen xe bang DSLK kep (sap theo thoi gian khoi hanh)
// va bang bam theo SDT de tra cuu ve trong O(1) trung binh.
class TripList {
private:
    DoublyLinkedList<Trip*> trips_;
    HashTable<TicketIndexEntry> phoneIndex_;
    int totalTickets_ = 0;

    static bool tripLess(Trip* const& a, Trip* const& b);
    void indexTicket(Trip* trip, const Ticket& tk);
    void unindexTicket(const std::string& phone, const std::string& ticketId);
    void unindexAllTickets(Trip* trip);
    std::string genTicketId(const Trip* trip) const;
    std::string genRequestId(const Trip* trip) const;

public:
    TripList();
    ~TripList();

    TripList(const TripList&) = delete;
    TripList& operator=(const TripList&) = delete;

    void clearAll();

    // ---- CRUD chuyen xe ----
    Trip* findById(const std::string& tripId) const;
    OpResult addTrip(const std::string& tripId,
                     const std::string& route,
                     const DateTime& departure,
                     const std::string& licensePlate,
                     int totalSeats,
                     long long price);
    OpResult cancelTrip(const std::string& tripId);

    // ---- Duyet xuoi / nguoc & tim kiem ----
    void collectForward(DynamicArray<Trip*>& out) const;
    void collectBackward(DynamicArray<Trip*>& out) const;
    void searchByRouteAndDate(const std::string& routeQuery,
                              bool filterByDate,
                              const DateTime& date,
                              DynamicArray<Trip*>& out) const;

    // ---- Dat ve, huy ve & hang doi khach cho ----
    BookResult bookTicket(const std::string& tripId,
                          const std::string& passengerName,
                          const std::string& phone,
                          int seatNo,
                          bool allowWaitQueue,
                          UserList* userList = nullptr);
    BookResult enqueueWaiter(const std::string& tripId,
                             const std::string& passengerName,
                             const std::string& phone,
                             UserList* userList = nullptr);
    CancelResult cancelTicketById(const std::string& tripId, const std::string& ticketId);
    CancelResult cancelTicketBySeat(const std::string& tripId, int seatNo);

    // ---- Nap truc tiep tu file ----
    OpResult loadTicket(const std::string& ticketId,
                        const std::string& tripId,
                        const std::string& passengerName,
                        const std::string& phone,
                        int seatNo,
                        long long price);
    OpResult loadWaitRequest(const std::string& requestId,
                             const std::string& tripId,
                             const std::string& passengerName,
                             const std::string& phone,
                             const DateTime& createdAt);

    // ---- Tra cuu ve theo SDT (Bang bam O(1) TB vs Tuyen tinh O(N)) ----
    int lookupByPhoneHash(const std::string& phone, DynamicArray<TicketIndexEntry>& out) const;
    int lookupByPhoneLinear(const std::string& phone, DynamicArray<TicketIndexEntry>& out) const;

    // ---- Nang cao: goi y chuyen gan nhat con du k ghe lien nhau ----
    bool suggestNearestWithConsecutiveSeats(const std::string& routeQuery,
                                            const DateTime& refTime,
                                            int k,
                                            bool allowLinearFallback,
                                            TripSuggestion& out) const;

    // ---- Thong ke ----
    void computeRevenueByRoute(DynamicArray<RouteStat>& out) const;
    void computeOccupancyStats(DynamicArray<TripStat>& out, int sortMode = 0) const;
    int totalWaitingCount() const;
    long long totalSystemRevenue() const;

    // ---- Doc / ghi tep van ban & sinh du lieu mau ----
    LoadSummary loadAllFromFiles(const std::string& tripsPath = TRIP_FILE_PATH,
                                 const std::string& ticketsPath = TICKET_FILE_PATH,
                                 const std::string& waitlistPath = WAITLIST_FILE_PATH);
    bool saveAllToFiles(const std::string& tripsPath = TRIP_FILE_PATH,
                        const std::string& ticketsPath = TICKET_FILE_PATH,
                        const std::string& waitlistPath = WAITLIST_FILE_PATH,
                        const std::string& seatsPath = SEAT_FILE_PATH) const;
    bool saveSeatsSnapshot(const std::string& seatsPath = SEAT_FILE_PATH) const;
    void populateSampleData(UserList& users);

    // ---- Thong so tong quan & bang bam ----
    const DoublyLinkedList<Trip*>& rawList() const { return trips_; }
    int tripCount() const { return trips_.size(); }
    int totalTicketCount() const { return totalTickets_; }
    int hashBuckets() const { return phoneIndex_.bucketCount(); }
    int hashEntries() const { return phoneIndex_.size(); }
    int hashNonEmptyBuckets() const { return phoneIndex_.nonEmptyBuckets(); }
    double hashLoadFactor() const { return phoneIndex_.loadFactor(); }
    int hashMaxChain() const { return phoneIndex_.maxChainLength(); }
};
