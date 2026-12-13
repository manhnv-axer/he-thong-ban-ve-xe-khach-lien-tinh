#include <iostream>
#include "Ticket/TicketList.h"

using namespace std;

int main() {
    TicketList quanLyVe;
    string currentUserID = "KH01"; // Lấy từ User sau khi đăng nhập thành công
    int choice;

    do {
        cout << "\n--- MENU DAT VE XE ---\n";
        cout << "1. Dat ve moi\n";
        cout << "2. Huy ve\n";
        cout << "3. Xem ve da dat\n";
        cout << "0. Thoat\n";
        cout << "Chon chuc nang: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                quanLyVe.datVe(currentUserID);
                break;
            case 2:
                quanLyVe.huyVe(currentUserID);
                break;
            case 3:
                quanLyVe.xemVeCuaToi(currentUserID);
                break;
            case 0:
                cout << "Tam biet!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);

    return 0;
}