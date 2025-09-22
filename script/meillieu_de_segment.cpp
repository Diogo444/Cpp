#include <iostream>
using namespace std;

void milieu(double xA, double yA, double xB, double yB) {
    double xM = (xA + xB) / 2.0;
    double yM = (yA + yB) / 2.0;
    cout << "Le milieu est : (" << xM << ", " << yM << ")" << endl;
}

int main() {
    milieu(0, 0, 4, 4);
    return 0;
}
