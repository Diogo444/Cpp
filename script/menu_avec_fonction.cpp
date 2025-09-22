#include <iostream>
using namespace std;

void affichage() {
    cout << "----------------------------" << endl;
    cout << "Menu :" << endl;
    cout << "1 - Option 1" << endl;
    cout << "2 - Option 2" << endl;
    cout << "3 - Option 3" << endl;
    cout << "0 - Quitter" << endl;
    cout << "----------------------------" << endl;
}

int saisie() {
    int choix;
    cout << "Votre choix : ";
    cin >> choix;
    return choix;
}

int main() {
    int choix;
    do {
        affichage();
        choix = saisie();

        switch (choix) {
            case 1: cout << "Vous avez choisi l'option 1" << endl; break;
            case 2: cout << "Vous avez choisi l'option 2" << endl; break;
            case 3: cout << "Vous avez choisi l'option 3" << endl; break;
            case 0: cout << "Fin du programme." << endl; break;
            default: cout << "Choix invalide !" << endl; break;
        }
    } while (choix != 0);

    return 0;
}
