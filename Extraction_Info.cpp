/*Auteurs : Simeone Stellato IFT1166A, Hiver 2025
           Priscelle Musangu      IFT1166A, Hiver 2025
********************************************
  But : Gestionnaire de données à partir d'un fichier text.
********************************************
  Dernière mise à jour : 07/02/2025
********************************************
*/

#include <iostream>  
#include <iomanip>   
#include <fstream>   

using namespace std;   
      
void lireRemplir(const char nomALire[], int numero[], char sexe[], float taille[], float poids[], int * p) {   
       const float PIED_EN_METRE = 0.3048,
                   LIVRE_EN_KG = 0.454;
       int nbPieds, nbPouces, nbLivres;
   
        ifstream  aLire (nomALire, ios::in); // localiser et ouvrir pour la lecture
		   	   
	    int n = 0; // initialiser le compteur
				
	while (aLire >> sexe[n] >> numero[n] >> nbPieds >> nbPouces >> nbLivres) {
               taille[n] = (nbPieds + nbPouces /12.0) * PIED_EN_METRE;
               poids[n]  = nbLivres * LIVRE_EN_KG ;                                
               n++;
		}
		aLire.close();   
		*p = n ;
	}
	
//Fonction pour le numéro 1 qui va afficher les données des 4 tableaux sans les trier.
void lecture_Affiche(int numero[], char sexe[], float taille[], float poids[], int nbPers) {
		for (int i = 0; i < nbPers; i++){
		  cout << numero[i] << setw(4) << " " << sexe[i] << setw(4) << " " << taille[i] << setprecision(2)  << " " 
		  << setw(4) << poids[i] << setprecision(2) << setw(4) << endl;
	}
}
	
//Fonction pour le numéro 2 qui va chercher les informations des 3 personnes demandés.
void rechercheAffichage(int numero[], char sexe[], float taille[], float poids[], int nbPers, int chercher[], int tailleChercher) {
    for(int j = 0; j < tailleChercher; j++) {
        bool trouve = false;
        for(int i = 0; i < nbPers; i++) {
            if (numero[i] == chercher[j]) {
                cout << numero[i] << setw(4) << " " << sexe[i] << setw(4) << " " << poids[i] << setprecision(2) << " "
                     << setw(4) << taille[i] << setprecision(2) << setw(4) << " " << endl;
                trouve = true;
                break;
            }
        }
        if (!trouve) {
            cout << "Numero " << chercher[j] << " non trouve." << endl;
        }
    }
}

//Fonction pour le numéro 3 qui afficher les informations de la personne avec la plus grande taille et le poids le plus lourd
template <class T> 
int valeursMax(T tab[], int nbPers, T &maxi) {
    int indiceMax = 0;
    maxi = tab[0];
    
    for (int j = 1; j < nbPers; j++) { 
        if (tab[j] > maxi) {
            maxi = tab[j];
            indiceMax = j;
        }
    }	
    return indiceMax;
}

void afficherPersonne(int index, int numero[], char sexe[], float taille[], float poids[]) {
    cout << "Numero: " << numero[index] << ", Sexe: " << sexe[index]
         << ", Taille: " << fixed << setprecision(2) << taille[index] << " m"
         << ", Poids: " << fixed << setprecision(2) << poids[index] << " kg" << endl;
}

/*4. calculer et afficher a) la taille moyenne des femmes b) le poids moyen des hommes*/
float moyenne(float tab[], char sexe[], int nbPers, char b) {
    float somme = 0.0;  
    int compteur = 0;

    for (int j = 0; j < nbPers; j++) {
        if (sexe[j] == b) {
            somme += tab[j];
            compteur++;
        }
    }
    return somme / compteur;  
}

//Fonction pour le numero 5 qui va trier et classer le tableau en croissant par numéro.
template <class T>
void permuter(T &x, T &y) {
	T tempo = x;
	x = y;
	y = tempo;
}

void trier(int numero[], char sexe[], float taille[], float poids[], int nbPers) {
	for (int i = 0; i < nbPers - 1; i++) {
		int indMin = i;
		for (int j = i + 1; j < nbPers; j++) 
		if (numero[j] < numero[indMin]) 
			indMin = j;
		if (indMin != i) {
			permuter(numero[i], numero[indMin]);
			permuter(sexe[i], sexe[indMin]);
			permuter(taille[i], taille[indMin]);
			permuter(poids[i], poids[indMin]);
		}	
	}
}

