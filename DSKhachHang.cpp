#pragma once
#include <iostream>
#include <string>
#include "KhachHang.cpp"

using namespace std;

const int MAX_KH = 100;

struct DanhSachKhach {
    KhachHang ds[MAX_KH];
    int soLuong = 0;
};

void them_khach(DanhSachKhach& list, const KhachHang& kh) {
    if (list.soLuong >= MAX_KH) {
        cout << "Danh sach day!\n";
        return;
    }
    list.ds[list.soLuong] = kh;
    list.soLuong++;
}

void duyet_khach(const DanhSachKhach& list) {
    if (list.soLuong == 0) {
        cout << "Danh sach trong.\n";
        return;
    }
    for (int i = 0; i < list.soLuong; ++i) {
        cout << (i + 1) << ". ";
        xuat_khach(list.ds[i]);
    }
}

int tim_khach_theo_sdt(const DanhSachKhach& list, const string& sdt) {
    for (int i = 0; i < list.soLuong; ++i) {
        if (list.ds[i].sdt == sdt) {
            return i;
        }
    }
    return -1;
}

void xoa_khach_tai(DanhSachKhach& list, int viTri) {
    if (viTri < 0 || viTri >= list.soLuong) {
        cout << "Vi tri khong hop le!\n";
        return;
    }
    for (int i = viTri; i < list.soLuong - 1; ++i) {
        list.ds[i] = list.ds[i + 1];
    }
    list.soLuong--;
}