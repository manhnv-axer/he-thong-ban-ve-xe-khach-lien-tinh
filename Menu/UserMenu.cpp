#include <iostream>
#include <string>
#include <limits>
#include "UserMenu.h"
using namespace std;

void runUserMenu(UserList& userList) {
    int choice;

    while (true) {
        cout << "\n---------- QUAN LY KHACH HANG ----------\n";
        cout << "1. Xem danh sach khach hang\n";
        cout << "2. Them khach hang moi\n";
        cout << "3. Tim khach hang theo So dien thoai\n";
        cout << "4. Tim khach hang theo Ma (ID)\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "----------------------------------------\n";
        cout << "Nhap lua chon: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Vui long nhap so!\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) return; // Thoat menu con, quay ve main

        switch (choice) {
            case 1:
                cout << "\n--- DANH SACH KHACH HANG (" << userList.count << ") ---\n";
                printUsers(userList);
                break;

            case 2: {
                string name, phone;
                cout << "Nhap ho ten: ";
                getline(cin, name);
                cout << "Nhap so dien thoai: ";
                getline(cin, phone);

                if (name.empty() || phone.empty()) {
                    cout << "Ten va SDT khong duoc de trong!\n";
                } else if (addUser(userList, User("", name, phone))) {
                    cout << "Them khach hang thanh cong!\n";
                }
                break;
            }

            case 3: {
                string phone;
                cout << "Nhap SDT can tim: ";
                getline(cin, phone);

                int idx = findUserByPhone(userList, phone);
                if (idx != -1) cout << "Tim thay: " << userList.data[idx];
                else cout << "Khong tim thay khach hang co SDT nay.\n";
                break;
            }

            case 4: {
                string id;
                cout << "Nhap Ma ID can tim (VD: U_...): ";
                getline(cin, id);

                int idx = findUserById(userList, id);
                if (idx != -1) cout << "Tim thay: " << userList.data[idx];
                else cout << "Khong tim thay ma khach hang nay.\n";
                break;
            }

            default:
                cout << "Lua chon khong hop le!\n";
        }
    }
}