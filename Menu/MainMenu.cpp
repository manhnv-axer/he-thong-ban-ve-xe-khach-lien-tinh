#include <iostream>
#include "MainMenu.h"
#include "ConsoleIO.h"
#include "UserMenu.h"
#include "TripMenu.h"
#include "TicketMenu.h"
#include "SeatMenu.h"
#include "StatsMenu.h"
#include "../User/UserList.h"
#include "../Trip/TripList.h"
#include "../Seat/SeatList.h"
#include "../Utils/Helper.h"
using namespace std;
void runMainMenu() {
    Helper::seedRandom();

    UserList userList;
    TripList tripList;
    SeatMapList seatList;

    loadUsersFromFile(userList);
    LoadSummary sum = tripList.loadAllFromFiles();
    if (!sum.tripsFileFound || tripList.tripCount() == 0) {
        cout << "[i] Chua co du lieu chuyen xe. Dang khoi tao du lieu mau (>= 30 ban ghi)...\n";
        tripList.populateSampleData(userList);
        saveUsersToFile(userList);
        tripList.saveAllToFiles();
    } else {
        cout << "[OK] Da nap: " << userList.count << " khach, "
                  << sum.tripsLoaded << " chuyen, "
                  << sum.ticketsLoaded << " ve, "
                  << sum.waitlistLoaded << " khach cho";
        if (sum.skippedLines > 0) cout << " (bo qua " << sum.skippedLines << " dong loi)";
        cout << ".\n";
    }
    loadSeatMapsFromFile(seatList);

    while (true) {
        cout << "\n================ HE THONG BAN VE XE KHACH ================\n";
        cout << "  " << tripList.tripCount() << " chuyen | "
                  << tripList.totalTicketCount() << " ve | "
                  << tripList.totalWaitingCount() << " khach cho | "
                  << userList.count << " khach hang\n";
        cout << "----------------------------------------------------------\n";
        cout << "1. Quan ly Khach hang\n";
        cout << "2. Quan ly Chuyen xe & So do ghe (DSLK kep + Goi y k ghe)\n";
        cout << "3. Dat ve, Huy ve, Hang doi cho & Tra cuu SDT (HashTable)\n";
        cout << "4. Quan ly So do ghe doc lap (SeatMenu)\n";
        cout << "5. Thong ke Doanh thu, Lap day & Benchmark (>= 10^4)\n";
        cout << "6. Khoi phuc bo du lieu mau (>= 30 ban ghi)\n";
        cout << "0. Luu du lieu, giai phong bo nho va thoat\n";
        cout << "==========================================================\n";

        int choice = -1;
        if (!ConsoleIO::readInt("Nhap lua chon: ", choice)) continue;

        if (choice == 0) {
            saveUsersToFile(userList);
            tripList.saveAllToFiles();
            tripList.clearAll();
            freeList(userList);
            freeSeatMapList(seatList);
            cout << "[OK] Da luu du lieu, giai phong toan bo bo nho dong va thoat!\n";
            return;
        }

        switch (choice) {
            case 1: runUserMenu(userList); break;
            case 2: runTripMenu(tripList); break;
            case 3: runTicketMenu(tripList, userList); break;
            case 4:
                seatList.clear();
                loadSeatMapsFromFile(seatList);
                runSeatMenu(seatList);
                break;
            case 5: runStatsMenu(tripList); break;
            case 6:
                if (ConsoleIO::readYesNo("Ghi de du lieu hien tai bang bo du lieu mau chuan?")) {
                    tripList.populateSampleData(userList);
                    saveUsersToFile(userList);
                    tripList.saveAllToFiles();
                    seatList.clear();
                    loadSeatMapsFromFile(seatList);
                    cout << "[OK] Da khoi phuc du lieu mau!\n";
                }
                break;
            default:
                cout << "[!] Vui long chon tu 0 den 6.\n";
        }
    }
}
