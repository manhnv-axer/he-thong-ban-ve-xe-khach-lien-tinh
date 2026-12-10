#include "User.h"

using namespace std;

User::User(string userId, string name, string phone) {
    this->userId = userId;
    this->name = name;
    this->phone = phone;
}

ostream& operator<<(ostream& os, const User& kh) {
    os << kh.userId << " - " << kh.name << " - " << kh.phone << endl;
    return os;
}