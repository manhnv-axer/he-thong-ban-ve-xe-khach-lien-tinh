#pragma once
#include <string>
#include "Seat.h"
#include "../Algorithm/DynamicArray.h"
using namespace std;

// Danh sach so do ghe cua tat ca cac chuyen (moi phan tu = 1 chuyen)
using SeatMapList = DynamicArray<SeatMap>;

const string SEAT_FILE_PATH = "Data/seats.txt";

int  findSeatMapByTrip(const SeatMapList& list, const string& tripId);
bool addSeatMap(SeatMapList& list, const string& tripId, int total);   // tao so do ghe cho chuyen moi
void printSeatMapList(const SeatMapList& list);
void freeSeatMapList(SeatMapList& list);

// Dinh dang moi dong: maChuyen|tongGhe|ghe1,ghe2,...   (vd: VT01|45|3,7,41)
bool loadSeatMapsFromFile(SeatMapList& list, const string& filePath = SEAT_FILE_PATH);
bool saveSeatMapsToFile(const SeatMapList& list, const string& filePath = SEAT_FILE_PATH);
