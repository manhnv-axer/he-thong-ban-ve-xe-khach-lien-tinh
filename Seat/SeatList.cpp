#include <iostream>
#include <fstream>
#include "SeatList.h"

using namespace std;

int findSeatMapByTrip(const SeatMapList& list, const string& tripId) {
    for (int i = 0; i < list.count; ++i) {
        if (list.data[i].tripId == tripId) {
            return i;
        }
    }
    return -1;
}

bool addSeatMap(SeatMapList& list, const string& tripId, int total) {
    if (tripId.empty()) {
        cout << "Ma chuyen khong duoc de trong!\n";
        return false;
    }
    if (findSeatMapByTrip(list, tripId) != -1) {
        cout << "Chuyen " << tripId << " da co so do ghe!\n";
        return false;
    }

    SeatMap m;
    if (!initSeatMap(m, tripId, total)) {
        return false;
    }

    list.add(m);
    saveSeatMapsToFile(list, "Data/SeatMaps.txt");
    return true;
}

void printSeatMapList(const SeatMapList& list) {
    if (list.count == 0) {
        cout << "Chua co chuyen nao co so do ghe.\n";
        return;
    }
    for (int i = 0; i < list.count; ++i) {
        const SeatMap& m = list.data[i];
        cout << (i + 1) << ". " << m.tripId
             << " - " << m.totalSeats << " ghe"
             << " (da dat " << countBookedSeats(m)
             << ", trong " << countEmptySeats(m) << ")\n";
    }
}

void freeSeatMapList(SeatMapList& list) {
    list.freeMemory();
}

bool loadSeatMapsFromFile(SeatMapList& list, const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cout << "Chua tim thay file " << filePath << ", khoi tao danh sach so do ghe moi.\n";
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        // Tach: maChuyen | tongGhe | danhSachGhe
        size_t pos1 = line.find('|');
        size_t pos2 = (pos1 == string::npos) ? string::npos : line.find('|', pos1 + 1);
        if (pos1 == string::npos || pos2 == string::npos) continue;

        string tripId = line.substr(0, pos1);
        string totalStr = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string seatsStr = line.substr(pos2 + 1);

        int total = 0;
        for (size_t i = 0; i < totalStr.size(); ++i) {
            if (totalStr[i] >= '0' && totalStr[i] <= '9') total = total * 10 + (totalStr[i] - '0');
        }

        SeatMap m;
        if (!initSeatMap(m, tripId, total)) continue;

        // Doc cac so ghe cach nhau boi dau phay
        int cur = 0;
        bool hasNum = false;
        for (size_t i = 0; i <= seatsStr.size(); ++i) {
            if (i < seatsStr.size() && seatsStr[i] >= '0' && seatsStr[i] <= '9') {
                cur = cur * 10 + (seatsStr[i] - '0');
                hasNum = true;
            } else {
                if (hasNum && isValidSeat(m, cur)) m.booked[cur] = true;
                cur = 0;
                hasNum = false;
            }
        }

        list.add(m);
    }

    file.close();
    return true;
}

bool saveSeatMapsToFile(const SeatMapList& list, const string& filePath) {
    ofstream file(filePath);
    if (!file.is_open()) {
        cout << "Loi: Khong the mo file " << filePath << " de ghi! (Hay kiem tra thu muc Data da ton tai chua)\n";
        return false;
    }

    for (int i = 0; i < list.count; ++i) {
        const SeatMap& m = list.data[i];
        file << m.tripId << "|" << m.totalSeats << "|";
        bool first = true;
        for (int s = 1; s <= m.totalSeats; ++s) {
            if (m.booked[s]) {
                if (!first) file << ",";
                file << s;
                first = false;
            }
        }
        file << "\n";
    }

    file.close();
    return true;
}
