#ifndef USER_CPP
#define USER_CPP

#include <iostream>
#include <string>

using namespace std;

struct User {
    string userId;
    string name;
    string phone;
    User(string userId = "", string name = "", string phone = "") {
        this->userId = userId;
        this->name = name;
        this->phone = phone;
    }
    friend ostream& operator<<(ostream& os, const User& kh) {
        os << kh.userId << " - " << kh.name << " - " << kh.phone << endl;
        return os;
    }
};


#endif