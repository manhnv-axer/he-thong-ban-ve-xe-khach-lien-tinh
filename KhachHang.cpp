#pragma once
#include <iostream>
#include <string>

using namespace std;

struct KhachHang {
    string hoTen;
    string sdt;
};

KhachHang nhap_khach() {
    KhachHang kh;
    cout << "Nhap ho ten: ";
    getline(cin >> ws, kh.hoTen);

    cout << "Nhap SDT: ";
    getline(cin, kh.sdt);

    return kh;
}

void xuat_khach(const KhachHang& kh) {
    cout << kh.hoTen << " - " << kh.sdt << '\n';
}