#include "Helper.h"
#include <cstdlib>

using namespace std;

string Helper::UniqueId(const string& prefix, int length) {
    string tapKyTu = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string id = prefix + "_";

    for (int i = 0; i < length; i++) {
        int viTri = rand() % tapKyTu.length();
        id += tapKyTu[viTri];
    }
    return id;
}
void Helper::clearScreen() {
    system("cls");
}