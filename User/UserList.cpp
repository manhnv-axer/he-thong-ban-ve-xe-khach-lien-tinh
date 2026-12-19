#include <iostream>
#include <fstream>
#include "UserList.h"
#include "../Utils/Helper.h"
#include "../Utils/Validator.h"
#include "../Algorithm/DynamicArray.h"

using namespace std;

int findUserById(const UserList& list, const string& id) {
    string clean = Helper::trim(id);
    for (int i = 0; i < list.count; ++i) {
        if (list.data[i].userId == clean) {
            return i;
        }
    }
    return -1;
}

int findUserByPhone(const UserList& list, const string& phone) {
    string clean = Helper::trim(phone);
    for (int i = 0; i < list.count; ++i) {
        if (list.data[i].phone == clean) {
            return i;
        }
    }
    return -1;
}

bool addUser(UserList& list, const User& user) {
    string cleanName = Helper::trim(user.name);
    string cleanPhone = Helper::trim(user.phone);
    string cleanId = Helper::trim(user.userId);

    if (!Validator::isValidName(cleanName)) {
        cout << "Ho ten khong hop le (2-80 ky tu, khong chua '|')!\n";
        return false;
    }
    if (!Validator::isValidPhone(cleanPhone)) {
        cout << "So dien thoai khong hop le (bat dau bang 0, 9-11 chu so)!\n";
        return false;
    }
    if (findUserByPhone(list, cleanPhone) != -1) {
        cout << "So dien thoai da ton tai!\n";
        return false;
    }
    if (!cleanId.empty() && findUserById(list, cleanId) != -1) {
        cout << "Ma khach hang bi trung!\n";
        return false;
    }

    User newUser(cleanId, cleanName, cleanPhone);

    // Tu dong tao ID duy nhat (da khoi tao srand trong Helper::seedRandom)
    if (newUser.userId.empty()) {
        Helper::seedRandom();
        string newId;
        do {
            newId = Helper::UniqueId("U");
        } while (findUserById(list, newId) != -1);
        newUser.userId = newId;
    }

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
        Helper::stripCR(line);
        if (line.empty() || line[0] == '#') continue;

        size_t pos1 = line.find('|');
        size_t pos2 = (pos1 == string::npos) ? string::npos : line.find('|', pos1 + 1);

        if (pos1 != string::npos && pos2 != string::npos) {
            string id = Helper::trim(line.substr(0, pos1));
            string name = Helper::trim(line.substr(pos1 + 1, pos2 - pos1 - 1));
            string phone = Helper::trim(line.substr(pos2 + 1));
            if (!id.empty() && Validator::isValidName(name) && Validator::isValidPhone(phone) &&
                findUserById(list, id) == -1 && findUserByPhone(list, phone) == -1) {
                list.add(User(id, name, phone));
            }
        }
    }

    file.close();
    return true;
}

// Ghi toan bo danh sach User xuong file Data/users.txt
bool saveUsersToFile(const UserList& list, const string& filePath) {
    ofstream file(filePath);
    if (!file.is_open()) {
        cout << "Loi: Khong the mo file " << filePath << " de ghi! (Hay kiem tra thu muc Data da ton tai chua)\n";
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