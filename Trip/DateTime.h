#pragma once
#include <string>

struct DateTime {
    int year = 2026;
    int month = 1;
    int day = 1;
    int hour = 0;
    int minute = 0;

    bool isValid() const;
    bool isSameDate(const DateTime& other) const;
    long long toKey() const;
    long long toEpochMinutes() const;

    std::string toDateString() const;      // DD/MM/YYYY
    std::string toDateTimeString() const;  // DD/MM/YYYY HH:MM

    bool operator<(const DateTime& other) const;
    bool operator<=(const DateTime& other) const;
    bool operator==(const DateTime& other) const;
    bool operator>(const DateTime& other) const;
    bool operator>=(const DateTime& other) const;

    static bool isLeapYear(int y);
    static int daysInMonth(int y, int m);
    static bool parseDate(const std::string& text, DateTime& outDate);
    static bool parseDateTime(const std::string& text, DateTime& outDT);
    static DateTime now();
};
