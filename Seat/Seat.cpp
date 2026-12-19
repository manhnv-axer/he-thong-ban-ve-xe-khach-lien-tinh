#include <iostream>
#include "Seat.h"

using namespace std;

bool initSeatMap(SeatMap& m, const string& tripId, int total) {
    if (total != SEAT_40 && total != SEAT_45) {
        cout << "So ghe khong hop le (chi 40 hoac 45)!\n";
        return false;
    }
    m.tripId = tripId;
    m.totalSeats = total;
    for (int i = 0; i <= MAX_SEAT; ++i) {
        m.booked[i] = false;
    }
    return true;
}

bool isValidSeat(const SeatMap& m, int seatNo) {
    return seatNo >= 1 && seatNo <= m.totalSeats;
}

bool isSeatBooked(const SeatMap& m, int seatNo) {
    return isValidSeat(m, seatNo) && m.booked[seatNo];
}

// Dat ghe: false neu ghe khong hop le hoac da co nguoi dat
bool bookSeat(SeatMap& m, int seatNo) {
    if (!isValidSeat(m, seatNo)) {
        cout << "Ghe " << seatNo << " khong hop le!\n";
        return false;
    }
    if (m.booked[seatNo]) {
        cout << "Ghe " << seatNo << " da co nguoi dat!\n";
        return false;
    }
    m.booked[seatNo] = true;
    return true;
}

// Huy ghe: false neu ghe khong hop le hoac dang trong
bool cancelSeat(SeatMap& m, int seatNo) {
    if (!isValidSeat(m, seatNo)) {
        cout << "Ghe " << seatNo << " khong hop le!\n";
        return false;
    }
    if (!m.booked[seatNo]) {
        cout << "Ghe " << seatNo << " dang trong!\n";
        return false;
    }
    m.booked[seatNo] = false;
    return true;
}

int countBookedSeats(const SeatMap& m) {
    int c = 0;
    for (int i = 1; i <= m.totalSeats; ++i) {
        if (m.booked[i]) c++;
    }
    return c;
}

int countEmptySeats(const SeatMap& m) {
    return m.totalSeats - countBookedSeats(m);
}

// Tim ghe trong dau tien. Tra ve -1 neu het ghe
int findFirstEmptySeat(const SeatMap& m) {
    for (int i = 1; i <= m.totalSeats; ++i) {
        if (!m.booked[i]) return i;
    }
    return -1;
}

bool isTripFull(const SeatMap& m) {
    return findFirstEmptySeat(m) == -1;
}

double getOccupancyRate(const SeatMap& m) {
    if (m.totalSeats <= 0) return 0.0;
    return (static_cast<double>(countBookedSeats(m)) * 100.0) / static_cast<double>(m.totalSeats);
}

static bool rangeAllEmpty(const SeatMap& m, int start, int k) {
    if (start < 1 || start + k - 1 > m.totalSeats) return false;
    for (int i = 0; i < k; ++i) {
        if (m.booked[start + i]) return false;
    }
    return true;
}

// Tim k ghe lien nhau con trong. Uu tien cung khoi (k==2 khong cat loi di),
// sau do cung hang (k<=4, hoac k<=5 o hang cuoi xe 45 ghe), roi fallback lien tiep neu duoc phep.
int findConsecutiveEmptySeats(const SeatMap& m, int k, bool& outSameRow, bool allowLinearFallback) {
    outSameRow = false;
    if (k <= 0 || k > m.totalSeats) return -1;
    if (k == 1) {
        int s = findFirstEmptySeat(m);
        if (s != -1) outSameRow = true;
        return s;
    }
    if (k == 2) {
        for (int row = 0; row < 10; ++row) {
            int base = row * 4 + 1;
            if (rangeAllEmpty(m, base, 2)) { outSameRow = true; return base; }
            if (rangeAllEmpty(m, base + 2, 2)) { outSameRow = true; return base + 2; }
        }
        if (m.totalSeats == SEAT_45) {
            for (int s = 41; s <= 44; ++s) {
                if (rangeAllEmpty(m, s, 2)) { outSameRow = true; return s; }
            }
        }
        if (!allowLinearFallback) return -1;
    }
    if (k <= 4) {
        for (int row = 0; row < 10; ++row) {
            int rowStart = row * 4 + 1;
            int rowEnd = rowStart + 3;
            for (int s = rowStart; s + k - 1 <= rowEnd; ++s) {
                if (rangeAllEmpty(m, s, k)) { outSameRow = true; return s; }
            }
        }
    }
    if (m.totalSeats == SEAT_45 && k <= 5) {
        for (int s = 41; s + k - 1 <= 45; ++s) {
            if (rangeAllEmpty(m, s, k)) { outSameRow = true; return s; }
        }
    }
    if (allowLinearFallback) {
        for (int s = 1; s + k - 1 <= m.totalSeats; ++s) {
            if (rangeAllEmpty(m, s, k)) { outSameRow = false; return s; }
        }
    }
    return -1;
}