int main() {
    const int MAX_PERS = 25;
    int numero[MAX_PERS];
    char sexe[MAX_PERS];
    float taille[MAX_PERS], poids[MAX_PERS];
    int nbPers;

    lireRemplir("imp_h25.txt", numero, sexe, taille, poids, &nbPers);
    cout << "On vient de lire les informations de " << nbPers << " personnes\n\n";

// Appel de la fonction pour le numero 1.
    cout << "1) Tableau avant le tri : \n" << endl;
    cout << "Numero" << " " << "Sexe" << " " << "Taille" << " " << "Poids" << endl;
    lecture_Affiche(numero, sexe, taille, poids, nbPers);            

// Appel de la fonction pour le numero 2.
    int chercher[] = {2233, 4177, 9876};
    cout << endl << "2) Affichage des informations sur les personnes ayant les numeros 2233, 4177, 9876 : \n" <<  endl;
    cout << "Numero" << " " << "Sexe" << " " << "Taille" << " " << "Poids" << endl;
    rechercheAffichage(numero, sexe, taille, poids, nbPers, chercher, 3);
    
//Recherche des personnes ayant la plus grande taille et le plus grand poids.
    cout << endl << "3) Personne ayant la plus grande taille et le poids le plus lourd : " << endl;

    int maxTailleIndex, maxPoidsIndex;
    float maxTaille, maxPoids;

    maxTailleIndex = valeursMax(taille, nbPers, maxTaille);
    cout << "\nLa personne la plus grande est : " << endl;
    afficherPersonne(maxTailleIndex, numero, sexe, taille, poids);

    maxPoidsIndex = valeursMax(poids, nbPers, maxPoids);
    cout << "\nLa personne la plus lourde est : " << endl;
    afficherPersonne(maxPoidsIndex, numero, sexe, taille, poids);

//4.a) Calcul et affichage de la taille moyenne des femmes
    float valeursTailleM = moyenne(taille, sexe, nbPers, 'F');
    
    cout << "\n4) La taille moyenne des femmes et le poids moyen des hommes" << endl;
    cout << "\nLa taille moyenne des femmes est : " << fixed << setprecision(2) << valeursTailleM << " metres" << endl;

//4.b) Calcul et affichage du poids moyen des hommes
   float valeursPoidsM = moyenne(poids, sexe, nbPers, 'M');
   cout << "Le poids moyen des hommes est : " << fixed << setprecision(2) << valeursPoidsM << " kg" << endl;
 
//5) Appel de la fonction qui va trier les 4 tableaux.
   cout << "\n5) Les 4 tableaux apres le tri" << endl;
   cout << "\nNumero" << " " << "Sexe" << " " << "Taille" << " " << "Poids" << endl;
   trier(numero, sexe, taille, poids, nbPers);
   lecture_Affiche(numero, sexe, taille, poids, nbPers); 
   
//6) Appel de la fonction pour le numero 6
   cout << "\n6)  Affichage des informations sur les personnes ayant les numeros 2233, 4177, 9876 : " <<  endl; 
   cout << "\nNumero" << " " << "Sexe" << " " << "Taille" << " " << "Poids" << endl;
   rechercheAffichage(numero, sexe, taille, poids, nbPers, chercher, 3);
   
return 0;
}
/*Exécution :
On vient de lire les informations de 20 personnes

1) Tableau avant le tri :

NumeroSexeTaillePoids
2187  F  81.72 1.7
4148  M  84 1.8
2233  M  85 1.9
4433  M  58 1.5
2108  F  75 1.8
4100  F  54 1.7
2176  F  85 1.9
5423  M  67 1.8
4169  M  56 1.7
4177  F  63 1.8
2879  M  87 1.9
5477  F  67 1.8
4869  M  74 1.6
4354  M  77 1.7
2235  M  86 1.9
5444  M  69 1.8
4198  F  57 1.8
5678  M  86  2
1357  F  70 1.7
3498  F  61 1.5

2) Affichage des informations sur les personnes ayant les numeros 2233, 4177, 9876 :

Numero Sexe  Taille Poids
2233  M  85 1.9
4177  F  63 1.8
Numero 9876 non trouve.

3) Personne ayant la plus grande taille et le poids le plus lourd :

La personne la plus grande est :
Numero: 5678, Sexe: M, Taille: 2.01 m, Poids: 86.26 kg

La personne la plus lourde est :
Numero: 2879, Sexe: M, Taille: 1.88 m, Poids: 86.71 kg

4) La taille moyenne des femmes et le poids moyen des hommes

La taille moyenne des femmes est : 1.72 metres
Le poids moyen des hommes est : 75.20 kg

5) Les 4 tableaux apres le tri

NumeroSexeTaillePoids
1357  F  70.37 1.68
2108  F  74.91 1.80
2176  F  84.90 1.88
2187  F  81.72 1.68
2233  M  85.35 1.85
2235  M  85.81 1.88
2879  M  86.71 1.88
3498  F  61.29 1.50
4100  F  54.03 1.65
4148  M  83.99 1.80
4169  M  55.84 1.68
4177  F  62.65 1.75
4198  F  56.75 1.75
4354  M  76.73 1.68
4433  M  57.66 1.47
4869  M  73.55 1.60
5423  M  66.74 1.75
5444  M  68.55 1.78
5477  F  66.74 1.80
5678  M  86.26 2.01

6)  Affichage des informations sur les personnes ayant les numeros 2233, 4177, 9876 :

NumeroSexeTaillePoids
2233  M  85.35 1.85
4177  F  62.65 1.75
Numero 9876 non trouve.
--------------------------------
Process exited after 0.1304 seconds with return value 0
Appuyez sur une touche pour continuer...
*/
    
