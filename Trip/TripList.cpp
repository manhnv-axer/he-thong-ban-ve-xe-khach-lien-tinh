#include "TripList.h"
#include "../Utils/Helper.h"
#include "../Utils/Validator.h"
#include <cstdlib>
#include <fstream>

TripList::TripList() : phoneIndex_(67) {}

TripList::~TripList() {
    clearAll();
}

void TripList::clearAll() {
    DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        delete cur->data;
        cur = cur->next;
    }
    trips_.clear();
    phoneIndex_.clear();
    totalTickets_ = 0;
}

bool TripList::tripLess(Trip* const& a, Trip* const& b) {
    long long ka = a->departure.toKey();
    long long kb = b->departure.toKey();
    if (ka != kb) return ka < kb;
    return a->tripId < b->tripId;
}

void TripList::indexTicket(Trip* trip, const Ticket& tk) {
    TicketIndexEntry e;
    e.ticketId = tk.ticketId;
    e.tripId = trip->tripId;
    e.route = trip->route;
    e.departure = trip->departure;
    e.passengerName = tk.passengerName;
    e.phone = tk.phone;
    e.seatNo = tk.seatNo;
    e.price = tk.price;
    e.tripPtr = trip;
    phoneIndex_.insert(tk.phone, e);
    ++totalTickets_;
}

void TripList::unindexTicket(const std::string& phone, const std::string& ticketId) {
    bool removed = phoneIndex_.removeMatching(phone, [&](const TicketIndexEntry& e) {
        return e.ticketId == ticketId;
    });
    if (removed && totalTickets_ > 0) --totalTickets_;
}

void TripList::unindexAllTickets(Trip* trip) {
    if (!trip) return;
    const SinglyLinkedList<Ticket>::Node* cur = trip->tickets.head();
    while (cur) {
        unindexTicket(cur->data.phone, cur->data.ticketId);
        cur = cur->next;
    }
}

std::string TripList::genTicketId(const Trip* trip) const {
    std::string id;
    do {
        id = Helper::UniqueId("VE", 6);
    } while (trip && trip->tickets.containsId(id));
    return id;
}

std::string TripList::genRequestId(const Trip* trip) const {
    std::string id;
    do {
        id = Helper::UniqueId("WC", 6);
    } while (trip && trip->waitQueue.contains([&](const WaitRequest& w) { return w.requestId == id; }));
    return id;
}

static void syncUserIfMissing(UserList* userList, const std::string& name, const std::string& phone) {
    if (!userList) return;
    if (findUserByPhone(*userList, phone) != -1) return;
    Helper::seedRandom();
    std::string newId;
    do {
        newId = Helper::UniqueId("U", 8);
    } while (findUserById(*userList, newId) != -1);
    userList->add(User(newId, name, phone));
}

// ==================== CRUD CHUYEN XE ====================

Trip* TripList::findById(const std::string& tripId) const {
    std::string clean = Helper::trim(tripId);
    const DoublyLinkedList<Trip*>::Node* node = trips_.findNode(
        [&](Trip* const& t) { return t->tripId == clean; }
    );
    return node ? node->data : nullptr;
}

OpResult TripList::addTrip(const std::string& tripId,
                           const std::string& route,
                           const DateTime& departure,
                           const std::string& licensePlate,
                           int totalSeats,
                           long long price) {
    std::string cid = Helper::trim(tripId);
    std::string croute = Helper::trim(route);
    std::string cplate = Helper::trim(licensePlate);

    if (!Validator::isValidTripId(cid)) {
        return {false, "Ma chuyen khong hop le (2-20 ky tu: chu, so, '_', '-')."};
    }
    if (findById(cid) != nullptr) {
        return {false, "Ma chuyen da ton tai: " + cid};
    }
    if (!Validator::isValidRoute(croute)) {
        return {false, "Tuyen duong khong hop le (5-80 ky tu, khong chua '|')."};
    }
    if (!departure.isValid()) {
        return {false, "Ngay gio khoi hanh khong hop le."};
    }
    if (!Validator::isValidLicensePlate(cplate)) {
        return {false, "Bien so xe khong hop le."};
    }
    if (!Validator::isValidSeatCount(totalSeats)) {
        return {false, "So ghe chi duoc phep la 40 hoac 45."};
    }
    if (!Validator::isValidPrice(price)) {
        return {false, "Gia ve phai trong khoang 10,000 - 10,000,000 VND."};
    }

    Trip* trip = new Trip(cid, croute, departure, cplate, totalSeats, price);
    trips_.insertSorted(trip, tripLess);
    return {true, "Them chuyen xe " + cid + " thanh cong (da sap theo thoi gian)."};
}