static void printSeatCellHL(const SeatMap& m, int seatNo, int hlStart, int hlCount) {
    bool hl = (hlStart != -1 && seatNo >= hlStart && seatNo < hlStart + hlCount);
    if (m.booked[seatNo]) {
        cout << "[XX]";
    } else if (hl) {
        cout << "*";
        if (seatNo < 10) cout << "0";
        cout << seatNo << "*";
    } else {
        cout << "[";
        if (seatNo < 10) cout << "0";
        cout << seatNo << "]";
    }
}

// In 1 o ghe: [05] = trong, [XX] = da dat
void printSeatCell(const SeatMap& m, int seatNo) {
    printSeatCellHL(m, seatNo, -1, 0);
}

// Hien thi so do ghe trong / da dat cua mot chuyen
void printSeatMap(const SeatMap& m, const string& header, int highlightStart, int highlightCount) {
    cout << "\n==================== SO DO GHE ====================\n";
    cout << (header.empty() ? "Chuyen: " + m.tripId : header) << "\n";
    cout << "Tong: " << m.totalSeats
         << " | Da dat: " << countBookedSeats(m)
         << " | Con trong: " << countEmptySeats(m) << "\n";
    cout << "Chu thich: [01] = ghe trong, [XX] = da dat";
    if (highlightStart != -1 && highlightCount > 0) cout << ", *01* = ghe goi y";
    cout << "\n\n              (Tai xe)\n";
    cout << "     -------------------------\n";

    // 10 hang dau, moi hang 4 ghe (2 trai - loi di - 2 phai)
    int seat = 1;
    for (int row = 0; row < 10; ++row) {
        cout << "     ";
        printSeatCellHL(m, seat,     highlightStart, highlightCount); cout << " ";
        printSeatCellHL(m, seat + 1, highlightStart, highlightCount); cout << "      ";
        printSeatCellHL(m, seat + 2, highlightStart, highlightCount); cout << " ";
        printSeatCellHL(m, seat + 3, highlightStart, highlightCount);
        cout << "\n";
        seat += 4;
    }

    // Xe 45 ghe: hang cuoi co 5 ghe lien nhau (41..45)
    if (m.totalSeats == SEAT_45) {
        cout << "     ";
        for (int i = 41; i <= 45; ++i) {
            printSeatCellHL(m, i, highlightStart, highlightCount);
            cout << " ";
        }
        cout << "\n";
    }
    cout << "     -------------------------\n";
}

// In danh sach cac ghe con trong
void printEmptySeats(const SeatMap& m) {
    cout << "Ghe con trong (" << countEmptySeats(m) << "): ";
    if (isTripFull(m)) {
        cout << "(het ghe)\n";
        return;
    }
    for (int i = 1; i <= m.totalSeats; ++i) {
        if (!m.booked[i]) cout << i << " ";
    }
    cout << "\n";
}

// Them ghe moi (dat ghe seatNo) roi hien so do ghe moi + danh sach ghe trong
bool addSeatAndShow(SeatMap& m, int seatNo, const string& header) {
    if (!bookSeat(m, seatNo)) {
        return false;
    }
    cout << "=> Them ghe " << seatNo << " thanh cong!\n";
    printSeatMap(m, header);
    printEmptySeats(m);
    return true;
}

// Mo rong xe 40 ghe -> 45 ghe (them ghe 41..45, deu trong), roi hien so do moi
bool expandSeatsTo45(SeatMap& m, const string& header) {
    if (m.totalSeats != SEAT_40) {
        cout << "Chi mo rong duoc xe 40 ghe len 45 ghe!\n";
        return false;
    }
    m.totalSeats = SEAT_45;
    for (int i = 41; i <= SEAT_45; ++i) {
        m.booked[i] = false;
    }
    cout << "=> Da them 5 ghe moi (41-45)!\n";
    printSeatMap(m, header);
    printEmptySeats(m);
    return true;
}
