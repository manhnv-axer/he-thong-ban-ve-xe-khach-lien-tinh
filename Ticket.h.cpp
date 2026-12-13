#ifndef TICKET_H
#define TICKET_H

#include <iostream>
#include <string>

using namespace std;

class Ticket {
private:
    string maVe;
    string maKH;        // Liên kết với User/Khách hàng
    string tenTuyen;    // Ví dụ: "Sai Gon - Da Lat"
    string ngayDi;      // Ví dụ: "20/12/2026"
    string soGhe;       // Ví dụ: "A01"
    double giaVe;
    string trangThai;   // "Da dat" hoặc "Da huy"

public:
    Ticket();
    Ticket(string maVe, string maKH, string tenTuyen, string ngayDi, string soGhe, double giaVe, string trangThai = "Da dat");

    // Getters & Setters
    string getMaVe() const;
    string getMaKH() const;
    string getTenTuyen() const;
    string getNgayDi() const;
    string getSoGhe() const;
    double getGiaVe() const;
    string getTrangThai() const;

    void setTrangThai(string status);

    // Nhập / Xuất
    void nhapThongTin(string maKH_HienTai);
    void hienThi() const;
    
    // Chuyển đổi dữ liệu để ghi file
    string toFileString() const;
};

#endif