OpResult TripList::cancelTrip(const std::string& tripId) {
    std::string cid = Helper::trim(tripId);
    DoublyLinkedList<Trip*>::Node* node = trips_.findNode(
        [&](Trip* const& t) { return t->tripId == cid; }
    );
    if (!node) {
        return {false, "Khong tim thay chuyen xe: " + cid};
    }

    Trip* trip = node->data;
    int tkCount = trip->tickets.size();
    int wCount = trip->waitQueue.size();
    unindexAllTickets(trip);
    trips_.removeNode(node);
    delete trip;

    return {true, "Da huy chuyen " + cid + " (" + std::to_string(tkCount) +
                  " ve va " + std::to_string(wCount) + " khach cho)."};
}

void TripList::collectForward(DynamicArray<Trip*>& out) const {
    out.clear();
    const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        out.add(cur->data);
        cur = cur->next;
    }
}

void TripList::collectBackward(DynamicArray<Trip*>& out) const {
    out.clear();
    const DoublyLinkedList<Trip*>::Node* cur = trips_.tail();
    while (cur) {
        out.add(cur->data);
        cur = cur->prev;
    }
}

void TripList::searchByRouteAndDate(const std::string& routeQuery,
                                    bool filterByDate,
                                    const DateTime& date,
                                    DynamicArray<Trip*>& out) const {
    out.clear();
    std::string q = Helper::trim(routeQuery);
    const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        Trip* t = cur->data;
        bool routeOk = q.empty() || Helper::containsIgnoreCase(t->route, q);
        bool dateOk = !filterByDate || t->departure.isSameDate(date);
        if (routeOk && dateOk) out.add(t);
        cur = cur->next;
    }
}

// ==================== DAT VE / HUY VE / HANG CHO ====================

OpResult TripList::loadTicket(const std::string& ticketId,
                              const std::string& tripId,
                              const std::string& passengerName,
                              const std::string& phone,
                              int seatNo,
                              long long price) {
    Trip* trip = findById(tripId);
    if (!trip) return {false, "Khong tim thay chuyen"};
    if (ticketId.empty() || Validator::hasDelimiter(ticketId)) return {false, "Ma ve loi"};
    if (!Validator::isValidName(passengerName) || !Validator::isValidPhone(phone)) return {false, "TT khach loi"};
    if (!isValidSeat(trip->seatMap, seatNo) || isSeatBooked(trip->seatMap, seatNo)) return {false, "Ghe loi"};
    if (trip->tickets.containsId(ticketId)) return {false, "Trung ma ve"};

    trip->seatMap.booked[seatNo] = true;
    Ticket tk(ticketId, trip->tripId, passengerName, phone, seatNo, price > 0 ? price : trip->price);
    trip->tickets.pushBack(tk);
    indexTicket(trip, tk);
    return {true, "OK"};
}

OpResult TripList::loadWaitRequest(const std::string& requestId,
                                   const std::string& tripId,
                                   const std::string& passengerName,
                                   const std::string& phone,
                                   const DateTime& createdAt) {
    Trip* trip = findById(tripId);
    if (!trip) return {false, "Khong tim thay chuyen"};
    if (!Validator::isValidName(passengerName) || !Validator::isValidPhone(phone)) return {false, "TT khach loi"};
    trip->waitQueue.enqueue(WaitRequest(requestId, trip->tripId, passengerName, phone, createdAt));
    return {true, "OK"};
}

