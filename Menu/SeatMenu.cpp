#include <iostream>
#include <string>
#include <limits>
#include "SeatMenu.h"

using namespace std;

// Doc 1 so nguyen tu ban phim, xu ly nhap sai (giong cach UserMenu xu ly)
static bool readInt(int& value) {
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Vui long nhap so!\n";
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

// Nhap ma chuyen va tra ve vi tri trong danh sach (-1 neu khong co)
static int askTripIndex(const SeatMapList& seatList) {
    string tripId;
    cout << "Nhap ma chuyen: ";
    getline(cin, tripId);

    int idx = findSeatMapByTrip(seatList, tripId);
    if (idx == -1) {
        cout << "Khong tim thay so do ghe cua chuyen nay.\n";
    }
    return idx;
}

void runSeatMenu(SeatMapList& seatList) {
    int choice;

    while (true) {
        cout << "\n---------- QUAN LY SO DO GHE ----------\n";
        cout << "1. Xem danh sach chuyen co so do ghe\n";
        cout << "2. Tao so do ghe cho chuyen moi\n";
        cout << "3. Xem so do ghe cua mot chuyen\n";
        cout << "4. Dat ghe va xem so do moi\n";
        cout << "5. Huy ghe\n";
        cout << "6. Xem ghe trong\n";
        cout << "7. Mo rong 40 -> 45 ghe\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "---------------------------------------\n";
        cout << "Nhap lua chon: ";

        if (!readInt(choice)) continue;
        if (choice == 0) return;

        switch (choice) {
            case 1:
                cout << "\n--- DANH SACH CHUYEN (" << seatList.count << ") ---\n";
                printSeatMapList(seatList);
                break;

            case 2: {
                string tripId;
                int total;
                cout << "Nhap ma chuyen moi: ";
                getline(cin, tripId);
                cout << "Nhap so ghe (40 hoac 45): ";
                if (!readInt(total)) break;

                if (addSeatMap(seatList, tripId, total)) {
                    cout << "Tao so do ghe thanh cong!\n";
                }
                break;
            }

            case 3: {
                int idx = askTripIndex(seatList);
                if (idx != -1) printSeatMap(seatList.data[idx]);
                break;
            }

            case 4: {
                int idx = askTripIndex(seatList);
                if (idx == -1) break;

                int seatNo;
                cout << "Nhap so ghe muon dat (1-" << seatList.data[idx].totalSeats << "): ";
                if (!readInt(seatNo)) break;

                if (addSeatAndShow(seatList.data[idx], seatNo)) {
                    saveSeatMapsToFile(seatList);
                }
                break;
            }

            case 5: {
                int idx = askTripIndex(seatList);
                if (idx == -1) break;

                int seatNo;
                cout << "Nhap vi tri ghe can huy: ";
                if (!readInt(seatNo)) break;

                if (cancelSeat(seatList.data[idx], seatNo)) {
                    printSeatMap(seatList.data[idx]);
                    saveSeatMapsToFile(seatList);
                }
                break;
            }

            case 6: {
                int idx = askTripIndex(seatList);
                if (idx != -1) printEmptySeats(seatList.data[idx]);
                break;
            }

            case 7: {
                int idx = askTripIndex(seatList);
                if (idx == -1) break;

                if (expandSeatsTo45(seatList.data[idx])) {
                    saveSeatMapsToFile(seatList);
                }
                break;
            }

            default:
                cout << "Lua chon khong hop le!\n";
        }
    }
}
