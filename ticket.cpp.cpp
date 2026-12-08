#ifndef TICKET_CPP
#define TICKET_CPP

#include <iostream>
#include <string>
#include "helper.h"
#include "user.cpp"

using namespace std;

// Hàm chọn chuyến xe cố định (Tượng trưng)
// Trả về tripId của chuyến được chọn
string chonChuyenXe() {
    cout << "\n--- CHON CHUYEN XE ---\n";
    cout << "1. TRIP_01 (Sai Gon - Da Lat)\n";
    cout << "2. TRIP_02 (Sai Gon - Nha Trang)\n";
    cout << "Chon chuyen (1 hoac 2): ";

    int chon;
    cin >> chon;
    cin.ignore(); // Xóa ký tự xuống dòng thừa trong bộ nhớ đệm

    if (chon == 1) return "TRIP_01";
    return "TRIP_02";
}

// Hàm tạo vé cơ bản
Ticket datVeCoBan() {
    Ticket newTicket;
    newTicket.ticketId = "TICKET_001"; // ID tượng trưng

    // Bước 1: Hỏi SĐT -> Tìm hoặc tạo User để lấy userId
    string sdt;
    cout << "\n--- TAO VE MOI ---\n";
    cout << "Nhap so dien thoai khach hang: ";
    getline(cin, sdt);

    string uId = timUserTheoSDT(sdt);
    if (!uId.empty()) {
        cout << "-> Tim thay khach hang cu! (ID: " << uId << ")\n";
        newTicket.userId = uId;
    } else {
        newTicket.userId = taoUserMoi(sdt);
    }

    // Bước 2: Chọn chuyến cố định -> Lấy tripId
    newTicket.tripId = chonChuyenXe();

    // Xuất kết quả kiểm tra
    cout << "\n>>> TAO VE THANH CONG <<<\n";
    cout << "Ticket ID : " << newTicket.ticketId << "\n";
    cout << "User ID   : " << newTicket.userId << "\n";
    cout << "Trip ID   : " << newTicket.tripId << "\n";

    return newTicket;
}

#endif