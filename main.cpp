#include <iostream>
#include "User.cpp"
#include "Helper.cpp"
// #include "DSKhachHang.cpp"

using namespace std;

int main() {
    srand(time(0));
    // Random id thì trong ds rồi truyền vào
    // getUser thì cũng trong ds rồi truyền vào
    User u1("U_Z432PW8PHJ","Nguyen thi thi", "0834444916");
    cout << u1 << endl;
    Helper h1;
    string id = h1.UniqueId();
    cout << id << endl;
    return 0;
}