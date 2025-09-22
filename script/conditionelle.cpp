#include <iostream>
using namespace std;

int main() {
    int valeur;
    cout << "Entrez une valeur entière : ";
    cin >> valeur;

    int resultat = valeur * 10;

    if (resultat > 100)
        cout << "La valeur * 10 est superieure a 100." << endl;
    else
        cout << "La valeur * 10 est inferieure ou egale a 100." << endl;

    return 0;
}
