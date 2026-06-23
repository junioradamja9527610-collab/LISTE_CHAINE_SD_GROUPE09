#ifndef POLYNOME_H
#define POLYNOME_H

// Structure d'un maillon de la liste chaînée
typedef struct Monome {
    int coeff;
    int degre;
    struct Monome* suivant;
} Monome, *Polynome;

// Fonctions de gestion de la liste (passage par pointeur de pointeur)
Polynome creer_monome(int coeff, int degre);
void inserer_terme(Polynome* adresse_liste, int coeff, int degre);
void afficher_polynome(Polynome p);
void detruire_polynome(Polynome* adresse_liste);

// Fonctions de calcul
Polynome additionner_polynomes(Polynome p1, Polynome p2);
Polynome soustraire_polynomes(Polynome p1, Polynome p2);

#endif
