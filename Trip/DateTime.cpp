#include "DateTime.h"
#include "../Utils/Helper.h"
#include "../Utils/Validator.h"
#include <ctime>

static std::string pad2(int v) {
    return (v < 10) ? ("0" + std::to_string(v)) : std::to_string(v);
}

static std::string pad4(int v) {
    std::string s = std::to_string(v);
    while (s.size() < 4) s = "0" + s;
    return s;
}

bool DateTime::isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int DateTime::daysInMonth(int y, int m) {
    static const int days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    if (m == 2 && isLeapYear(y)) return 29;
    return days[m];
}

bool DateTime::isValid() const {
    if (year < 2000 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > daysInMonth(year, month)) return false;
    if (hour < 0 || hour > 23) return false;
    if (minute < 0 || minute > 59) return false;
    return true;
}

bool DateTime::isSameDate(const DateTime& other) const {
    return year == other.year && month == other.month && day == other.day;
}

long long DateTime::toKey() const {
    return static_cast<long long>(year) * 100000000LL +
           static_cast<long long>(month) * 1000000LL +
           static_cast<long long>(day) * 10000LL +
           static_cast<long long>(hour) * 100LL +
           static_cast<long long>(minute);
}

long long DateTime::toEpochMinutes() const {
    long long days = 0;
    for (int y = 2000; y < year; ++y) days += isLeapYear(y) ? 366 : 365;
    for (int m = 1; m < month; ++m) days += daysInMonth(year, m);
    days += (day - 1);
    return days * 1440LL + static_cast<long long>(hour) * 60LL + minute;
}

std::string DateTime::toDateString() const {
    return pad2(day) + "/" + pad2(month) + "/" + pad4(year);
}

std::string DateTime::toDateTimeString() const {
    return toDateString() + " " + pad2(hour) + ":" + pad2(minute);
}

bool DateTime::operator<(const DateTime& other) const { return toKey() < other.toKey(); }
bool DateTime::operator<=(const DateTime& other) const { return toKey() <= other.toKey(); }
bool DateTime::operator==(const DateTime& other) const { return toKey() == other.toKey(); }
bool DateTime::operator>(const DateTime& other) const { return toKey() > other.toKey(); }
bool DateTime::operator>=(const DateTime& other) const { return toKey() >= other.toKey(); }

bool DateTime::parseDate(const std::string& text, DateTime& outDate) {
    std::string t = Helper::trim(text);
    size_t s1 = t.find('/');
    size_t s2 = (s1 == std::string::npos) ? std::string::npos : t.find('/', s1 + 1);
    if (s1 == std::string::npos || s2 == std::string::npos || t.find('/', s2 + 1) != std::string::npos) {
        return false;
    }
    int d = 0, m = 0, y = 0;
    if (!Validator::parseInt(t.substr(0, s1), d) ||
        !Validator::parseInt(t.substr(s1 + 1, s2 - s1 - 1), m) ||
        !Validator::parseInt(t.substr(s2 + 1), y)) {
        return false;
    }
    DateTime dt{y, m, d, 0, 0};
    if (!dt.isValid()) return false;
    outDate = dt;
    return true;
}

bool DateTime::parseDateTime(const std::string& text, DateTime& outDT) {
    std::string t = Helper::trim(text);
    size_t sp = t.find(' ');
    if (sp == std::string::npos) return false;
    DateTime dt;
    if (!parseDate(Helper::trim(t.substr(0, sp)), dt)) return false;

    std::string timePart = Helper::trim(t.substr(sp + 1));
    size_t colon = timePart.find(':');
    if (colon == std::string::npos || timePart.find(':', colon + 1) != std::string::npos) return false;
    int hh = 0, mm = 0;
    if (!Validator::parseInt(timePart.substr(0, colon), hh) ||
        !Validator::parseInt(timePart.substr(colon + 1), mm)) {
        return false;
    }
    dt.hour = hh;
    dt.minute = mm;
    if (!dt.isValid()) return false;
    outDT = dt;
    return true;
}

DateTime DateTime::now() {
    std::time_t raw = std::time(nullptr);
    std::tm* info = std::localtime(&raw);
    if (!info) return DateTime{2026, 12, 19, 12, 0};
    return DateTime{info->tm_year + 1900, info->tm_mon + 1, info->tm_mday, info->tm_hour, info->tm_min};
}
