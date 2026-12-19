#include "TicketMenu.h"
#include "ConsoleIO.h"
#include "../User/UserList.h"
#include "../Utils/Helper.h"
#include <iomanip>
#include <iostream>
using namespace std;
static void printTripTickets(const Trip* trip) {
    cout << "\n--- VE DA BAN CHUYEN " << trip->tripId << " (" << trip->tickets.size() << " ve) ---\n";
    if (trip->tickets.empty()) {
        cout << "Chua co ve nao.\n";
        return;
    }
    cout << left
              << setw(12) << "Ma ve"
              << setw(10) << "Chuyen"
              << setw(24) << "Ho ten"
              << setw(14) << "SDT"
              << setw(6)  << "Ghe"
              << setw(14) << "Gia ve"
              << "\n";
    ConsoleIO::printDivider(80, '-');
    const SinglyLinkedList<Ticket>::Node* cur = trip->tickets.head();
    while (cur) {
        cur->data.hienThi();
        cur = cur->next;
    }
}

static void printTripWaitlist(const Trip* trip) {
    cout << "\n--- HANG DOI KHACH CHO CHUYEN " << trip->tripId
              << " (" << trip->waitQueue.size() << " khach) ---\n";
    if (trip->waitQueue.empty()) {
        cout << "Hang doi hien dang trong.\n";
        return;
    }
    cout << left
              << setw(5)  << "STT"
              << setw(12) << "Ma cho"
              << setw(24) << "Ho ten"
              << setw(14) << "SDT"
              << setw(18) << "Dang ky luc"
              << "\n";
    ConsoleIO::printDivider(73, '-');
    int idx = 1;
    const Queue<WaitRequest>::Node* cur = trip->waitQueue.head();
    while (cur) {
        const WaitRequest& w = cur->data;
        cout << left
                  << setw(5)  << idx++
                  << setw(12) << w.requestId
                  << setw(24) << w.passengerName
                  << setw(14) << w.phone
                  << setw(18) << w.createdAt.toDateTimeString()
                  << "\n";
        cur = cur->next;
    }
}

