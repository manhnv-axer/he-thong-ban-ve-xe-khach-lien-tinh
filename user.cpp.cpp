#ifndef USER_CPP
#define USER_CPP

#include <iostream>
#include <string>
#include "helper.h"

using namespace std;

// Hàm tìm user theo SĐT (Tượng trưng)
// Trả về userId nếu có, trả về chuỗi rỗng "" nếu không tìm thấy
string timUserTheoSDT(string sdt) {
    // Giả lập trong hệ thống đã có sẵn khách hàng này
    if (sdt == "0909123456") {
        return "USER_001";
    }
    return "";
}

// Hàm tạo user mới (Tượng trưng)
// Trả về userId vừa được tạo
string taoUserMoi(string sdt) {
    string hoTen;
    cout << "-> Khach hang moi! Nhap ho ten: ";
    getline(cin, hoTen);

    // Sinh ID tượng trưng (sau này thay bằng logic lưu vào danh sách/file)
    string newUserId = "USER_NEW_999";
    cout << "-> Da tao User [" << hoTen << "] voi ID: " << newUserId << "\n";
    
    return newUserId;
}

#endif