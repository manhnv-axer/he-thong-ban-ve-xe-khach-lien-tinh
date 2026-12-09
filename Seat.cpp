#ifndef SEAT_CPP
#define SEAT_CPP

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

using namespace std;

// Xe co 40 hoac 45 ghe
const int SEAT_40 = 40;
const int SEAT_45 = 45;
const int MAX_SEAT = 45;

// Ban do ghe cua MOT chuyen: mang trang thai ghe (danh so tu 1)
// booked[i] = true -> ghe i da dat, false -> ghe i con trong
// Dung mang tinh nen struct copy duoc, co the nhung truc tiep vao ChuyenXe / NodeChuyen
struct SeatMap {
    int totalSeats = 0;
    bool booked[MAX_SEAT + 1] = {false};
};

// Khoi tao ban do ghe (tat ca ghe trong). total phai la 40 hoac 45
bool initSeatMap(SeatMap& m, int total) {
    if (total != SEAT_40 && total != SEAT_45) {
        cout << "So ghe khong hop le (chi 40 hoac 45)!\n";
        return false;
    }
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

// Tim ghe trong dau tien (dung khi can xep ghe cho khach cho). Tra ve -1 neu het ghe
int findFirstEmptySeat(const SeatMap& m) {
    for (int i = 1; i <= m.totalSeats; ++i) {
        if (!m.booked[i]) return i;
    }
    return -1;
}

bool isTripFull(const SeatMap& m) {
    return findFirstEmptySeat(m) == -1;
}

// In 1 o ghe: [05] = trong, [XX] = da dat
void printSeatCell(const SeatMap& m, int seatNo) {
    if (m.booked[seatNo]) {
        cout << "[XX]";
    } else {
        cout << "[" << setw(2) << setfill('0') << seatNo << "]" << setfill(' ');
    }
}

// Hien thi so do ghe trong / da dat cua mot chuyen
// header: dong tieu de (vd: ma chuyen - tuyen - gio khoi hanh)
void printSeatMap(const SeatMap& m, const string& header = "") {
    cout << "\n==================== SO DO GHE ====================\n";
    if (!header.empty()) cout << header << "\n";
    cout << "Tong: " << m.totalSeats
         << " | Da dat: " << countBookedSeats(m)
         << " | Con trong: " << countEmptySeats(m) << "\n";
    cout << "Chu thich: [01] = ghe trong, [XX] = da dat\n\n";
    cout << "              (Tai xe)\n";
    cout << "     -------------------------\n";

    // 10 hang dau, moi hang 4 ghe (2 trai - loi di - 2 phai)
    int seat = 1;
    for (int row = 0; row < 10; ++row) {
        cout << "     ";
        printSeatCell(m, seat);     cout << " ";
        printSeatCell(m, seat + 1); cout << "     ";
        printSeatCell(m, seat + 2); cout << " ";
        printSeatCell(m, seat + 3);
        cout << "\n";
        seat += 4;
    }

    // Xe 45 ghe: hang cuoi co 5 ghe lien nhau (41..45)
    if (m.totalSeats == SEAT_45) {
        cout << "   ";
        for (int i = 41; i <= 45; ++i) {
            printSeatCell(m, i);
            cout << " ";
        }
        cout << "\n";
    }
    cout << "     -------------------------\n";
}

// Luu ban do ghe ra file (vd: data/seat_VT01.txt)
// Dinh dang: totalSeats soGheDaDat ghe1 ghe2 ...
bool saveSeatMap(const SeatMap& m, const string& path) {
    ofstream out(path);
    if (!out.is_open()) return false;
    out << m.totalSeats << " " << countBookedSeats(m);
    for (int i = 1; i <= m.totalSeats; ++i) {
        if (m.booked[i]) out << " " << i;
    }
    out << "\n";
    return true;
}

// Doc ban do ghe tu file (dinh dang nhu tren)
bool loadSeatMap(SeatMap& m, const string& path) {
    ifstream in(path);
    if (!in.is_open()) return false;
    int total, n;
    if (!(in >> total >> n)) return false;
    if (!initSeatMap(m, total)) return false;
    for (int i = 0; i < n; ++i) {
        int s;
        if (!(in >> s)) return false;
        if (isValidSeat(m, s)) m.booked[s] = true;
    }
    return true;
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
bool addSeatAndShow(SeatMap& m, int seatNo, const string& header = "") {
    if (!bookSeat(m, seatNo)) {
        return false;
    }
    cout << "=> Them ghe " << seatNo << " thanh cong!\n";
    printSeatMap(m, header);
    printEmptySeats(m);
    return true;
}

// Nhap ghe tu ban phim, them ghe, hien so do moi
bool addSeatInteractive(SeatMap& m, const string& header = "") {
    int seatNo;
    cout << "Nhap so ghe muon them (1-" << m.totalSeats << "): ";
    if (!(cin >> seatNo)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Du lieu nhap khong hop le!\n";
        return false;
    }
    return addSeatAndShow(m, seatNo, header);
}

// Mo rong xe 40 ghe -> 45 ghe (them 5 ghe moi 41..45, deu trong), roi hien so do moi
bool expandSeatsTo45(SeatMap& m, const string& header = "") {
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

#endif
