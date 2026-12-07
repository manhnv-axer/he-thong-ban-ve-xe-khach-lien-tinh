#ifndef TICKET_H
#define TICKET_H

#include "helper.h"

// Các thao tác với Hàng đợi (Queue)
bool isQueueEmpty(WaitQueue q);
void enqueue(WaitQueue &q, string hoTen, string sdt);
Passenger dequeue(WaitQueue &q);
void hienThiHangDoi(WaitQueue q);

// Các chức năng chính của Vé
bool isTripFull(Trip* trip);
void datVe(Trip* trip);
void huyVe(Trip* trip);
void luuFileTicket(Trip* trip, string filePath = "data/ticket.txt");
void docFileTicket(Trip* trip, string filePath = "data/ticket.txt");

#endif