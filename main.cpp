#include <iostream>
#include <ctime>
#include "User.cpp"
#include "Helper.cpp"
#include "Seat.cpp"
// #include "DSKhachHang.cpp"

using namespace std;

int main() {
    srand(time(0));
    // Random id thì trong ds rồi truyền vào
    // getUser thì cũng trong ds rồi truyền vào
    User u1("U_Z432PW8PHJ","Nguyen thi thi", "0834444916");
    cout << u1 << endl;
    Helper h1;
    string id = h1.UniqueId();
    cout << id << endl;

    // ===== Menu demo phan Seat (Ban do ghe) =====
    SeatMap seats;
    initSeatMap(seats, SEAT_40);
    string header = "Chuyen: VT01 | Tuyen: Viet Tri - Ha Noi | 08:00";

    int choice;
    do {
        cout << "\n--- QUAN LY GHE ---\n"
             << "1. Xem so do ghe\n"
             << "2. Them ghe (dat ghe) va xem so do moi\n"
             << "3. Huy ghe\n"
             << "4. Xem ghe trong\n"
             << "5. Mo rong 40 -> 45 ghe\n"
             << "0. Thoat\n"
             << "Chon: ";
        if (!(cin >> choice)) break;
        switch (choice) {
            case 1: printSeatMap(seats, header); break;
            case 2: addSeatInteractive(seats, header); break;
            case 3: {
                int s;
                cout << "Nhap so ghe can huy: ";
                cin >> s;
                if (cancelSeat(seats, s)) printSeatMap(seats, header);
                break;
            }
            case 4: printEmptySeats(seats); break;
            case 5: expandSeatsTo45(seats, header); break;
        }
    } while (choice != 0);
    return 0;
}
