#include <iostream>
using namespace std;

short valeurAbsolue(short n) {
    return (n < 0) ? -n : n;
}

int main() {
    cout << "Valeur absolue de -12 = " << valeurAbsolue(-12) << endl;
    return 0;
}
