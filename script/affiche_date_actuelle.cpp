#include <iostream>
#include <ctime>
using namespace std;
int main()
{
	int heure, min, sec, jour, mois, annee;
	bool heureEte;

	// OBTENTION DE LA DATE ACTUELLE
	time_t dateActuelle = time(NULL);
	
	cout << "dateActuelle : " << dateActuelle << endl;
	
	// construction de la structure :
	struct tm *maintenant = localtime(&dateActuelle);

	// mise à jour des variables :
	if (maintenant->tm_isdst > 0)
		heureEte = true;
	else // maintenant->tm_isdst < 0
		heureEte = false;

	heure = maintenant->tm_hour;
	min = maintenant->tm_min;
	sec = maintenant->tm_sec;
	jour = maintenant->tm_mday;
	mois = maintenant->tm_mon + 1;		// les mois sont donnée de 0 à 11
	annee = 1900 + maintenant->tm_year;	// les années sont données en comptant à partir de 1900 = 0	

	// Afficher la date au format jj mm aaaa
	if (jour < 10) cout << "0";
	cout << jour << " ";
	if (mois < 10) cout << "0";
	cout << mois << " " << annee << endl;
	
	return 0;
}
