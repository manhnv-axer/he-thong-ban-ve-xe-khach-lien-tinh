#ifndef HELPER_CPP
#define HELPER_CPP

#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

struct Helper {
    static string UniqueId(const string& prefix = "U", int length = 10) {
        string tapKyTu = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        string id = prefix + "_";
        
        for (int i = 0; i < length; i++) {
            int viTri = rand() % tapKyTu.length();
            id += tapKyTu[viTri];
        }
        return id; // Kết quả mẫu: U_9X4B1
    }
};

#endif