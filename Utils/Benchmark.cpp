#include "Benchmark.h"
#include "../Trip/TripList.h"
#include <chrono>
#include <cstdlib>
#include <fstream>
using namespace std;
static string genBenchPhone(int seed) {
    static const char* prefixes[] = {"090", "091", "093", "094", "096", "097", "098", "035", "038", "083"};
    string p = prefixes[seed % 10];
    int tail = static_cast<int>((static_cast<unsigned long long>(seed) * 1103515245ULL + 12345ULL) & 0x7FFFFFFFULL);
    string digits = to_string(tail % 10000000);
    while (digits.size() < 7) digits = "0" + digits;
    return p + digits;
}

BenchmarkResult Benchmark::run(int numTickets,
                               int numQueries,
                               const string& outputFilePath) {
    using Clock = chrono::high_resolution_clock;
    auto ms = [](Clock::time_point a, Clock::time_point b) -> double {
        return chrono::duration<double, milli>(b - a).count();
    };

    BenchmarkResult res;
    if (numTickets < 1000) numTickets = 1000;
    if (numQueries < 100) numQueries = 100;

    static const char* routes[] = {
        "TP.HCM - Da Lat", "TP.HCM - Can Tho", "TP.HCM - Nha Trang", "TP.HCM - Vung Tau",
        "Ha Noi - Hai Phong", "Ha Noi - Sa Pa", "Da Nang - Hue", "Ha Noi - Ninh Binh"
    };
    const int numTrips = (numTickets + 39) / 40;
    res.numTrips = numTrips;
    res.numTickets = numTickets;
    res.numQueries = numQueries;

    int poolSize = numTickets / 3;
    if (poolSize < 100) poolSize = 100;
    DynamicArray<string> phonePool;
    phonePool.reserve(poolSize);
    for (int i = 0; i < poolSize; ++i) phonePool.add(genBenchPhone(i + 1));

    DoublyLinkedList<Trip*> tripList;
    HashTable<TicketIndexEntry> phoneHash(67);
    DynamicArray<TicketIndexEntry> flatTickets;
    flatTickets.reserve(numTickets);

    srand(42);

    // 1. Chen chuyen vao DSLK kep sap theo thoi gian
    auto t0 = Clock::now();
    for (int i = 0; i < numTrips; ++i) {
        DateTime dt{2026, 12, 1 + (i % 30), (i * 3) % 24, (i % 2) * 30};
        Trip* t = new Trip("BM" + to_string(i + 1), routes[i % 8], dt,
                           "51B-999.99", 40, 180000LL + (i % 8) * 35000LL);
        tripList.insertSorted(t, [](Trip* const& a, Trip* const& b) {
            if (a->departure.toKey() != b->departure.toKey()) {
                return a->departure.toKey() < b->departure.toKey();
            }
            return a->tripId < b->tripId;
        });
    }
    auto t1 = Clock::now();
    res.tripInsertMs = ms(t0, t1);

    ofstream out;
    bool writeFile = !outputFilePath.empty();
    if (writeFile) {
        out.open(outputFilePath);
        if (out.is_open()) out << "# ticketId|tripId|passengerName|phone|seatNo|price\n";
        else writeFile = false;
    }

    // 2. Xay dung bang bam + DSLK ve
    DoublyLinkedList<Trip*>::Node* tNode = tripList.head();
    int seat = 1;
    int created = 0;
    auto t2 = Clock::now();
    while (created < numTickets && tNode) {
        Trip* trip = tNode->data;
        if (seat > 40) {
            seat = 1;
            tNode = tNode->next;
            continue;
        }
        string tkId = "BT" + to_string(created + 1);
        const string& phone = phonePool[rand() % poolSize];
        string name = "Khach Hang " + to_string(created + 1);
        trip->seatMap.booked[seat] = true;
        trip->tickets.pushBack(Ticket(tkId, trip->tripId, name, phone, seat, trip->price));

        TicketIndexEntry e;
        e.ticketId = tkId;
        e.tripId = trip->tripId;
        e.route = trip->route;
        e.departure = trip->departure;
        e.passengerName = name;
        e.phone = phone;
        e.seatNo = seat;
        e.price = trip->price;
        e.tripPtr = trip;
        phoneHash.insert(phone, e);
        flatTickets.add(e);

        if (writeFile) {
            out << tkId << "|" << trip->tripId << "|" << name << "|"
                << phone << "|" << seat << "|" << trip->price << "\n";
        }
        ++seat;
        ++created;
    }
    auto t3 = Clock::now();
    res.hashBuildMs = ms(t2, t3);
    if (writeFile) out.close();

    res.hashBuckets = phoneHash.bucketCount();
    res.hashLoadFactor = phoneHash.loadFactor();
    res.hashMaxChain = phoneHash.maxChainLength();

    DynamicArray<string> queries;
    queries.reserve(numQueries);
    for (int i = 0; i < numQueries; ++i) {
        if (i % 5 == 0) queries.add("09999" + to_string(10000 + i));
        else queries.add(phonePool[rand() % poolSize]);
    }

    DynamicArray<TicketIndexEntry> found;

    // 3. Tra cuu bang Bang bam O(1) trung binh
    auto t4 = Clock::now();
    for (int i = 0; i < numQueries; ++i) {
        found.clear();
        res.hashMatches += phoneHash.getAll(queries[i], found);
    }
    auto t5 = Clock::now();
    res.hashLookupMs = ms(t4, t5);

    // 4. Tra cuu tuyen tinh O(N)
    auto t6 = Clock::now();
    for (int i = 0; i < numQueries; ++i) {
        found.clear();
        const string& q = queries[i];
        for (int j = 0; j < flatTickets.count; ++j) {
            if (flatTickets[j].phone == q) {
                found.add(flatTickets[j]);
                ++res.linearMatches;
            }
        }
    }
    auto t7 = Clock::now();
    res.linearLookupMs = ms(t6, t7);

    // 5. Tim theo tuyen & ngay (200 lan duyet DSLK kep)
    auto t8 = Clock::now();
    int hits = 0;
    for (int i = 0; i < 200; ++i) {
        string target = routes[i % 8];
        int day = (i % 30) + 1;
        const DoublyLinkedList<Trip*>::Node* cur = tripList.head();
        while (cur) {
            if (cur->data->route == target && cur->data->departure.day == day) ++hits;
            cur = cur->next;
        }
    }
    auto t9 = Clock::now();
    res.routeSearchMs = ms(t8, t9);
    (void)hits;

    DoublyLinkedList<Trip*>::Node* cur = tripList.head();
    while (cur) {
        delete cur->data;
        cur = cur->next;
    }
    tripList.clear();

    return res;
}
