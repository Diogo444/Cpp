#include <iostream>
using namespace std;

int minInt(int a, int b) {
    return (a < b) ? a : b;
}

int maxInt(int a, int b) {
    return (a > b) ? a : b;
}

int main() {
    cout << "Min(5, 10) = " << minInt(5, 10) << endl;
    cout << "Max(5, 10) = " << maxInt(5, 10) << endl;
    return 0;
}
