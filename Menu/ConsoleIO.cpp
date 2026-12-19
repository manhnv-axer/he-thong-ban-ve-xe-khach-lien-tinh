#include "ConsoleIO.h"
#include "../Utils/Helper.h"
#include "../Utils/Validator.h"
#include <iomanip>
#include <iostream>
using namespace std;
namespace ConsoleIO {

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    getline(cin, line);
    Helper::stripCR(line);
    return Helper::trim(line);
}

bool readInt(const string& prompt, int& outValue) {
    string s = readLine(prompt);
    if (!Validator::parseInt(s, outValue)) {
        cout << "[!] Vui long nhap so nguyen hop le!\n";
        return false;
    }
    return true;
}

bool readLongLong(const string& prompt, long long& outValue) {
    string s = readLine(prompt);
    if (!Validator::parseLongLong(s, outValue)) {
        cout << "[!] Vui long nhap so hop le!\n";
        return false;
    }
    return true;
}

bool readIntInRange(const string& prompt, int minVal, int maxVal, int& outValue) {
    if (!readInt(prompt, outValue)) return false;
    if (outValue < minVal || outValue > maxVal) {
        cout << "[!] Gia tri phai nam trong [" << minVal << ", " << maxVal << "].\n";
        return false;
    }
    return true;
}

bool readDate(const string& prompt, DateTime& outDate) {
    if (!DateTime::parseDate(readLine(prompt), outDate)) {
        cout << "[!] Ngay khong hop le (DD/MM/YYYY, VD: 20/12/2026).\n";
        return false;
    }
    return true;
}

bool readDateTime(const string& prompt, DateTime& outDT) {
    if (!DateTime::parseDateTime(readLine(prompt), outDT)) {
        cout << "[!] Ngay gio khong hop le (DD/MM/YYYY HH:MM, VD: 20/12/2026 08:30).\n";
        return false;
    }
    return true;
}

bool readYesNo(const string& prompt) {
    string s = Helper::toLowerAscii(readLine(prompt + " (y/n): "));
    return s == "y" || s == "yes" || s == "c" || s == "co";
}

void printDivider(int width, char ch) {
    cout << string(width, ch) << "\n";
}

void printTripHeader() {
    cout << left
              << setw(4)  << "STT"
              << setw(8)  << "Ma"
              << setw(21) << "Tuyen duong"
              << setw(18) << "Khoi hanh"
              << setw(13) << "Bien so"
              << setw(10) << "Ghe"
              << setw(6)  << "Cho"
              << setw(14) << "Gia ve"
              << "\n";
    printDivider(94, '-');
}

void printTripRow(const Trip* trip, int index) {
    if (!trip) return;
    string seats = to_string(trip->bookedCount()) + "/" + to_string(trip->totalSeats);
    if (isTripFull(trip->seatMap)) seats += "!";
    cout << left
              << setw(4)  << index
              << setw(8)  << trip->tripId
              << setw(21) << trip->route
              << setw(18) << trip->departure.toDateTimeString()
              << setw(13) << trip->licensePlate
              << setw(10) << seats
              << setw(6)  << trip->waitQueue.size()
              << setw(14) << Helper::formatCurrency(trip->price)
              << "\n";
}

}
