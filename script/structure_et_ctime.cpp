#include <iostream>
#include <ctime>
using namespace std;

int main() {
    int age;
    cout << "Entrez votre age : ";
    cin >> age;

    time_t t = time(0);
    tm* now = localtime(&t);

    int anneeActuelle = now->tm_year + 1900;
    int anneeNaissance = anneeActuelle - age;

    cout << "Vous etes probablement ne en " << anneeNaissance << endl;
    return 0;
}