BookResult TripList::bookTicket(const std::string& tripId,
                                const std::string& passengerName,
                                const std::string& phone,
                                int seatNo,
                                bool allowWaitQueue,
                                UserList* userList) {
    BookResult res;
    Trip* trip = findById(tripId);
    if (!trip) {
        res.message = "Khong tim thay chuyen xe: " + tripId;
        return res;
    }

    std::string cname = Helper::trim(passengerName);
    std::string cphone = Helper::trim(phone);
    if (!Validator::isValidName(cname)) {
        res.message = "Ho ten khong hop le (2-80 ky tu, khong chua '|').";
        return res;
    }
    if (!Validator::isValidPhone(cphone)) {
        res.message = "So dien thoai khong hop le (bat dau bang 0, 9-11 chu so).";
        return res;
    }

    if (isTripFull(trip->seatMap)) {
        if (allowWaitQueue) return enqueueWaiter(trip->tripId, cname, cphone, userList);
        res.message = "Chuyen xe " + trip->tripId + " da het ghe!";
        return res;
    }

    if (!isValidSeat(trip->seatMap, seatNo)) {
        res.message = "So ghe khong hop le (1-" + std::to_string(trip->totalSeats) + ").";
        return res;
    }
    if (isSeatBooked(trip->seatMap, seatNo)) {
        res.message = "Ghe so " + std::to_string(seatNo) + " da co nguoi dat!";
        return res;
    }

    trip->seatMap.booked[seatNo] = true;
    std::string tkId = genTicketId(trip);
    Ticket tk(tkId, trip->tripId, cname, cphone, seatNo, trip->price);
    trip->tickets.pushBack(tk);
    indexTicket(trip, tk);
    syncUserIfMissing(userList, cname, cphone);

    res.success = true;
    res.ticketId = tkId;
    res.assignedSeat = seatNo;
    res.message = "Dat ve thanh cong! Ma ve: " + tkId + " | Ghe: " + std::to_string(seatNo) +
                  " | Gia: " + Helper::formatCurrency(trip->price);
    return res;
}

BookResult TripList::enqueueWaiter(const std::string& tripId,
                                   const std::string& passengerName,
                                   const std::string& phone,
                                   UserList* userList) {
    BookResult res;
    Trip* trip = findById(tripId);
    if (!trip) {
        res.message = "Khong tim thay chuyen xe: " + tripId;
        return res;
    }

    std::string cname = Helper::trim(passengerName);
    std::string cphone = Helper::trim(phone);
    if (!Validator::isValidName(cname) || !Validator::isValidPhone(cphone)) {
        res.message = "Ho ten hoac so dien thoai khong hop le.";
        return res;
    }
    if (!isTripFull(trip->seatMap)) {
        res.message = "Chuyen van con ghe trong, vui long dat ve truc tiep!";
        return res;
    }
    if (trip->waitQueue.contains([&](const WaitRequest& w) { return w.phone == cphone; })) {
        res.message = "SDT " + cphone + " da co trong hang doi cho cua chuyen nay!";
        return res;
    }

    std::string reqId = genRequestId(trip);
    trip->waitQueue.enqueue(WaitRequest(reqId, trip->tripId, cname, cphone, DateTime::now()));
    syncUserIfMissing(userList, cname, cphone);

    res.success = true;
    res.addedToWaitQueue = true;
    res.requestId = reqId;
    res.message = "Chuyen " + trip->tripId + " da het ghe. Da them " + cname +
                  " vao hang doi cho (Ma cho: " + reqId +
                  ", vi tri thu " + std::to_string(trip->waitQueue.size()) + ").";
    return res;
}

CancelResult TripList::cancelTicketById(const std::string& tripId, const std::string& ticketId) {
    CancelResult res;
    Trip* trip = findById(tripId);
    if (!trip) {
        res.message = "Khong tim thay chuyen xe: " + tripId;
        return res;
    }

    std::string ctid = Helper::trim(ticketId);
    Ticket removed;
    if (!trip->tickets.removeById(ctid, &removed)) {
        res.message = "Khong tim thay ma ve " + ctid + " tren chuyen " + trip->tripId;
        return res;
    }

    unindexTicket(removed.phone, removed.ticketId);
    trip->seatMap.booked[removed.seatNo] = false;

    res.success = true;
    res.cancelledTicketId = removed.ticketId;
    res.freedSeat = removed.seatNo;

    // Neu hang doi cho co khach -> chuyen ghe vua huy cho khach dau hang doi (FIFO)
    WaitRequest nextWaiter;
    if (trip->waitQueue.dequeue(nextWaiter)) {
        trip->seatMap.booked[removed.seatNo] = true;
        std::string newTkId = genTicketId(trip);
        Ticket promoted(newTkId, trip->tripId, nextWaiter.passengerName,
                        nextWaiter.phone, removed.seatNo, trip->price);
        trip->tickets.pushBack(promoted);
        indexTicket(trip, promoted);

        res.promotedWaiter = true;
        res.promotedTicket = promoted;
        res.message = "Da huy ve " + removed.ticketId + " (ghe " + std::to_string(removed.seatNo) +
                      "). Da chuyen ghe cho khach dau hang doi: " + nextWaiter.passengerName +
                      " (SDT: " + nextWaiter.phone + ", ma ve moi: " + newTkId + ").";
    } else {
        res.message = "Da huy ve " + removed.ticketId + ". Ghe " +
                      std::to_string(removed.seatNo) + " da trong tro lai.";
    }
    return res;
}

