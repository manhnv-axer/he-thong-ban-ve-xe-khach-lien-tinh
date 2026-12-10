#pragma once
#include <iostream>
#include <string>

using namespace std;

struct User {
    string userId;
    string name;
    string phone;
    User(string userId = "", string name = "", string phone = "");
    friend ostream& operator<<(ostream& os, const User& kh);
};
