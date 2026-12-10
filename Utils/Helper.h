#include <string>
using namespace std;

struct Helper {
    static string UniqueId(const std::string& prefix = "U", int length = 10);
    static void clearScreen();
};