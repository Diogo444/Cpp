#include <iostream>
#include <ctime>
using namespace std;

int main() {
    int jour, mois, annee;
    cout << "Entrez votre date de naissance (jour mois annee) : ";
    cin >> jour >> mois >> annee;

    tm naissance = {};
    naissance.tm_mday = jour;
    naissance.tm_mon = mois - 1;
    naissance.tm_year = annee - 1900;

    time_t tNaissance = mktime(&naissance);
    time_t tActuel = time(0);

    double secondes = difftime(tActuel, tNaissance);
    double jours = secondes / 86400.0;

    cout << "Vous avez environ " << secondes << " secondes (" << jours << " jours)." << endl;
    return 0;
}
