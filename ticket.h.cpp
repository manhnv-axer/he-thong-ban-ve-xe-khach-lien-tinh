#include "ticket.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

bool isQueueEmpty(WaitQueue q) {
    return q.front == nullptr;
}

void enqueue(WaitQueue &q, string hoTen, string sdt) {
    QueueNode* newNode = new QueueNode{{hoTen, sdt, -1}, nullptr};
    if (isQueueEmpty(q)) {
        q.front = q.rear = newNode;
    } else {
        q.rear->next = newNode;
        q.rear = newNode;
    }
}

Passenger dequeue(WaitQueue &q) {
    if (isQueueEmpty(q)) return {"", "", -1};
    QueueNode* temp = q.front;
    Passenger p = temp->data;
    q.front = q.front->next;
    if (q.front == nullptr) q.rear = nullptr;
    delete temp;
    return p;
}

void hienThiHangDoi(WaitQueue q) {
    if (isQueueEmpty(q)) {
        cout << "   (Hang doi trong)\n";
        return;
    }
    QueueNode* curr = q.front;
    int stt = 1;
    while (curr != nullptr) {
        cout << "   " << stt++ << ". " << curr->data.hoTen 
             << " - SDT: " << curr->data.sdt << "\n";
        curr = curr->next;
    }
}

bool isTripFull(Trip* trip) {
    for (int i = 1; i <= trip->tongSoGhe; i++) {
        if (!trip->daDat[i]) return false;
    }
    return true;
}

void datVe(Trip* trip) {
    if (trip == nullptr) return;

    string hoTen, sdt;
    cout << "\n--- DAT VE CHUYEN " << trip->maChuyen << " ---\n";
    cin.ignore();
    cout << "Nhap ho ten hanh khach: ";
    getline(cin, hoTen);
    cout << "Nhap so dien thoai: ";
    getline(cin, sdt);

    // Nếu xe đã đầy -> Đưa vào hàng đợi
    if (isTripFull(trip)) {
        cout << "(!) Chuyen xe da het ghe! Ban co muon vao hang doi cho ve khong? (1: Co / 0: Khong): ";
        int chon;
        cin >> chon;
        if (chon == 1) {
            enqueue(trip->hangDoi, hoTen, sdt);
            cout << "-> Da them khach [" << hoTen << "] vao hang doi!\n";
        }
        return;
    }

    // Nếu còn ghế trống -> Cho chọn ghế
    int gheChon;
    while (true) {
        cout << "Chon so ghe muon dat (1 - " << trip->tongSoGhe << "): ";
        cin >> gheChon;
        if (gheChon < 1 || gheChon > trip->tongSoGhe) {
            cout << "So ghe khong hop le. Vui long chon lai!\n";
        } else if (trip->daDat[gheChon]) {
            cout << "Ghe so " << gheChon << " da co nguoi dat. Vui long chon ghe khac!\n";
        } else {
            break;
        }
    }

    trip->daDat[gheChon] = true;
    trip->danhSachGhe[gheChon] = {hoTen, sdt, gheChon};
    cout << "-> Dat ve thanh cong! Khach: " << hoTen << " - Ghe so: " << gheChon << "\n";
}

void huyVe(Trip* trip) {
    if (trip == nullptr) return;

    cout << "\n--- HUY VE CHUYEN " << trip->maChuyen << " ---\n";
    int gheHuy;
    cout << "Nhap so ghe muon huy (1 - " << trip->tongSoGhe << "): ";
    cin >> gheHuy;

    if (gheHuy < 1 || gheHuy > trip->tongSoGhe || !trip->daDat[gheHuy]) {
        cout << "(!) Ghe nay hien dang trong hoac so ghe khong hop le!\n";
        return;
    }

    cout << "-> Da huy ve cua khach: " << trip->danhSachGhe[gheHuy].hoTen 
         << " tai ghe so " << gheHuy << ".\n";

    // Tự động chuyển ghế cho khách đầu hàng đợi nếu có
    if (!isQueueEmpty(trip->hangDoi)) {
        Passenger khachUuTien = dequeue(trip->hangDoi);
        khachUuTien.soGhe = gheHuy;
        trip->danhSachGhe[gheHuy] = khachUuTien;
        trip->daDat[gheHuy] = true;

        cout << ">>> TU DONG CHUYEN GHE: Ghe so " << gheHuy 
             << " da duoc chuyen cho khach dau hang doi: " 
             << khachUuTien.hoTen << " (SDT: " << khachUuTien.sdt << ")\n";
    } else {
        trip->daDat[gheHuy] = false;
        trip->danhSachGhe[gheHuy] = {"", "", -1};
        cout << "-> Hang doi trong. Ghe so " << gheHuy << " hien da trong.\n";
    }
}

void luuFileTicket(Trip* trip, string filePath) {
    ofstream outFile(filePath);
    if (!outFile.is_open()) {
        cout << "(!) Khong mo duoc file " << filePath << "\n";
        return;
    }
    for (int i = 1; i <= trip->tongSoGhe; i++) {
        if (trip->daDat[i]) {
            outFile << trip->maChuyen << "|"
                    << i << "|"
                    << trip->danhSachGhe[i].hoTen << "|"
                    << trip->danhSachGhe[i].sdt << "\n";
        }
    }
    outFile.close();
}

void docFileTicket(Trip* trip, string filePath) {
    ifstream inFile(filePath);
    if (!inFile.is_open()) return;

    string line;
    while (getline(inFile, line)) {
        stringstream ss(line);
        string maChuyen, soGheStr, hoTen, sdt;
        
        getline(ss, maChuyen, '|');
        getline(ss, soGheStr, '|');
        getline(ss, hoTen, '|');
        getline(ss, sdt, '|');

        if (maChuyen == trip->maChuyen && !soGheStr.empty()) {
            int ghe = stoi(soGheStr);
            if (ghe >= 1 && ghe <= trip->tongSoGhe) {
                trip->daDat[ghe] = true;
                trip->danhSachGhe[ghe] = {hoTen, sdt, ghe};
            }
        }
    }
    inFile.close();
}