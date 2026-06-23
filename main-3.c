#include <stdio.h>
#include <stdlib.h>
#include "polynome.h"

// Saisie générique en utilisant un pointeur sur la liste originale
void saisir_polynome(Polynome* adresse_liste) {
    int n, i;
    int coeff, degre;

    printf("Combien de monômes contient votre polynôme ? ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Nombre invalide. Liste initialisée vide.\n");
        return;
    }

    printf("Entrez vos monômes au format [coefficient] [degré] :\n");
    for (i = 0; i < n; i++) {
        printf("  Monôme %d/%d : ", i + 1, n);
        if (scanf("%d %d", &coeff, &degre) == 2) {
            // On transmet directement le pointeur de pointeur
            inserer_terme(adresse_liste, coeff, degre);
        } else {
            printf("Format incorrect. Ce monôme est ignoré.\n");
            while (getchar() != '\n'); // Vide le tampon en cas d'erreur de frappe
        }
    }
}

int main() {
    // Initialisation des pointeurs de têtes à NULL (listes vides)
    Polynome P1 = NULL;
    Polynome P2 = NULL;

    printf("==================================================\n");
    printf("   CALCULATEUR GÉNÉRIQUE DE POLYNÔMES (POINTEURS) \n");
    printf("==================================================\n\n");

    // Saisie par adresse
    printf("--- SAISIE DU POLYNÔME P1 ---\n");
    saisir_polynome(&P1);
    printf("P1 validé : ");
    afficher_polynome(P1);
    printf("\n");

    printf("--- SAISIE DU POLYNÔME P2 ---\n");
    saisir_polynome(&P2);
    printf("P2 validé : ");
    afficher_polynome(P2);
    printf("\n");

    // Calculs et génération des listes résultats
    printf("--- RÉSULTATS DES OPÉRATIONS (TERMES SEMBLABLES ALIGNÉS) ---\n");

    Polynome P_somme = additionner_polynomes(P1, P2);
    printf("P1 + P2 = ");
    afficher_polynome(P_somme);

    Polynome P_diff = soustraire_polynomes(P1, P2);
    printf("P1 - P2 = ");
    afficher_polynome(P_diff);
    printf("------------------------------------------------------------\n");

    // Nettoyage de la mémoire par adresse
    detruire_polynome(&P1);
    detruire_polynome(&P2);
    detruire_polynome(&P_somme);
    detruire_polynome(&P_diff);

    return 0;
}


