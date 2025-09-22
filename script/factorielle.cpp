#include <iostream>
using namespace std;

long long factorielle(int n) {
    long long resultat = 1;
    for (int i = 1; i <= n; i++) {
        resultat *= i;
    }
    return resultat;
}

int main() {
    cout << "Factorielle de 5 = " << factorielle(5) << endl;
    return 0;
}
