#pragma once
#include <string>

using namespace std;

// Xe co 40 hoac 45 ghe
const int SEAT_40 = 40;
const int SEAT_45 = 45;
const int MAX_SEAT = 45;

// So do ghe cua MOT chuyen: mang trang thai ghe (danh so tu 1)
// booked[i] = true -> ghe i da dat, false -> ghe i con trong
struct SeatMap {
    string tripId;                       // Ma chuyen (khop voi Trip)
    int totalSeats = 0;
    bool booked[MAX_SEAT + 1] = {false};
};

// ---- Khoi tao & kiem tra ----
bool initSeatMap(SeatMap& m, const string& tripId, int total);   // total = 40 hoac 45
bool isValidSeat(const SeatMap& m, int seatNo);
bool isSeatBooked(const SeatMap& m, int seatNo);

// ---- Dat / huy ghe ----
bool bookSeat(SeatMap& m, int seatNo);
bool cancelSeat(SeatMap& m, int seatNo);

// ---- Thong ke / tim kiem ----
int  countBookedSeats(const SeatMap& m);
int  countEmptySeats(const SeatMap& m);
int  findFirstEmptySeat(const SeatMap& m);       // -1 neu het ghe
int  findConsecutiveEmptySeats(const SeatMap& m, int k, bool& outSameRow, bool allowLinearFallback = false);
double getOccupancyRate(const SeatMap& m);
bool isTripFull(const SeatMap& m);

// ---- Hien thi ----
void printSeatCell(const SeatMap& m, int seatNo);
void printSeatMap(const SeatMap& m, const string& header = "", int highlightStart = -1, int highlightCount = 0);
void printEmptySeats(const SeatMap& m);

// ---- Them ghe moi roi hien so do moi ----
bool addSeatAndShow(SeatMap& m, int seatNo, const string& header = "");
bool expandSeatsTo45(SeatMap& m, const string& header = "");
