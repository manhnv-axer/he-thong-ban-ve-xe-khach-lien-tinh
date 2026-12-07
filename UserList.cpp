#pragma once
#include <iostream>
#include <string>
#include "User.h"
#include "Helper.h"

using namespace std;

struct UserList {
    User* data = nullptr;
    int count = 0;
    int capacity = 0;
};

int findUserById(const UserList& list, const string& id) {
    for (int i = 0; i < list.count; ++i) {
        if (list.data[i].id == id) {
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

void addUser(UserList& list, const User& user) {
    if (list.count >= list.capacity) {
        resizeList(list);
    }

    list.data[list.count] = user;

    // Auto-generate a unique ID if this is a new user (empty ID)
    if (list.data[list.count].id.empty()) {
        string newId;
        do {
            newId = Helper::generateId("U");
        } while (findUserById(list, newId) != -1);

        list.data[list.count].id = newId;
    }

    list.count++;
}

void printUsers(const UserList& list) {
    if (list.count == 0) {
        cout << "List is empty.\n";
        return;
    }
    for (int i = 0; i < list.count; ++i) {
        cout << (i + 1) << ". " << list.data[i];
    }
}

int findUserByPhone(const UserList& list, const string& phone) {
    for (int i = 0; i < list.count; ++i) {
        if (list.data[i].phone == phone) {
            return i;
        }
    }
    return -1;
}

void removeUserAt(UserList& list, int index) {
    if (index < 0 || index >= list.count) {
        cout << "Invalid index!\n";
        return;
    }
    for (int i = index; i < list.count - 1; ++i) {
        list.data[i] = list.data[i + 1];
    }
    list.count--;
}

void freeList(UserList& list) {
    delete[] list.data;
    list.data = nullptr;
    list.count = 0;
    list.capacity = 0;
}