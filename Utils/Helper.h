#pragma once
#include <string>
#include "../Algorithm/DynamicArray.h"
using namespace std;
struct Helper {
    static void seedRandom();
    static string UniqueId(const string& prefix = "U", int length = 10);
    static void clearScreen();

    static string trim(const string& s);
    static void stripCR(string& line);
    static string toLowerAscii(const string& s);
    static bool containsIgnoreCase(const string& text, const string& pattern);
    static void splitString(const string& line, char delimiter, DynamicArray<string>& outParts);
    static string formatCurrency(long long amount);
};
