#ifndef HELPER_H
#define HELPER_H

#include <string>
using namespace std;

// Thông tin hành khách
struct Passenger {
    string hoTen;
    string sdt;
    int soGhe; // -1 nếu đang nằm trong hàng đợi
};

// Node của hàng đợi chờ vé
struct QueueNode {
    Passenger data;
    QueueNode* next;
};

struct WaitQueue {
    QueueNode* front = nullptr;
    QueueNode* rear = nullptr;
};

// Cấu trúc Chuyến xe (Node của DSLK kép)
struct Trip {
    string maChuyen;
    string tuyen;
    string ngayGioKhoiHanh;
    string bienSo;
    int tongSoGhe;              // 40 hoặc 45
    Passenger danhSachGhe[46];  // Lưu thông tin khách theo số ghế (1..45)
    bool daDat[46];             // Trạng thái ghế: true = đã đặt, false = trống
    WaitQueue hangDoi;          // Hàng đợi của chuyến xe

    Trip* prev = nullptr;
    Trip* next = nullptr;
};

#endif