CancelResult TripList::cancelTicketBySeat(const std::string& tripId, int seatNo) {
    CancelResult res;
    Trip* trip = findById(tripId);
    if (!trip) {
        res.message = "Khong tim thay chuyen xe: " + tripId;
        return res;
    }
    const Ticket* tk = trip->tickets.findBySeat(seatNo);
    if (!tk) {
        res.message = "Ghe " + std::to_string(seatNo) + " tren chuyen " +
                      trip->tripId + " hien khong co ve da dat.";
        return res;
    }
    std::string tkId = tk->ticketId;
    return cancelTicketById(trip->tripId, tkId);
}

// ==================== TRA CUU ====================

int TripList::lookupByPhoneHash(const std::string& phone, DynamicArray<TicketIndexEntry>& out) const {
    out.clear();
    std::string cphone = Helper::trim(phone);
    if (cphone.empty()) return 0;
    return phoneIndex_.getAll(cphone, out);
}

int TripList::lookupByPhoneLinear(const std::string& phone, DynamicArray<TicketIndexEntry>& out) const {
    out.clear();
    std::string cphone = Helper::trim(phone);
    if (cphone.empty()) return 0;
    int found = 0;
    const DoublyLinkedList<Trip*>::Node* tNode = trips_.head();
    while (tNode) {
        Trip* t = tNode->data;
        const SinglyLinkedList<Ticket>::Node* kNode = t->tickets.head();
        while (kNode) {
            if (kNode->data.phone == cphone) {
                TicketIndexEntry e;
                e.ticketId = kNode->data.ticketId;
                e.tripId = t->tripId;
                e.route = t->route;
                e.departure = t->departure;
                e.passengerName = kNode->data.passengerName;
                e.phone = kNode->data.phone;
                e.seatNo = kNode->data.seatNo;
                e.price = kNode->data.price;
                e.tripPtr = t;
                out.add(e);
                ++found;
            }
            kNode = kNode->next;
        }
        tNode = tNode->next;
    }
    return found;
}

// ==================== NANG CAO ====================

bool TripList::suggestNearestWithConsecutiveSeats(const std::string& routeQuery,
                                                  const DateTime& refTime,
                                                  int k,
                                                  bool allowLinearFallback,
                                                  TripSuggestion& out) const {
    out = TripSuggestion{};
    if (k <= 0 || k > MAX_SEAT) return false;
    std::string q = Helper::trim(routeQuery);
    long long refMin = refTime.toEpochMinutes();

    const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        Trip* t = cur->data;
        if (!q.empty() && !Helper::containsIgnoreCase(t->route, q)) {
            cur = cur->next;
            continue;
        }
        if (t->departure.toEpochMinutes() < refMin) {
            cur = cur->next;
            continue;
        }
        bool sameRow = false;
        int startSeat = findConsecutiveEmptySeats(t->seatMap, k, sameRow, allowLinearFallback);
        if (startSeat != -1) {
            out.trip = t;
            out.startSeat = startSeat;
            out.count = k;
            out.sameRow = sameRow;
            return true; // DSLK kep da sap theo thoi gian -> chuyen dau tien la gan nhat
        }
        cur = cur->next;
    }
    return false;
}

// ==================== THONG KE ====================

void TripList::computeRevenueByRoute(DynamicArray<RouteStat>& out) const {
    out.clear();
    const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        Trip* t = cur->data;
        int idx = -1;
        for (int i = 0; i < out.count; ++i) {
            if (Helper::toLowerAscii(out[i].route) == Helper::toLowerAscii(t->route)) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            RouteStat rs;
            rs.route = t->route;
            out.add(rs);
            idx = out.count - 1;
        }
        out[idx].tripCount += 1;
        out[idx].totalSeats += t->totalSeats;
        out[idx].bookedSeats += t->bookedCount();
        out[idx].totalRevenue += t->totalRevenue();
        cur = cur->next;
    }

    sortArray(out, [](const RouteStat& a, const RouteStat& b) {
        if (a.totalRevenue != b.totalRevenue) return a.totalRevenue > b.totalRevenue;
        return a.route < b.route;
    });
}

