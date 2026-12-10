#include <iostream>
#include <fstream>
#include "UserList.h"
#include "../Utils/Helper.h"
#include "../Algorithm/DynamicArray.h" // Đổi từ Helper.cpp sang Helper.h

using namespace std;

int findUserById(const UserList& list, const string& id) {
    for (int i = 0; i < list.count; ++i) {
        if (list.data[i].userId == id) {
            return i;
        }
    }
    return -1;
}

int findUserByPhone(const UserList& list, const string& phone) {
    for (int i = 0; i < list.count; ++i) {
        if (list.data[i].phone == phone) {
            return i;
        }
    }
    return -1;
}

bool addUser(UserList& list, const User& user) {
    if (findUserByPhone(list, user.phone) != -1) {
        cout << "So dien thoai da ton tai!\n";
        return false;
    }

    User newUser = user;

    // Tự động tạo ID duy nhất nếu là khách hàng mới
    if (newUser.userId.empty()) {
        string newId;
        do {
            newId = Helper::UniqueId("U");
        } while (findUserById(list, newId) != -1);

        newUser.userId = newId;
    }

    // Gọi hàm add của DynamicArray (tự động resize khi đầy)
    list.add(newUser);
    saveUsersToFile(list);
    return true;
}

void printUsers(const UserList& list) {
    if (list.count == 0) {
        cout << "Danh sach trong.\n";
        return;
    }
    for (int i = 0; i < list.count; ++i) {
        cout << (i + 1) << ". " << list.data[i];
    }
}

void freeList(UserList& list) {
    // Gọi hàm giải phóng của DynamicArray
    list.freeMemory();
}
bool loadUsersFromFile(UserList& list, const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cout << "Chua tim thay file " << filePath << ", khoi tao danh sach moi.\n";
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        // Xóa ký tự xuống dòng '\r' nếu file được tạo trên Windows
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Tách chuỗi theo 2 dấu '|'
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);

        if (pos1 != string::npos && pos2 != string::npos) {
            string id = line.substr(0, pos1);
            string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string phone = line.substr(pos2 + 1);
            list.add(User(id, name, phone));
        }
    }

    file.close();
    return true;
}

// Ghi toàn bộ danh sách User xuống file Data/User/users.txt
bool saveUsersToFile(const UserList& list, const string& filePath) {
    ofstream file(filePath);
    if (!file.is_open()) {
        cout << "Loi: Khong the mo file " << filePath << " de ghi! (Hay kiem tra thu muc Data/User da ton tai chua)\n";
        return false;
    }

    for (int i = 0; i < list.count; ++i) {
        file << list.data[i].userId << "|"
             << list.data[i].name << "|"
             << list.data[i].phone << "\n";
    }

    file.close();
    return true;
}