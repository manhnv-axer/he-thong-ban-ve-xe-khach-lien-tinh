
#pragma once
#include <string>
#include "User.h"
#include "../Algorithm/DynamicArray.h"
using namespace std;

using UserList = DynamicArray<User>;

const string USER_FILE_PATH = "Data/users.txt";

int findUserById(const UserList& list, const string& id);
int findUserByPhone(const UserList& list, const string& phone);
bool addUser(UserList& list, const User& user);
void printUsers(const UserList& list);
void freeList(UserList& list);

bool loadUsersFromFile(UserList& list, const string& filePath = USER_FILE_PATH);
bool saveUsersToFile(const UserList& list, const string& filePath = USER_FILE_PATH);