#include <stdio.h>
#include <string.h>
#include "produits.h"
#include "interface.h"

/* ============================================================================
   MODULE PRODUITS & STOCK — Membre 1 : Abarghache Mohamed Reda
   ============================================================================ */

// 1. Recherche sequentielle par ID (Chapitre 4) : retourne l'indice ou -1
int chercherParId(int id[], int n, int x) {
    int i;
    for (i = 0; i < n; i++) {
        if (id[i] == x)
            return i;
    }
    return -1;
}

// 2. Compte le nombre de produits en stock faible (pour le tableau de bord)
int compterAlertes(int qte[], int n) {
    int i, nb = 0;
    for (i = 0; i < n; i++) {
        if (qte[i] <= SEUIL_ALERTE)
            nb++;
    }
    return nb;
}

// 3. Ajouter un produit avec passage par adresse *n (Chapitres 5 et 8)
void ajouterProduit(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int *n) {
    int x, q;
    float p;
    char tmp[TAILLE_NOM];

    afficherTitre("AJOUTER UN NOUVEAU PRODUIT");

    if (*n >= MAX) {
        printf("\n[ERREUR] L'inventaire est plein (maximum %d produits) !\n", MAX);
        return;
    }

    printf("  ID du produit (entier)            : ");
    scanf("%d", &x);

    if (chercherParId(id, *n, x) != -1) {
        printf("\n[ERREUR] Un produit avec l'ID %d existe deja !\n", x);
        return;
    }

    printf("  Nom (sans espace, ex: Lait_Frais) : ");
    scanf("%49s", tmp);

    printf("  Prix unitaire (DH)                : ");
    scanf("%f", &p);

    printf("  Quantite initiale en stock        : ");
    scanf("%d", &q);

    if (p < 0 || q < 0) {
        printf("\n[ERREUR] Le prix et la quantite doivent etre positifs !\n");
        return;
    }

    id[*n] = x;
    strcpy(nom[*n], tmp);
    prix[*n] = p;
    qte[*n] = q;
    (*n)++;

    printf("\n[OK] Produit \"%s\" ajoute avec succes !\n", tmp);
}

// 4. Afficher le catalogue formate + statut OK / ALERTE (Chapitres 2 et 3)
void afficherProduits(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n) {
    int i;
    afficherTitre("CATALOGUE DES PRODUITS");

    if (n == 0) {
        printf("\n  Aucun produit enregistre dans l'inventaire.\n");
        return;
    }

    printf("| %-5s | %-18s | %-10s | %-5s | %-8s |\n",
           "ID", "Nom", "Prix (DH)", "Qte", "Statut");
    afficherLigne();

    for (i = 0; i < n; i++) {
        printf("| %-5d | %-18s | %10.2f | %5d | %-8s |\n",
               id[i], nom[i], prix[i], qte[i],
               (qte[i] <= SEUIL_ALERTE) ? "ALERTE!" : "OK");
    }
    afficherLigne();
    printf("  Total : %d produit(s)  |  Seuil d'alerte : <= %d unites\n", n, SEUIL_ALERTE);
}

// 5. Afficher uniquement les produits en alerte de stock faible (Chapitres 2 et 3)
void afficherAlertes(int id[], char nom[][TAILLE_NOM], int qte[], int n) {
    int i, trouve = 0;
    afficherTitre("ALERTES DE STOCK FAIBLE");

    for (i = 0; i < n; i++) {
        if (qte[i] <= SEUIL_ALERTE) {
            if (trouve == 0) {
                printf("| %-6s | %-22s | %-10s | %-10s |\n",
                       "ID", "Nom du produit", "Stock", "Action");
                afficherLigne();
            }
            printf("| %-6d | %-22s | %10d | %-10s |\n",
                   id[i], nom[i], qte[i], "COMMANDER");
            trouve = 1;
        }
    }

    if (trouve == 0) {
        printf("\n  [OK] Tous les produits disposent d'un stock suffisant (> %d).\n", SEUIL_ALERTE);
    } else {
        afficherLigne();
    }
}

// 6. Rechercher un produit par nom avec strcmp() (Chapitre 5)
void rechercherParNom(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n) {
    char cible[TAILLE_NOM];
    int i, trouve = 0;

    afficherTitre("RECHERCHER UN PRODUIT PAR NOM");
    printf("  Entrez le nom exact du produit : ");
    scanf("%49s", cible);

    for (i = 0; i < n; i++) {
        if (strcmp(nom[i], cible) == 0) {
            printf("\n");
            afficherLigne();
            printf("|  ID                : %-34d |\n", id[i]);
            printf("|  Nom               : %-34s |\n", nom[i]);
            printf("|  Prix              : %-30.2f DH  |\n", prix[i]);
            printf("|  Quantite en stock : %-34d |\n", qte[i]);
            printf("|  Etat              : %-34s |\n",
                   (qte[i] <= SEUIL_ALERTE) ? "STOCK FAIBLE" : "SUFFISANT");
            afficherLigne();
            trouve = 1;
            break;
        }
    }

    if (trouve == 0)
        printf("\n[INFO] Aucun produit trouve avec le nom \"%s\".\n", cible);
}

