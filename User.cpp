#pragma once
#include <iostream>
#include <string>

using namespace std;

struct User {
    string maKH;
    string hoTen;
    string sdt;
    User(string hoTen = "", string sdt = "", string maKH = "") {
        this->maKH = maKH;
        this->hoTen = hoTen;
        this->sdt = sdt;
    }
};
ostream& operator<<(ostream& os, const User& kh) {
    os << kh.hoTen << " - " << kh.sdt << '\n';
    return os;
}

