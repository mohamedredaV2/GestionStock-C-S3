#include <stdio.h>
#include <stdlib.h>
#include "interface.h"

// Nettoie la console (cls sur Windows / Code::Blocks, clear sur Linux/Mac)
void effacerEcran() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Affiche une ligne de separation simple
void afficherLigne() {
    printf("+----------------------------------------------------------+\n");
}

// Affiche un titre encadre en haut de chaque section
void afficherTitre(char titre[]) {
    printf("\n+==========================================================+\n");
    printf("|  %-54s  |\n", titre);
    printf("+==========================================================+\n");
}

// Attend que l'utilisateur appuie sur Entree avant de revenir au menu
void pauseEcran() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    printf("\nAppuyez sur Entree pour revenir au menu...");
    getchar();
}
