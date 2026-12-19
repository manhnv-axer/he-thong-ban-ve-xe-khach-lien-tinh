#pragma once
#include <string>
using namespace std;
namespace Validator {
    bool hasDelimiter(const string& s);
    bool isDigitsOnly(const string& s);
    bool isValidTripId(const string& id);
    bool isValidName(const string& name);
    bool isValidPhone(const string& phone);
    bool isValidRoute(const string& route);
    bool isValidLicensePlate(const string& plate);
    bool isValidSeatCount(int totalSeats);
    bool isValidPrice(long long price);

    bool parseInt(const string& s, int& outValue);
    bool parseLongLong(const string& s, long long& outValue);
}
