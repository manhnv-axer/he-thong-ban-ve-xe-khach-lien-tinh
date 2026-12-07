#ifndef USERLIST_CPP
#define USERLIST_CPP

#include <iostream>
#include <string>
#include "User.cpp"
#include "Helper.cpp"

using namespace std;

struct UserList {
    User* data = nullptr;
    int count = 0;
    int capacity = 0;
};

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

void resizeList(UserList& list) {
    int newCapacity = (list.capacity == 0) ? 4 : list.capacity * 2;
    User* newData = new User[newCapacity];

    for (int i = 0; i < list.count; ++i) {
        newData[i] = list.data[i];
    }

    delete[] list.data;
    list.data = newData;
    list.capacity = newCapacity;
}

bool addUser(UserList& list, const User& user) {
    if (findUserByPhone(list, user.phone) != -1) {
        cout << "So dien thoai da ton tai!\n";
        return false;
    }

    if (list.count >= list.capacity) {
        resizeList(list);
    }

    list.data[list.count] = user;

    // Tu dong tao ID duy nhat neu la khach hang moi
    if (list.data[list.count].userId.empty()) {
        string newId;
        do {
            newId = Helper::UniqueId("U");
        } while (findUserById(list, newId) != -1);

        list.data[list.count].userId = newId;
    }

    list.count++;
    return true;
}

void removeUserAt(UserList& list, int index) {
    if (index < 0 || index >= list.count) {
        cout << "Vi tri khong hop le!\n";
        return;
    }
    for (int i = index; i < list.count - 1; ++i) {
        list.data[i] = list.data[i + 1];
    }
    list.count--;
}

bool removeUserById(UserList& list, const string& id) {
    int index = findUserById(list, id);
    if (index == -1) {
        return false;
    }
    removeUserAt(list, index);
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
    delete[] list.data;
    list.data = nullptr;
    list.count = 0;
    list.capacity = 0;
}

#endif