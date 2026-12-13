#include "TicketList.h"
#include <fstream>
#include <sstream>
#include <iomanip>

TicketList::TicketList() {
    docFile();
}

void TicketList::docFile() {
    dsVe.clear();
    ifstream file(filePath);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string maVe, maKH, tenTuyen, ngayDi, soGhe, giaStr, trangThai;

        getline(ss, maVe, '|');
        getline(ss, maKH, '|');
        getline(ss, tenTuyen, '|');
        getline(ss, ngayDi, '|');
        getline(ss, soGhe, '|');
        getline(ss, giaStr, '|');
        getline(ss, trangThai, '|');

        double giaVe = stod(giaStr);
        dsVe.push_back(Ticket(maVe, maKH, tenTuyen, ngayDi, soGhe, giaVe, trangThai));
    }
    file.close();
}

void TicketList::ghiFile() const {
    ofstream file(filePath);
    if (!file.is_open()) {
        cout << "Loi: Khong the mo file " << filePath << " de luu!\n";
        return;
    }
    for (const auto& ve : dsVe) {
        file << ve.toFileString() << "\n";
    }
    file.close();
}

bool TicketList::kiemTraTrungMaVe(string maVe) const {
    for (const auto& ve : dsVe) {
        if (ve.getMaVe() == maVe) return true;
    }
    return false;
}

bool TicketList::kiemTraTrungGhe(string tenTuyen, string ngayDi, string soGhe) const {
    for (const auto& ve : dsVe) {
        if (ve.getTenTuyen() == tenTuyen && 
            ve.getNgayDi() == ngayDi && 
            ve.getSoGhe() == soGhe && 
            ve.getTrangThai() == "Da dat") {
            return true; // Ghế đã có người đặt và chưa bị hủy
        }
    }
    return false;
}

void TicketList::datVe(string maKH) {
    cout << "\n=== DAT VE XE KHACH ===\n";
    Ticket veMoi;
    veMoi.nhapThongTin(maKH);

    if (kiemTraTrungMaVe(veMoi.getMaVe())) {
        cout << "-> Loi: Ma ve nay da ton tai! Dat ve that bai.\n";
        return;
    }

    if (kiemTraTrungGhe(veMoi.getTenTuyen(), veMoi.getNgayDi(), veMoi.getSoGhe())) {
        cout << "-> Loi: Ghe " << veMoi.getSoGhe() << " tren tuyen nay ngay " 
             << veMoi.getNgayDi() << " da co nguoi dat!\n";
        return;
    }

    dsVe.push_back(veMoi);
    ghiFile();
    cout << "-> Dat ve thanh cong! Da luu thong tin vao he thong.\n";
}

void TicketList::huyVe(string maKH) {
    cout << "\n=== HUY VE XE ===\n";
    string maVeCanHuy;
    cout << "Nhap ma ve ban muon huy: ";
    getline(cin, maVeCanHuy);

    for (auto& ve : dsVe) {
        if (ve.getMaVe() == maVeCanHuy && ve.getMaKH() == maKH) {
            if (ve.getTrangThai() == "Da huy") {
                cout << "-> Ve nay da duoc huy truoc do!\n";
                return;
            }
            ve.setTrangThai("Da huy");
            ghiFile();
            cout << "-> Huy ve " << maVeCanHuy << " thanh cong! Ghe " << ve.getSoGhe() << " da trong tro lai.\n";
            return;
        }
    }
    cout << "-> Khong tim thay ma ve hop le thuoc tai khoan cua ban!\n";
}

void TicketList::xemVeCuaToi(string maKH) const {
    cout << "\n=== DANH SACH VE CUA BAN (" << maKH << ") ===\n";
    cout << left << setw(10) << "Ma Ve"
         << setw(12) << "Ma KH"
         << setw(22) << "Tuyen Xe"
         << setw(14) << "Ngay Di"
         << setw(8)  << "Ghe"
         << setw(12) << "Gia Ve"
         << setw(12) << "Trang Thai" << endl;
    cout << string(90, '-') << endl;

    bool coVe = false;
    for (const auto& ve : dsVe) {
        if (ve.getMaKH() == maKH) {
            ve.hienThi();
            coVe = true;
        }
    }
    if (!coVe) {
        cout << "Ban chua dat ve nao.\n";
    }
}

void TicketList::hienThiTatCaVe() const {
    cout << "\n=== TOAN BO VE TRONG HE THONG ===\n";
    cout << left << setw(10) << "Ma Ve"
         << setw(12) << "Ma KH"
         << setw(22) << "Tuyen Xe"
         << setw(14) << "Ngay Di"
         << setw(8)  << "Ghe"
         << setw(12) << "Gia Ve"
         << setw(12) << "Trang Thai" << endl;
    cout << string(90, '-') << endl;

    for (const auto& ve : dsVe) {
        ve.hienThi();
    }
}