void TripList::computeOccupancyStats(DynamicArray<TripStat>& out, int sortMode) const {
    out.clear();
    const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        Trip* t = cur->data;
        TripStat s;
        s.tripId = t->tripId;
        s.route = t->route;
        s.departure = t->departure;
        s.bookedSeats = t->bookedCount();
        s.totalSeats = t->totalSeats;
        s.waitingCount = t->waitQueue.size();
        s.occupancyRate = t->occupancyRate();
        s.revenue = t->totalRevenue();
        out.add(s);
        cur = cur->next;
    }
    if (sortMode == 1) {
        sortArray(out, [](const TripStat& a, const TripStat& b) {
            if (a.occupancyRate != b.occupancyRate) return a.occupancyRate > b.occupancyRate;
            return a.departure.toKey() < b.departure.toKey();
        });
    } else if (sortMode == 2) {
        sortArray(out, [](const TripStat& a, const TripStat& b) {
            if (a.revenue != b.revenue) return a.revenue > b.revenue;
            return a.departure.toKey() < b.departure.toKey();
        });
    }
}

int TripList::totalWaitingCount() const {
    int sum = 0;
    const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        sum += cur->data->waitQueue.size();
        cur = cur->next;
    }
    return sum;
}

long long TripList::totalSystemRevenue() const {
    long long sum = 0;
    const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        sum += cur->data->totalRevenue();
        cur = cur->next;
    }
    return sum;
}

// ==================== DOC / GHI FILE ====================

LoadSummary TripList::loadAllFromFiles(const std::string& tripsPath,
                                       const std::string& ticketsPath,
                                       const std::string& waitlistPath) {
    LoadSummary sum;
    clearAll();
    DynamicArray<std::string> parts;

    // 1. trips.txt: tripId|route|DD/MM/YYYY HH:MM|licensePlate|totalSeats|price
    {
        std::ifstream f(tripsPath);
        if (f.is_open()) {
            sum.tripsFileFound = true;
            std::string line;
            while (std::getline(f, line)) {
                Helper::stripCR(line);
                if (line.empty() || line[0] == '#') continue;
                Helper::splitString(line, '|', parts);
                if (parts.count != 6) { ++sum.skippedLines; continue; }
                DateTime dt;
                int seats = 0;
                long long price = 0;
                if (!DateTime::parseDateTime(parts[2], dt) ||
                    !Validator::parseInt(parts[4], seats) ||
                    !Validator::parseLongLong(parts[5], price)) {
                    ++sum.skippedLines;
                    continue;
                }
                if (addTrip(parts[0], parts[1], dt, parts[3], seats, price).success) ++sum.tripsLoaded;
                else ++sum.skippedLines;
            }
        }
    }

    // 2. tickets.txt: ticketId|tripId|passengerName|phone|seatNo|price
    {
        std::ifstream f(ticketsPath);
        if (f.is_open()) {
            std::string line;
            while (std::getline(f, line)) {
                Helper::stripCR(line);
                if (line.empty() || line[0] == '#') continue;
                Helper::splitString(line, '|', parts);
                if (parts.count != 6) { ++sum.skippedLines; continue; }
                int seatNo = 0;
                long long price = 0;
                if (!Validator::parseInt(parts[4], seatNo) ||
                    !Validator::parseLongLong(parts[5], price)) {
                    ++sum.skippedLines;
                    continue;
                }
                if (loadTicket(parts[0], parts[1], parts[2], parts[3], seatNo, price).success) ++sum.ticketsLoaded;
                else ++sum.skippedLines;
            }
        }
    }

    // 3. waitlist.txt: requestId|tripId|passengerName|phone|DD/MM/YYYY HH:MM
    {
        std::ifstream f(waitlistPath);
        if (f.is_open()) {
            std::string line;
            while (std::getline(f, line)) {
                Helper::stripCR(line);
                if (line.empty() || line[0] == '#') continue;
                Helper::splitString(line, '|', parts);
                if (parts.count != 5) { ++sum.skippedLines; continue; }
                DateTime created;
                if (!DateTime::parseDateTime(parts[4], created)) {
                    ++sum.skippedLines;
                    continue;
                }
                if (loadWaitRequest(parts[0], parts[1], parts[2], parts[3], created).success) ++sum.waitlistLoaded;
                else ++sum.skippedLines;
            }
        }
    }

    return sum;
}

