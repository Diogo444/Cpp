#include <iostream>
using namespace std;

int main() {
    int largeur, longueur, aire;
    int ancienneLargeur = -1, ancienneLongueur = -1;

    while (true) {
        cout << "Entrez la largeur : ";
        cin >> largeur;
        cout << "Entrez la longueur : ";
        cin >> longueur;

        if (largeur != ancienneLargeur || longueur != ancienneLongueur) {
            aire = largeur * longueur;
            cout << "L'aire du rectangle est : " << aire << endl;
            ancienneLargeur = largeur;
            ancienneLongueur = longueur;
        } else {
            cout << "Dimensions identiques, pas de recalcul." << endl;
        }
    }
    return 0;
}
