#include <iostream>
using namespace std;

int main() {
    int nombre_1, nombre_2, operation;
    std::cout << "Entre un 1er nombre : ";
    cin >> nombre_1;
    cout << "Entre en 2ième nombre : ";
    cin >> nombre_2;

    int choix;
    cout << "1. Addition" << endl;
    cout << "2. soustraction" << endl;
    cout << "3. Multiplication" << endl;
    cout << "4. Division" << endl;
    cout << "Choisir une opération ; ";
    cin >> choix;
    

    char operateur;

    if (choix == 1) {
        operation = nombre_1 + nombre_2;
        operateur = '+';
    } else if (choix == 2){
        operation = nombre_1 - nombre_2;
        operateur = '-';
    } else if (choix == 3){
        operation = nombre_1 * nombre_2;
        operateur = '*';
    } else if (choix == 4){
        operation = nombre_1 / nombre_2;
        operateur = '/';
    }

    cout << "le résultat de " << nombre_1 << operateur << nombre_2 << " = " << operation << endl;
    return 0;
}