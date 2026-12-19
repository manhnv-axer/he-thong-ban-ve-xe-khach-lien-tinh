#pragma once
#include <string>
#include "../Trip/Trip.h"
using namespace std;
namespace ConsoleIO {
    string readLine(const string& prompt);
    bool readInt(const string& prompt, int& outValue);
    bool readLongLong(const string& prompt, long long& outValue);
    bool readIntInRange(const string& prompt, int minVal, int maxVal, int& outValue);
    bool readDate(const string& prompt, DateTime& outDate);
    bool readDateTime(const string& prompt, DateTime& outDT);
    bool readYesNo(const string& prompt);
    void printDivider(int width = 92, char ch = '-');
    void printTripHeader();
    void printTripRow(const Trip* trip, int index);
}
