#ifndef TICKETLIST_H
#define TICKETLIST_H

#include "Ticket.h"
#include <vector>
#include <string>

class TicketList {
private:
    vector<Ticket> dsVe;
    string filePath = "Data/tickets.txt"; // Đường dẫn lưu vào thư mục Data

public:
    TicketList();

    // Đọc & Ghi file
    void docFile();
    void ghiFile() const;

    // Nghiệp vụ Đặt / Hủy / Tra cứu vé
    bool kiemTraTrungGhe(string tenTuyen, string ngayDi, string soGhe) const;
    bool kiemTraTrungMaVe(string maVe) const;
    void datVe(string maKH);
    void huyVe(string maKH);
    void xemVeCuaToi(string maKH) const;
    void hienThiTatCaVe() const;
};

#endif