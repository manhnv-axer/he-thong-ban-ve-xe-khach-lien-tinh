#include "StatsMenu.h"
#include "ConsoleIO.h"
#include "../Utils/Benchmark.h"
#include "../Utils/Helper.h"
#include <iomanip>
#include <iostream>
using namespace std;
void runStatsMenu(TripList& tripList) {
    while (true) {
        cout << "\n---------- THONG KE & BENCHMARK (>= 10^4) ----------\n";
        cout << "1. Thong ke doanh thu theo tuyen\n";
        cout << "2. Thong ke ti le lap day tung chuyen\n";
        cout << "3. Xem thong so bang bam (bucket, load factor, max chain)\n";
        cout << "4. [Benchmark] Sinh du lieu lon (>= 10,000) & do thoi gian\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "----------------------------------------------------\n";

        int choice = -1;
        if (!ConsoleIO::readInt("Nhap lua chon: ", choice)) continue;
        if (choice == 0) return;

        switch (choice) {
            case 1: {
                DynamicArray<RouteStat> stats;
                tripList.computeRevenueByRoute(stats);
                cout << "\n--- DOANH THU THEO TUYEN ---\n";
                if (stats.empty()) {
                    cout << "Chua co du lieu.\n";
                    break;
                }
                cout << left
                          << setw(22) << "Tuyen duong"
                          << setw(9)  << "Chuyen"
                          << setw(12) << "Da dat/Tong"
                          << setw(11) << "Lap day"
                          << setw(16) << "Doanh thu"
                          << "\n";
                ConsoleIO::printDivider(70, '-');
                long long total = 0;
                for (int i = 0; i < stats.count; ++i) {
                    const RouteStat& s = stats[i];
                    cout << left
                              << setw(22) << s.route
                              << setw(9)  << s.tripCount
                              << setw(12) << (to_string(s.bookedSeats) + "/" + to_string(s.totalSeats))
                              << setw(9)  << fixed << setprecision(1) << s.avgOccupancy()
                              << "% "
                              << Helper::formatCurrency(s.totalRevenue)
                              << "\n";
                    total += s.totalRevenue;
                }
                ConsoleIO::printDivider(70, '-');
                cout << "TONG DOANH THU: " << Helper::formatCurrency(total) << "\n";
                break;
            }
            case 2: {
                int mode = 0;
                cout << "Sap xep: [0] Gio khoi hanh  [1] Lap day giam dan  [2] Doanh thu giam dan\n";
                if (!ConsoleIO::readIntInRange("Chon (0-2): ", 0, 2, mode)) break;
                DynamicArray<TripStat> stats;
                tripList.computeOccupancyStats(stats, mode);
                cout << "\n--- TI LE LAP DAY TUNG CHUYEN (" << stats.count << ") ---\n";
                cout << left
                          << setw(8)  << "Ma"
                          << setw(21) << "Tuyen duong"
                          << setw(18) << "Khoi hanh"
                          << setw(10) << "Ghe"
                          << setw(10) << "Lap day"
                          << setw(6)  << "Cho"
                          << setw(16) << "Doanh thu"
                          << "\n";
                ConsoleIO::printDivider(89, '-');
                for (int i = 0; i < stats.count; ++i) {
                    const TripStat& s = stats[i];
                    cout << left
                              << setw(8)  << s.tripId
                              << setw(21) << s.route
                              << setw(18) << s.departure.toDateTimeString()
                              << setw(10) << (to_string(s.bookedSeats) + "/" + to_string(s.totalSeats))
                              << setw(8)  << fixed << setprecision(1) << s.occupancyRate
                              << "% "
                              << setw(6)  << s.waitingCount
                              << Helper::formatCurrency(s.revenue)
                              << "\n";
                }
                break;
            }
            case 3: {
                cout << "\n--- THONG SO BANG BAM (FNV-1a / SEPARATE CHAINING) ---\n";
                cout << "So ve dang chi muc:     " << tripList.hashEntries() << "\n";
                cout << "So bucket:              " << tripList.hashBuckets() << "\n";
                cout << "So bucket khong rong:   " << tripList.hashNonEmptyBuckets() << "\n";
                cout << fixed << setprecision(3)
                          << "He so tai (load factor):" << tripList.hashLoadFactor() << "\n";
                cout << "Max chain length:       " << tripList.hashMaxChain() << "\n";
                break;
            }
            case 4: {
                int n = 20000;
                if (!ConsoleIO::readIntInRange("Nhap so ban ghi ve (>= 10000): ", 10000, 100000, n)) break;
                int q = 2000;
                if (!ConsoleIO::readIntInRange("Nhap so truy van SDT (100-20000): ", 100, 20000, q)) break;
                bool saveLarge = ConsoleIO::readYesNo("Xuat du lieu lon ra Data/large_tickets.txt?");
                string path = saveLarge ? "Data/large_tickets.txt" : "";

                cout << "Dang chay benchmark...\n";
                BenchmarkResult r = Benchmark::run(n, q, path);
                cout << "\n================ KET QUA BENCHMARK ================\n";
                cout << "So chuyen / So ve / Truy van:   " << r.numTrips << " / " << r.numTickets << " / " << r.numQueries << "\n";
                cout << fixed << setprecision(3);
                cout << "Chen chuyen vao DSLK kep:       " << r.tripInsertMs << " ms\n";
                cout << "Xay dung bang bam theo SDT:     " << r.hashBuildMs << " ms\n";
                cout << "Tra cuu Bang bam O(1) TB:       " << r.hashLookupMs << " ms (khop " << r.hashMatches << " ve)\n";
                cout << "Tra cuu Tuyen tinh O(N):        " << r.linearLookupMs << " ms (khop " << r.linearMatches << " ve)\n";
                if (r.hashLookupMs > 0.0) {
                    cout << "Bang bam nhanh hon:             "
                              << setprecision(1) << (r.linearLookupMs / r.hashLookupMs) << "x\n";
                }
                cout << setprecision(3)
                          << "200 lan tim tuyen & ngay:       " << r.routeSearchMs << " ms\n";
                cout << "Hash: buckets=" << r.hashBuckets << ", load=" << r.hashLoadFactor
                          << ", maxChain=" << r.hashMaxChain << "\n";
                if (saveLarge) cout << "Da ghi tep: Data/large_tickets.txt\n";
                cout << "===================================================\n";
                break;
            }
            default:
                cout << "[!] Lua chon khong hop le (0-4).\n";
        }
    }
}
