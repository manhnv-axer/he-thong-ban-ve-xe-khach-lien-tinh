#include "TripMenu.h"
#include "ConsoleIO.h"
#include "../Utils/Helper.h"
#include <iostream>

void runTripMenu(TripList& tripList) {
    while (true) {
        std::cout << "\n-------------- QUAN LY CHUYEN XE (DSLK KEP) --------------\n";
        std::cout << "1. Danh sach chuyen (duyet xuoi: som -> muon)\n";
        std::cout << "2. Danh sach chuyen (duyet nguoc: muon -> som)\n";
        std::cout << "3. Them chuyen xe moi\n";
        std::cout << "4. Huy chuyen xe\n";
        std::cout << "5. Tim chuyen theo tuyen va ngay\n";
        std::cout << "6. Hien thi so do ghe cua mot chuyen\n";
        std::cout << "7. [Nang cao] Goi y chuyen gan nhat con du k ghe lien nhau\n";
        std::cout << "0. Quay lai menu chinh\n";
        std::cout << "----------------------------------------------------------\n";

        int choice = -1;
        if (!ConsoleIO::readInt("Nhap lua chon: ", choice)) continue;
        if (choice == 0) return;

        switch (choice) {
            case 1: {
                DynamicArray<Trip*> arr;
                tripList.collectForward(arr);
                std::cout << "\n--- CHUYEN XE XUOI (" << arr.count << " chuyen) ---\n";
                if (arr.empty()) std::cout << "Chua co chuyen xe nao.\n";
                else {
                    ConsoleIO::printTripHeader();
                    for (int i = 0; i < arr.count; ++i) ConsoleIO::printTripRow(arr[i], i + 1);
                    std::cout << "Ghi chu: '!' = chuyen da het ghe.\n";
                }
                break;
            }
            case 2: {
                DynamicArray<Trip*> arr;
                tripList.collectBackward(arr);
                std::cout << "\n--- CHUYEN XE NGUOC (" << arr.count << " chuyen) ---\n";
                if (arr.empty()) std::cout << "Chua co chuyen xe nao.\n";
                else {
                    ConsoleIO::printTripHeader();
                    for (int i = 0; i < arr.count; ++i) ConsoleIO::printTripRow(arr[i], i + 1);
                }
                break;
            }
            case 3: {
                std::string id = ConsoleIO::readLine("Nhap ma chuyen (VD: DL99): ");
                std::string route = ConsoleIO::readLine("Nhap tuyen duong (VD: TP.HCM - Da Lat): ");
                DateTime dep;
                if (!ConsoleIO::readDateTime("Nhap ngay gio khoi hanh (DD/MM/YYYY HH:MM): ", dep)) break;
                std::string plate = ConsoleIO::readLine("Nhap bien so xe (VD: 51B-123.45): ");
                int seats = 0;
                if (!ConsoleIO::readInt("Nhap so ghe (40 hoac 45): ", seats)) break;
                long long price = 0;
                if (!ConsoleIO::readLongLong("Nhap gia ve (VND): ", price)) break;

                OpResult r = tripList.addTrip(id, route, dep, plate, seats, price);
                std::cout << (r.success ? "[OK] " : "[LOI] ") << r.message << "\n";
                if (r.success) tripList.saveAllToFiles();
                break;
            }
            case 4: {
                std::string id = ConsoleIO::readLine("Nhap ma chuyen can huy: ");
                Trip* t = tripList.findById(id);
                if (!t) {
                    std::cout << "[LOI] Khong tim thay chuyen xe: " << id << "\n";
                    break;
                }
                std::cout << "Chuyen " << t->tripId << " (" << t->route << ", "
                          << t->departure.toDateTimeString() << ") co "
                          << t->bookedCount() << " ve & " << t->waitQueue.size() << " khach cho.\n";
                if (!ConsoleIO::readYesNo("Xac nhan huy chuyen?")) break;
                OpResult r = tripList.cancelTrip(id);
                std::cout << (r.success ? "[OK] " : "[LOI] ") << r.message << "\n";
                if (r.success) tripList.saveAllToFiles();
                break;
            }
            case 5: {
                std::string route = ConsoleIO::readLine("Nhap tuyen duong (bo trong = tat ca): ");
                bool byDate = ConsoleIO::readYesNo("Loc theo ngay cu the?");
                DateTime d;
                if (byDate && !ConsoleIO::readDate("Nhap ngay (DD/MM/YYYY): ", d)) break;
                DynamicArray<Trip*> arr;
                tripList.searchByRouteAndDate(route, byDate, d, arr);
                std::cout << "\n--- KET QUA TIM KIEM (" << arr.count << " chuyen) ---\n";
                if (arr.empty()) std::cout << "Khong tim thay chuyen phu hop.\n";
                else {
                    ConsoleIO::printTripHeader();
                    for (int i = 0; i < arr.count; ++i) ConsoleIO::printTripRow(arr[i], i + 1);
                }
                break;
            }
            case 6: {
                std::string id = ConsoleIO::readLine("Nhap ma chuyen: ");
                Trip* t = tripList.findById(id);
                if (!t) {
                    std::cout << "[LOI] Khong tim thay chuyen xe: " << id << "\n";
                    break;
                }
                std::string header = "Chuyen " + t->tripId + " | " + t->route + " | " +
                                     t->departure.toDateTimeString() + " | Cho: " + std::to_string(t->waitQueue.size());
                printSeatMap(t->seatMap, header);
                printEmptySeats(t->seatMap);
                break;
            }
            case 7: {
                std::string route = ConsoleIO::readLine("Nhap tuyen duong (VD: Da Lat): ");
                int k = 0;
                if (!ConsoleIO::readIntInRange("Nhap so ghe lien nhau k (1-5): ", 1, 5, k)) break;
                DateTime refTime{2026, 12, 1, 0, 0};
                if (ConsoleIO::readYesNo("Chon moc thoi gian bat dau (mac dinh 01/12/2026 00:00)?")) {
                    if (!ConsoleIO::readDateTime("Nhap thoi gian moc (DD/MM/YYYY HH:MM): ", refTime)) break;
                }
                bool fallback = ConsoleIO::readYesNo("Cho phep ghe sat nhau qua loi di neu khong con cung khoi?");
                TripSuggestion sug;
                if (!tripList.suggestNearestWithConsecutiveSeats(route, refTime, k, fallback, sug)) {
                    std::cout << "[!] Khong tim thay chuyen phu hop con du " << k << " ghe lien nhau.\n";
                    break;
                }
                std::cout << "\n[GOI Y] " << sug.trip->tripId << " | " << sug.trip->route
                          << " | " << sug.trip->departure.toDateTimeString()
                          << " | Gia: " << Helper::formatCurrency(sug.trip->price) << "\n";
                std::cout << "Ghe de xuat: ";
                for (int i = 0; i < k; ++i) {
                    if (i > 0) std::cout << ", ";
                    std::cout << (sug.startSeat + i);
                }
                std::cout << (sug.sameRow ? " (cung hang/khoi ghe)\n" : " (lien tiep chi so)\n");
                printSeatMap(sug.trip->seatMap,
                             "Chuyen " + sug.trip->tripId + " - Goi y " + std::to_string(k) + " ghe lien nhau",
                             sug.startSeat, k);
                break;
            }
            default:
                std::cout << "[!] Lua chon khong hop le (0-7).\n";
        }
    }
}