bool TripList::saveSeatsSnapshot(const std::string& seatsPath) const {
    std::ofstream f(seatsPath);
    if (!f.is_open()) return false;
    const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
    while (cur) {
        const SeatMap& m = cur->data->seatMap;
        f << m.tripId << "|" << m.totalSeats << "|";
        bool first = true;
        for (int s = 1; s <= m.totalSeats; ++s) {
            if (m.booked[s]) {
                if (!first) f << ",";
                f << s;
                first = false;
            }
        }
        f << "\n";
        cur = cur->next;
    }
    return f.good();
}

bool TripList::saveAllToFiles(const std::string& tripsPath,
                              const std::string& ticketsPath,
                              const std::string& waitlistPath,
                              const std::string& seatsPath) const {
    bool ok = true;
    {
        std::ofstream f(tripsPath);
        if (!f.is_open()) ok = false;
        else {
            f << "# tripId|route|DD/MM/YYYY HH:MM|licensePlate|totalSeats|price\n";
            const DoublyLinkedList<Trip*>::Node* cur = trips_.head();
            while (cur) {
                const Trip* t = cur->data;
                f << t->tripId << "|" << t->route << "|"
                  << t->departure.toDateTimeString() << "|"
                  << t->licensePlate << "|" << t->totalSeats << "|"
                  << t->price << "\n";
                cur = cur->next;
            }
            if (!f.good()) ok = false;
        }
    }
    {
        std::ofstream f(ticketsPath);
        if (!f.is_open()) ok = false;
        else {
            f << "# ticketId|tripId|passengerName|phone|seatNo|price\n";
            const DoublyLinkedList<Trip*>::Node* tNode = trips_.head();
            while (tNode) {
                const SinglyLinkedList<Ticket>::Node* kNode = tNode->data->tickets.head();
                while (kNode) {
                    f << kNode->data.toFileString() << "\n";
                    kNode = kNode->next;
                }
                tNode = tNode->next;
            }
            if (!f.good()) ok = false;
        }
    }
    {
        std::ofstream f(waitlistPath);
        if (!f.is_open()) ok = false;
        else {
            f << "# requestId|tripId|passengerName|phone|DD/MM/YYYY HH:MM\n";
            const DoublyLinkedList<Trip*>::Node* tNode = trips_.head();
            while (tNode) {
                const Queue<WaitRequest>::Node* wNode = tNode->data->waitQueue.head();
                while (wNode) {
                    const WaitRequest& w = wNode->data;
                    f << w.requestId << "|" << w.tripId << "|"
                      << w.passengerName << "|" << w.phone << "|"
                      << w.createdAt.toDateTimeString() << "\n";
                    wNode = wNode->next;
                }
                tNode = tNode->next;
            }
            if (!f.good()) ok = false;
        }
    }
    if (!saveSeatsSnapshot(seatsPath)) ok = false;
    return ok;
}

// ==================== DU LIEU MAU (>= 30 BAN GHI) ====================

static std::string padNum(int v, int width) {
    std::string s = std::to_string(v);
    while (static_cast<int>(s.size()) < width) s = "0" + s;
    return s;
}

