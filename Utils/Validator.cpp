#include "Validator.h"
#include "Helper.h"
using namespace std;
namespace Validator {

bool hasDelimiter(const string& s) {
    return s.find('|') != string::npos;
}

bool isDigitsOnly(const string& s) {
    if (s.empty()) return false;
    for (unsigned char c : s) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

bool isValidTripId(const string& id) {
    string t = Helper::trim(id);
    if (t.size() < 2 || t.size() > 20) return false;
    for (unsigned char c : t) {
        bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                  (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!ok) return false;
    }
    return true;
}

bool isValidName(const string& name) {
    string t = Helper::trim(name);
    if (t.size() < 2 || t.size() > 80) return false;
    return !hasDelimiter(t);
}

bool isValidPhone(const string& phone) {
    string t = Helper::trim(phone);
    if (t.size() < 9 || t.size() > 11) return false;
    return isDigitsOnly(t) && t[0] == '0';
}

bool isValidRoute(const string& route) {
    string t = Helper::trim(route);
    if (t.size() < 5 || t.size() > 80) return false;
    return !hasDelimiter(t);
}

bool isValidLicensePlate(const string& plate) {
    string t = Helper::trim(plate);
    if (t.size() < 5 || t.size() > 20) return false;
    return !hasDelimiter(t);
}

bool isValidSeatCount(int totalSeats) {
    return totalSeats == 40 || totalSeats == 45;
}

bool isValidPrice(long long price) {
    return price >= 10000 && price <= 10000000;
}

bool parseInt(const string& s, int& outValue) {
    long long tmp = 0;
    if (!parseLongLong(s, tmp)) return false;
    if (tmp < -2147483647LL - 1 || tmp > 2147483647LL) return false;
    outValue = static_cast<int>(tmp);
    return true;
}

bool parseLongLong(const string& s, long long& outValue) {
    string t = Helper::trim(s);
    if (t.empty()) return false;
    size_t i = 0;
    bool neg = false;
    if (t[0] == '-' || t[0] == '+') {
        neg = (t[0] == '-');
        i = 1;
    }
    if (i >= t.size()) return false;

    long long val = 0;
    for (; i < t.size(); ++i) {
        if (t[i] < '0' || t[i] > '9') return false;
        int d = t[i] - '0';
        if (val > (9000000000000000000LL - d) / 10) return false;
        val = val * 10 + d;
    }
    outValue = neg ? -val : val;
    return true;
}

}
