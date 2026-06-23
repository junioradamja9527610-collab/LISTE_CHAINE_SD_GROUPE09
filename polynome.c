#include <stdio.h>
#include <stdlib.h>
#include "polynome.h"

// Allocation d'un monôme
Polynome creer_monome(int coeff, int degre) {
    if (coeff == 0) return NULL;
    Polynome nouveau = (Polynome)malloc(sizeof(Monome));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur d'allocation.\n");
        exit(EXIT_FAILURE);
    }
    nouveau->coeff = coeff;
    nouveau->degre = degre;
    nouveau->suivant = NULL;
    return nouveau;
}


void inserer_terme(Polynome* adresse_liste, int coeff, int degre) {
    if (coeff == 0) return;
Polynome* prec = adresse_liste;
    while (*prec != NULL && (*prec)->degre > degre) {
        prec = &((*prec)->suivant);
    }

    // Si on trouve un terme de même degré, on fusionne (termes semblables)
    if (*prec != NULL && (*prec)->degre == degre) {
        (*prec)->coeff += coeff;
        if ((*prec)->coeff == 0) { // Si le coefficient s'annule, on supprime le maillon
            Polynome temp = *prec;
            *prec = (*prec)->suivant;
            free(temp);
        }
    } else {
        // Sinon, on insère le nouveau monôme à la bonne place
        Polynome nouveau = creer_monome(coeff, degre);
        nouveau->suivant = *prec;
        *prec = nouveau; // Modifie directement le pointeur du maillon précédent (ou la tête)
    }
}

// Opération d'addition (génère une nouvelle liste)
Polynome additionner_polynomes(Polynome p1, Polynome p2) {
    Polynome res = NULL;
    Polynome c1 = p1, c2 = p2;

    while (c1 != NULL && c2 != NULL) {
        if (c1->degre > c2->degre) {
            inserer_terme(&res, c1->coeff, c1->degre);
            c1 = c1->suivant;
        } else if (c1->degre < c2->degre) {
            inserer_terme(&res, c2->coeff, c2->degre);
            c2 = c2->suivant;
        } else {
            inserer_terme(&res, c1->coeff + c2->coeff, c1->degre);
            c1 = c1->suivant;
            c2 = c2->suivant;
        }
    }
    while (c1 != NULL) {
        inserer_terme(&res, c1->coeff, c1->degre);
        c1 = c1->suivant;
    }
    while (c2 != NULL) {
        inserer_terme(&res, c2->coeff, c2->degre);
        c2 = c2->suivant;
    }
    return res;
}

// Opération de soustraction
Polynome soustraire_polynomes(Polynome p1, Polynome p2) {
    Polynome res = NULL;
    Polynome c1 = p1, c2 = p2;

    while (c1 != NULL && c2 != NULL) {
        if (c1->degre > c2->degre) {
            inserer_terme(&res, c1->coeff, c1->degre);
            c1 = c1->suivant;
        } else if (c1->degre < c2->degre) {
            inserer_terme(&res, -c2->coeff, c2->degre);
            c2 = c2->suivant;
        } else {
            inserer_terme(&res, c1->coeff - c2->coeff, c1->degre);
            c1 = c1->suivant;
            c2 = c2->suivant;
        }
    }
    while (c1 != NULL) {
        inserer_terme(&res, c1->coeff, c1->degre);
        c1 = c1->suivant;
    }
    while (c2 != NULL) {
        inserer_terme(&res, -c2->coeff, c2->degre);
        c2 = c2->suivant;
    }
    return res;
}

// Affichage textuel du polynôme
void afficher_polynome(Polynome p) {
    if (p == NULL) {
        printf("0\n");
        return;
    }
    Polynome cour = p;
    int premier = 1;
    while (cour != NULL) {
        if (!premier && cour->coeff > 0) printf("+");

        if (cour->degre == 0) {
            printf("%d", cour->coeff);
        } else if (cour->degre == 1) {
            if (cour->coeff == 1) printf("y");
            else if (cour->coeff == -1) printf("-y");
            else printf("%dy", cour->coeff);
        } else {
            if (cour->coeff == 1) printf("y^%d", cour->degre);
            else if (cour->coeff == -1) printf("-y^%d", cour->degre);
            else printf("%dy^%d", cour->coeff, cour->degre);
        }
        premier = 0;
        cour = cour->suivant;
    }
    printf("\n");
}

// Libération de la mémoire avec mise à NULL de la tête de liste
void detruire_polynome(Polynome* adresse_liste) {
    Polynome cour = *adresse_liste;
    while (cour != NULL) {
        Polynome temp = cour;
        cour = cour->suivant;
        free(temp);
    }
    *adresse_liste = NULL; // Sécurité : évite les pointeurs fous (dangling pointers)
}