// 7. Modifier le nom et le prix d'un produit avec strcpy() (Chapitre 5)
void modifierProduit(int id[], char nom[][TAILLE_NOM], float prix[], int n) {
    int x, pos;
    float np;
    char nouveau_nom[TAILLE_NOM];

    afficherTitre("MODIFIER UN PRODUIT");
    printf("  Entrez l'ID du produit a modifier : ");
    scanf("%d", &x);

    pos = chercherParId(id, n, x);
    if (pos == -1) {
        printf("\n[ERREUR] Produit introuvable.\n");
        return;
    }

    printf("\n  Actuel -> Nom : %s | Prix : %.2f DH\n", nom[pos], prix[pos]);
    printf("  Nouveau nom (sans espace) : ");
    scanf("%49s", nouveau_nom);
    printf("  Nouveau prix (DH)         : ");
    scanf("%f", &np);

    if (np < 0) {
        printf("\n[ERREUR] Le prix ne peut pas etre negatif. Modification annulee.\n");
        return;
    }

    strcpy(nom[pos], nouveau_nom);
    prix[pos] = np;
    printf("\n[OK] Produit mis a jour avec succes !\n");
}

// 8. Reapprovisionner (+) ou retirer (-) du stock (Chapitres 2 et 3)
void gererStock(int id[], char nom[][TAILLE_NOM], int qte[], int n) {
    int x, pos, op, val;

    afficherTitre("GESTION DU STOCK (ENTREE / SORTIE)");
    printf("  Entrez l'ID du produit : ");
    scanf("%d", &x);

    pos = chercherParId(id, n, x);
    if (pos == -1) {
        printf("\n[ERREUR] Produit introuvable.\n");
        return;
    }

    printf("\n  Produit : %s  |  Stock actuel : %d unites\n", nom[pos], qte[pos]);
    printf("  1. Ajouter du stock (reapprovisionner)\n");
    printf("  2. Retirer du stock\n");
    printf("  Votre choix : ");
    scanf("%d", &op);

    if (op != 1 && op != 2) {
        printf("\n[ERREUR] Option invalide.\n");
        return;
    }

    printf("  Quantite : ");
    scanf("%d", &val);

    if (val <= 0) {
        printf("\n[ERREUR] La quantite doit etre strictement positive.\n");
        return;
    }

    if (op == 1) {
        qte[pos] += val;
        printf("\n[OK] Stock augmente ! Nouveau stock : %d unites.\n", qte[pos]);
    } else {
        if (val > qte[pos]) {
            printf("\n[ERREUR] Stock insuffisant (%d disponibles) !\n", qte[pos]);
            return;
        }
        qte[pos] -= val;
        printf("\n[OK] Stock diminue ! Quantite restante : %d unites.\n", qte[pos]);
        if (qte[pos] <= SEUIL_ALERTE)
            printf("[ALERTE] Le produit %s est en stock faible !\n", nom[pos]);
    }
}

// 9. Suppression par decalage a gauche dans les 4 tableaux (Chapitres 3, 5 et 8)
void supprimerProduit(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int *n) {
    int x, pos, i;

    afficherTitre("SUPPRIMER UN PRODUIT");
    printf("  Entrez l'ID du produit a supprimer : ");
    scanf("%d", &x);

    pos = chercherParId(id, *n, x);
    if (pos == -1) {
        printf("\n[ERREUR] Produit introuvable.\n");
        return;
    }

    for (i = pos; i < *n - 1; i++) {
        id[i] = id[i + 1];
        strcpy(nom[i], nom[i + 1]);
        prix[i] = prix[i + 1];
        qte[i] = qte[i + 1];
    }
    (*n)--;

    printf("\n[OK] Produit supprime avec succes !\n");
}

// 10. Tri par selection par prix croissant (Chapitre 4 : Algorithmes de tri)
void trierParPrix(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n) {
    int i, j, pmin, tmp_i;
    float tmp_f;
    char tmp_s[TAILLE_NOM];

    if (n <= 1) {
        afficherTitre("TRI PAR PRIX CROISSANT");
        printf("\n  Pas assez de produits pour effectuer un tri.\n");
        return;
    }

    for (i = 0; i < n - 1; i++) {
        pmin = i;
        for (j = i + 1; j < n; j++) {
            if (prix[j] < prix[pmin])
                pmin = j;
        }
        if (i != pmin) {
            tmp_i = id[i];   id[i] = id[pmin];     id[pmin] = tmp_i;
            strcpy(tmp_s, nom[i]); strcpy(nom[i], nom[pmin]); strcpy(nom[pmin], tmp_s);
            tmp_f = prix[i]; prix[i] = prix[pmin]; prix[pmin] = tmp_f;
            tmp_i = qte[i];  qte[i] = qte[pmin];   qte[pmin] = tmp_i;
        }
    }

    printf("\n[OK] Tri par selection effectue (prix croissant) !\n");
    afficherProduits(id, nom, prix, qte, n);
}
