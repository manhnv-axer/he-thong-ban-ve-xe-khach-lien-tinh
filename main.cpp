#include <iostream>
#include "DSKhachHang.cpp"

using namespace std;

int main() {
    DanhSachKhach list;

    them_khach(list, nhap_khach());
    them_khach(list, nhap_khach());

    cout << "\n--- Danh sach ---\n";
    duyet_khach(list);

    string sdt;
    cout << "\nNhap SDT can xoa: ";
    getline(cin >> ws, sdt);

    int idx = tim_khach_theo_sdt(list, sdt);
    if (idx != -1) {
        xoa_khach_tai(list, idx);
        cout << "Da xoa. Danh sach moi:\n";
        duyet_khach(list);
    } else {
        cout << "Khong tim thay SDT.\n";
    }

    return 0;
}