void runTicketMenu(TripList& tripList, UserList& userList) {
    while (true) {
        cout << "\n---------- DAT VE / HUY VE / HANG CHO (QUEUE) ----------\n";
        cout << "1. Dat ve (chon ghe; neu het ghe -> vao hang doi cho)\n";
        cout << "2. Huy ve theo ma ve (tu dong don khach dau hang doi)\n";
        cout << "3. Huy ve theo so ghe (tu dong don khach dau hang doi)\n";
        cout << "4. Tra cuu tat ca ve theo SDT (Bang bam O(1) TB)\n";
        cout << "5. Xem danh sach ve da ban cua mot chuyen\n";
        cout << "6. Xem hang doi khach cho cua mot chuyen\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "--------------------------------------------------------\n";

        int choice = -1;
        if (!ConsoleIO::readInt("Nhap lua chon: ", choice)) continue;
        if (choice == 0) return;

        switch (choice) {
            case 1: {
                string tripId = ConsoleIO::readLine("Nhap ma chuyen (VD: DL01 hoac CT02): ");
                Trip* t = tripList.findById(tripId);
                if (!t) {
                    cout << "[LOI] Khong tim thay chuyen xe: " << tripId << "\n";
                    break;
                }
                string header = "Chuyen " + t->tripId + " | " + t->route + " | " + t->departure.toDateTimeString();
                printSeatMap(t->seatMap, header);

                if (isTripFull(t->seatMap)) {
                    cout << "[!] Chuyen " << t->tripId << " da HET GHE (hang cho: "
                              << t->waitQueue.size() << " nguoi).\n";
                    if (!ConsoleIO::readYesNo("Dang ky vao hang doi cho?")) break;
                    string name = ConsoleIO::readLine("Nhap ho ten hanh khach: ");
                    string phone = ConsoleIO::readLine("Nhap so dien thoai: ");
                    BookResult r = tripList.enqueueWaiter(t->tripId, name, phone, &userList);
                    cout << (r.success ? "[OK] " : "[LOI] ") << r.message << "\n";
                    if (r.success) {
                        tripList.saveAllToFiles();
                        saveUsersToFile(userList);
                    }
                    break;
                }

                printEmptySeats(t->seatMap);
                int seatNo = 0;
                if (!ConsoleIO::readIntInRange("Chon so ghe: ", 1, t->totalSeats, seatNo)) break;
                if (isSeatBooked(t->seatMap, seatNo)) {
                    cout << "[LOI] Ghe " << seatNo << " da co nguoi dat!\n";
                    break;
                }
                string name = ConsoleIO::readLine("Nhap ho ten hanh khach: ");
                string phone = ConsoleIO::readLine("Nhap so dien thoai: ");
                BookResult r = tripList.bookTicket(t->tripId, name, phone, seatNo, true, &userList);
                cout << (r.success ? "[OK] " : "[LOI] ") << r.message << "\n";
                if (r.success) {
                    printSeatMap(t->seatMap, header, r.assignedSeat, 1);
                    tripList.saveAllToFiles();
                    saveUsersToFile(userList);
                }
                break;
            }
            case 2: {
                string tripId = ConsoleIO::readLine("Nhap ma chuyen: ");
                Trip* t = tripList.findById(tripId);
                if (!t) {
                    cout << "[LOI] Khong tim thay chuyen xe: " << tripId << "\n";
                    break;
                }
                string tkId = ConsoleIO::readLine("Nhap ma ve can huy: ");
                CancelResult r = tripList.cancelTicketById(t->tripId, tkId);
                cout << (r.success ? "[OK] " : "[LOI] ") << r.message << "\n";
                if (r.success) {
                    printSeatMap(t->seatMap, "Chuyen " + t->tripId + " sau khi huy ve", r.freedSeat, 1);
                    tripList.saveAllToFiles();
                }
                break;
            }
            case 3: {
                string tripId = ConsoleIO::readLine("Nhap ma chuyen: ");
                Trip* t = tripList.findById(tripId);
                if (!t) {
                    cout << "[LOI] Khong tim thay chuyen xe: " << tripId << "\n";
                    break;
                }
                int seatNo = 0;
                if (!ConsoleIO::readIntInRange("Nhap so ghe can huy: ", 1, t->totalSeats, seatNo)) break;
                CancelResult r = tripList.cancelTicketBySeat(t->tripId, seatNo);
                cout << (r.success ? "[OK] " : "[LOI] ") << r.message << "\n";
                if (r.success) {
                    printSeatMap(t->seatMap, "Chuyen " + t->tripId + " sau khi huy ghe", r.freedSeat, 1);
                    tripList.saveAllToFiles();
                }
                break;
            }
            case 4: {
                string phone = ConsoleIO::readLine("Nhap so dien thoai can tra cuu: ");
                DynamicArray<TicketIndexEntry> found;
                int cnt = tripList.lookupByPhoneHash(phone, found);
                cout << "\n--- VE CUA SDT " << phone << " (" << cnt << " ve - O(1) TB) ---\n";
                if (cnt == 0) {
                    cout << "Khong tim thay ve nao.\n";
                } else {
                    cout << left
                              << setw(10) << "Ma ve"
                              << setw(8)  << "Chuyen"
                              << setw(21) << "Tuyen duong"
                              << setw(18) << "Khoi hanh"
                              << setw(22) << "Ho ten"
                              << setw(5)  << "Ghe"
                              << setw(14) << "Gia ve"
                              << "\n";
                    ConsoleIO::printDivider(98, '-');
                    for (int i = 0; i < found.count; ++i) {
                        const TicketIndexEntry& e = found[i];
                        cout << left
                                  << setw(10) << e.ticketId
                                  << setw(8)  << e.tripId
                                  << setw(21) << e.route
                                  << setw(18) << e.departure.toDateTimeString()
                                  << setw(22) << e.passengerName
                                  << setw(5)  << e.seatNo
                                  << setw(14) << Helper::formatCurrency(e.price)
                                  << "\n";
                    }
                }
                break;
            }
            case 5: {
                string tripId = ConsoleIO::readLine("Nhap ma chuyen: ");
                Trip* t = tripList.findById(tripId);
                if (!t) cout << "[LOI] Khong tim thay chuyen xe: " << tripId << "\n";
                else printTripTickets(t);
                break;
            }
            case 6: {
                string tripId = ConsoleIO::readLine("Nhap ma chuyen: ");
                Trip* t = tripList.findById(tripId);
                if (!t) cout << "[LOI] Khong tim thay chuyen xe: " << tripId << "\n";
                else printTripWaitlist(t);
                break;
            }
            default:
                cout << "[!] Lua chon khong hop le (0-6).\n";
        }
    }
}
