#include "Helper.h"
#include <cstdlib>
#include <ctime>
using namespace std;
static bool g_seeded = false;

void Helper::seedRandom() {
    if (!g_seeded) {
        srand(static_cast<unsigned int>(time(nullptr)));
        g_seeded = true;
    }
}

string Helper::UniqueId(const string& prefix, int length) {
    seedRandom();
    static const char tapKyTu[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static const int n = 36;
    string id = prefix + "_";
    id.reserve(prefix.size() + 1 + length);
    for (int i = 0; i < length; ++i) {
        id.push_back(tapKyTu[rand() % n]);
    }
    return id;
}

void Helper::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

string Helper::trim(const string& s) {
    size_t start = 0;
    while (start < s.size() &&
           (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        ++start;
    }
    size_t end = s.size();
    while (end > start &&
           (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
        --end;
    }
    return s.substr(start, end - start);
}

void Helper::stripCR(string& line) {
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) {
        line.pop_back();
    }
}

string Helper::toLowerAscii(const string& s) {
    string res = s;
    for (size_t i = 0; i < res.size(); ++i) {
        if (res[i] >= 'A' && res[i] <= 'Z') {
            res[i] = static_cast<char>(res[i] - 'A' + 'a');
        }
    }
    return res;
}

bool Helper::containsIgnoreCase(const string& text, const string& pattern) {
    if (pattern.empty()) return true;
    return toLowerAscii(text).find(toLowerAscii(pattern)) != string::npos;
}

void Helper::splitString(const string& line, char delimiter, DynamicArray<string>& outParts) {
    outParts.clear();
    size_t start = 0;
    for (size_t i = 0; i <= line.size(); ++i) {
        if (i == line.size() || line[i] == delimiter) {
            outParts.add(line.substr(start, i - start));
            start = i + 1;
        }
    }
}

string Helper::formatCurrency(long long amount) {
    bool negative = amount < 0;
    unsigned long long val = negative ? static_cast<unsigned long long>(-amount)
                                      : static_cast<unsigned long long>(amount);
    string digits = to_string(val);
    string rev;
    int cnt = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        if (cnt > 0 && cnt % 3 == 0) rev.push_back(',');
        rev.push_back(digits[i]);
        ++cnt;
    }
    if (negative) rev.push_back('-');
    string out;
    out.reserve(rev.size() + 4);
    for (int i = static_cast<int>(rev.size()) - 1; i >= 0; --i) {
        out.push_back(rev[i]);
    }
    out += " VND";
    return out;
}
