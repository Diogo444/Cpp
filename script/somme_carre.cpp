#include <iostream>
using namespace std;

int sommeCarres(int n) {
    int somme = 0;
    for (int i = 1; i <= n; i++) {
        somme += i * i;
    }
    return somme;
}

int main() {
    cout << "Somme des carres des 5 premiers entiers : " << sommeCarres(5) << endl;
    return 0;
}