void TripList::populateSampleData(UserList& users) {
    clearAll();
    users.clear();

    static const char* names[] = {
        "Nguyen Van An", "Tran Thi Bich", "Le Hoang Cuong", "Pham Minh Dung",
        "Hoang Thi Em", "Vu Duc Giang", "Dang Thu Ha", "Bui Quang Huy",
        "Do Ngoc Khanh", "Ngo Tuan Kiet", "Duong Thi Lan", "Ly Thanh Long",
        "Truong Gia Minh", "Nguyen Thi Nga", "Tran Quoc Nghia", "Le Kim Oanh",
        "Pham Tuan Phong", "Hoang Mai Phuong", "Vu Van Quan", "Dang Nhu Quynh",
        "Bui Duc Son", "Do Thi Tam", "Ngo Van Thai", "Duong Minh Thao",
        "Ly Hong Thinh", "Truong Thi Trang", "Nguyen Huu Trung", "Tran Minh Tuan",
        "Le Thi Uyen", "Pham Van Viet", "Hoang Thi Xuan", "Vu Thanh Yen",
        "Nguyen The Anh", "Phan Van Khai", "Vo Thi Mai"
    };
    static const char* phones[] = {
        "0901234501", "0901234502", "0901234503", "0901234504", "0901234505",
        "0912345606", "0912345607", "0912345608", "0912345609", "0912345610",
        "0933456711", "0933456712", "0933456713", "0933456714", "0933456715",
        "0944567816", "0944567817", "0944567818", "0944567819", "0944567820",
        "0965678921", "0965678922", "0965678923", "0965678924", "0965678925",
        "0976789026", "0976789027", "0976789028", "0976789029", "0976789030",
        "0987890131", "0987890132", "0832423420", "0359876534", "0388765435"
    };
    const int numUsers = 35;
    for (int i = 0; i < numUsers; ++i) {
        users.add(User("U_" + padNum(i + 1, 4), names[i], phones[i]));
    }

    struct RouteDef {
        const char* route;
        const char* prefix;
        int seats;
        long long price;
        const char* plate;
    };
    static const RouteDef routes[] = {
        {"TP.HCM - Da Lat",    "DL", 40, 280000, "51B-123.45"},
        {"TP.HCM - Can Tho",   "CT", 40, 170000, "51B-234.56"},
        {"TP.HCM - Nha Trang", "NT", 45, 320000, "51B-345.67"},
        {"TP.HCM - Vung Tau",  "VT", 45, 160000, "51B-456.78"},
        {"Ha Noi - Hai Phong", "HP", 40, 130000, "29B-567.89"},
        {"Ha Noi - Sa Pa",     "SP", 45, 360000, "29B-678.90"},
        {"Da Nang - Hue",      "DH", 40, 150000, "43B-789.01"},
        {"Ha Noi - Ninh Binh", "NB", 40, 120000, "29B-890.12"}
    };
    const int hours[] = {6, 9, 13, 18};

    std::string tripIds[32];
    int seq = 1;
    for (int day = 20; day <= 23; ++day) {
        for (int r = 0; r < 8; ++r) {
            std::string tid = std::string(routes[r].prefix) + padNum(seq, 2);
            DateTime dep{2026, 12, day, hours[(r + day) % 4], (r % 2 == 0) ? 0 : 30};
            addTrip(tid, routes[r].route, dep, routes[r].plate, routes[r].seats, routes[r].price);
            tripIds[seq - 1] = tid;
            ++seq;
        }
    }

    std::srand(20261219);
    int tkSeq = 1;
    for (int ti = 0; ti < 32; ++ti) {
        Trip* trip = findById(tripIds[ti]);
        if (!trip) continue;
        bool makeFull = (ti == 0 || ti == 3); // DL01 & VT04 day 100% de demo hang doi cho
        if (makeFull) {
            for (int s = 1; s <= trip->totalSeats; ++s) {
                int u = (ti * 7 + s) % numUsers;
                loadTicket("VE" + padNum(tkSeq++, 4), trip->tripId, names[u], phones[u], s, trip->price);
            }
        } else {
            int target = 6 + (std::rand() % 18);
            int placed = 0;
            int tries = 0;
            while (placed < target && tries < 200) {
                ++tries;
                int s = 1 + (std::rand() % trip->totalSeats);
                if (trip->seatMap.booked[s]) continue;
                int u = (ti * 5 + placed + std::rand()) % numUsers;
                loadTicket("VE" + padNum(tkSeq++, 4), trip->tripId, names[u], phones[u], s, trip->price);
                ++placed;
            }
        }
    }

    loadWaitRequest("WC0001", tripIds[0], "Hoang Thi Xuan", "0987890131", DateTime{2026, 12, 19, 8, 15});
    loadWaitRequest("WC0002", tripIds[0], "Vu Thanh Yen",   "0987890132", DateTime{2026, 12, 19, 8, 40});
    loadWaitRequest("WC0003", tripIds[0], "Phan Van Khai",  "0359876534", DateTime{2026, 12, 19, 9, 10});
    loadWaitRequest("WC0004", tripIds[3], "Nguyen The Anh", "0832423420", DateTime{2026, 12, 19, 9, 25});
    loadWaitRequest("WC0005", tripIds[3], "Vo Thi Mai",     "0388765435", DateTime{2026, 12, 19, 10, 5});
}
