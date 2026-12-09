#include "TripList.h"
#include "Helper.h"

// Tim chuyen theo ID
int findTripById(const TripList& list, string id) {
    for (int i = 0; i < list.data.size(); i++) {
        if (list.data[i].tripId == id) {
            return i;
        }
    }

    return -1;
}

// Them chuyen
void addTrip(TripList& list) {
    string route, date, tripId;

    cout << "\n===== THEM CHUYEN =====\n";

    cout << "Nhap tuyen xe: ";
    getline(cin, route);

    cout << "Nhap ngay di: ";
    getline(cin, date);

    do {
        tripId = Helper::UniqueId("T");
    } while (findTripById(list, tripId) != -1);

    Trip trip(tripId, route, date);

    list.data.push_back(trip);

    cout << "Them chuyen thanh cong!\n";
    cout << "TripId: " << tripId << endl;
}

// Huy chuyen
void removeTrip(TripList& list) {
    string id;

    cout << "\nNhap TripId can huy: ";
    getline(cin, id);

    int index = findTripById(list, id);

    if (index == -1) {
        cout << "Khong tim thay chuyen!\n";
        return;
    }

    list.data.erase(list.data.begin() + index);

    cout << "Huy chuyen thanh cong!\n";
}

// Hien thi danh sach chuyen
void printTrips(const TripList& list) {
    if (list.data.empty()) {
        cout << "Danh sach chuyen trong!\n";
        return;
    }

    cout << "\n========== DANH SACH CHUYEN ==========\n";

    for (int i = 0; i < list.data.size(); i++) {
        cout << i + 1 << ". "
             << list.data[i].tripId << " - "
             << list.data[i].route << " - "
             << list.data[i].date << endl;
    }
}

// Tim chuyen theo tuyen va ngay
void searchTrip(const TripList& list) {
    string route, date;
    bool found = false;

    cout << "\nNhap tuyen xe: ";
    getline(cin, route);

    cout << "Nhap ngay di: ";
    getline(cin, date);

    cout << "\n========== KET QUA TIM KIEM ==========\n";

    for (int i = 0; i < list.data.size(); i++) {
        if (list.data[i].route == route &&
            list.data[i].date == date) {

            cout << list.data[i].tripId << " - "
                 << list.data[i].route << " - "
                 << list.data[i].date << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "Khong tim thay chuyen!\n";
    }
}