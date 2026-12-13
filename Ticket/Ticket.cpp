#include "Ticket.h"
#include <iomanip>

Ticket::Ticket() {
    this->maVe = "";
    this->maKH = "";
    this->tenTuyen = "";
    this->ngayDi = "";
    this->soGhe = "";
    this->giaVe = 0.0;
    this->trangThai = "Da dat";
}

Ticket::Ticket(string maVe, string maKH, string tenTuyen, string ngayDi, string soGhe, double giaVe, string trangThai) {
    this->maVe = maVe;
    this->maKH = maKH;
    this->tenTuyen = tenTuyen;
    this->ngayDi = ngayDi;
    this->soGhe = soGhe;
    this->giaVe = giaVe;
    this->trangThai = trangThai;
}

string Ticket::getMaVe() const { return maVe; }
string Ticket::getMaKH() const { return maKH; }
string Ticket::getTenTuyen() const { return tenTuyen; }
string Ticket::getNgayDi() const { return ngayDi; }
string Ticket::getSoGhe() const { return soGhe; }
double Ticket::getGiaVe() const { return giaVe; }
string Ticket::getTrangThai() const { return trangThai; }

void Ticket::setTrangThai(string status) {
    this->trangThai = status;
}

void Ticket::nhapThongTin(string maKH_HienTai) {
    this->maKH = maKH_HienTai;
    cout << "Nhap ma ve (VD: V01): ";
    getline(cin, maVe);
    cout << "Nhap ten tuyen xe (VD: HCM - Da Lat): ";
    getline(cin, tenTuyen);
    cout << "Nhap ngay khoi hanh (DD/MM/YYYY): ";
    getline(cin, ngayDi);
    cout << "Nhap so ghe (VD: A05): ";
    getline(cin, soGhe);
    cout << "Nhap gia ve: ";
    cin >> giaVe;
    cin.ignore(); // Xóa bộ nhớ đệm
    this->trangThai = "Da dat";
}

void Ticket::hienThi() const {
    cout << left << setw(10) << maVe
         << setw(12) << maKH
         << setw(22) << tenTuyen
         << setw(14) << ngayDi
         << setw(8)  << soGhe
         << setw(12) << fixed << setprecision(0) << giaVe
         << setw(12) << trangThai << endl;
}

string Ticket::toFileString() const {
    return maVe + "|" + maKH + "|" + tenTuyen + "|" + ngayDi + "|" + soGhe + "|" + to_string((long long)giaVe) + "|" + trangThai;
}