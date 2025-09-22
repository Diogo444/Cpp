#include <iostream>
using namespace std;

int main() {
    cout << "Nombres pairs de 0 a 400 :" << endl;
    for (int i = 0; i <= 400; i += 2) {
        cout << i << " ";
    }
    cout << endl;

    cout << "Nombres impairs de 1 a 401 :" << endl;
    for (int i = 1; i <= 401; i += 2) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}
