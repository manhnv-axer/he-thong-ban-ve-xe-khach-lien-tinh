#include <iostream>
#include <limits>
#include "MainMenu.h"
#include "../User/UserList.h"
#include "../Menu/UserMenu.h"
#include "../Ticket/TicketList.h"
#include "../Menu/TicketMenu.h"
using namespace std;

void runMainMenu() {
    UserList userList;
    TicketList ticketList;

    // Tạo sẵn 2 khách mẫu trên RAM để vào test Xem & Tìm kiếm ngay
    loadUsersFromFile(userList);

    int choice;
    while (true) {
        cout << "\n================ HE THONG DAT VE ================\n";
        cout << "1. Quan ly Khach hang\n";
        cout << "2. Quan ly Chuyen\n";
        cout << "3. Quan ly Ve & Hang cho\n";
        cout << "0. Thoat\n";
        cout << "=================================================\n";
        cout << "Nhap lua chon: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Vui long nhap so!\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) {
            freeList(userList);
            cout << "Da giai phong bo nho va thoat!\n";
            break;
        }

        switch (choice) {
            case 1:
                runUserMenu(userList);
                break;
            case 2:
                cout << "Dang cho ghep module Trip...\n";
                break;
            case 3:
                runTicketMenu(ticketList);
                break;
            default:
                cout << "Vui long chon tu 0 den 3.\n";
        }
    }
}