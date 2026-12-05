#include <stdio.h>
#include "ventes_fichier.h"
#include "interface.h"

/* ============================================================================
   MODULE VENTES, STATISTIQUES & FICHIERS — Membre 2 : Zekhnini Mohamed Amine
   ============================================================================ */

// 1. Effectuer une vente, deduire le stock et alerter si besoin (Ch. 2, 3, 8)
void effectuerVente(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n,
                    int v_id[], int v_qte[], float v_tot[], int *nb_v) {
    int x, pos, q;
    float total;

    afficherTitre("ENREGISTRER UNE VENTE");

    if (*nb_v >= MAX_VENTES) {
        printf("\n[ERREUR] Historique des ventes plein (maximum %d).\n", MAX_VENTES);
        return;
    }

    printf("  ID du produit a vendre : ");
    scanf("%d", &x);

    pos = chercherParId(id, n, x);
    if (pos == -1) {
        printf("\n[ERREUR] Produit introuvable.\n");
        return;
    }

    printf("\n  Produit : %s | Prix : %.2f DH | Disponible : %d\n",
           nom[pos], prix[pos], qte[pos]);
    printf("  Quantite a vendre : ");
    scanf("%d", &q);

    if (q <= 0 || q > qte[pos]) {
        printf("\n[ERREUR] Quantite invalide ou stock insuffisant !\n");
        return;
    }

    qte[pos] -= q;
    total = q * prix[pos];

    v_id[*nb_v] = x;
    v_qte[*nb_v] = q;
    v_tot[*nb_v] = total;
    (*nb_v)++;

    printf("\n[OK] Vente validee ! Montant a payer : %.2f DH\n", total);
    if (qte[pos] <= SEUIL_ALERTE) {
        printf("[ALERTE] Stock faible pour %s (%d unite(s) restante(s)) !\n",
               nom[pos], qte[pos]);
    }
}

// 2. Afficher l'historique des ventes dans un tableau formate (Chapitre 3)
void afficherVentes(int v_id[], int v_qte[], float v_tot[], int nb_v) {
    int i;
    afficherTitre("HISTORIQUE DES VENTES");

    if (nb_v == 0) {
        printf("\n  Aucune vente enregistree pour le moment.\n");
        return;
    }

    printf("| %-6s | %-14s | %-12s | %-15s |\n",
           "No.", "ID Produit", "Qte Vendue", "Total (DH)");
    afficherLigne();

    for (i = 0; i < nb_v; i++) {
        printf("| %-6d | %-14d | %12d | %15.2f |\n",
               i + 1, v_id[i], v_qte[i], v_tot[i]);
    }
    afficherLigne();
    printf("  Chiffre d'affaires total : %.2f DH\n", chiffreAffairesRec(v_tot, nb_v));
}

// 3. Calcul recursif du chiffre d'affaires (Chapitre 9 : Fonctions recursives)
float chiffreAffairesRec(float v_tot[], int nb_v) {
    // Cas de base : aucune vente restante
    if (nb_v == 0)
        return 0.0f;
    // Cas recursif : derniere vente + somme des (nb_v - 1) precedentes
    return v_tot[nb_v - 1] + chiffreAffairesRec(v_tot, nb_v - 1);
}

// 4. Parcours du tableau avec un pointeur p++ (Chapitre 7 : Pointeurs)
int calculerTotalUnites(int *qte, int n) {
    int *p;
    int total = 0;
    for (p = qte; p < qte + n; p++) {
        total += *p;
    }
    return total;
}

// 5. Bilan complet : pointeurs *(prix + i), Min/Max et CA recursif (Ch. 4, 7, 9)
void afficherStatistiques(int id[], char nom[][TAILLE_NOM], float *prix,
                          int *qte, int n, float v_tot[], int nb_v) {
    int i, pos_max = 0, pos_min = 0;
    int total_unites = calculerTotalUnites(qte, n);
    float valeur_stock = 0.0f;
    float ca = chiffreAffairesRec(v_tot, nb_v);

    // Formalisme pointeur *(prix + i) et *(qte + i) + recherche Min et Max
    for (i = 0; i < n; i++) {
        valeur_stock += (*(prix + i)) * (*(qte + i));
        if (prix[i] > prix[pos_max])
            pos_max = i;
        if (prix[i] < prix[pos_min])
            pos_min = i;
    }

    afficherTitre("STATISTIQUES DE LA BOUTIQUE");
    printf("|  Nombre de produits enregistres : %-22d |\n", n);
    printf("|  Total des unites en stock      : %-22d |\n", total_unites);
    printf("|  Produits en alerte (<= %d)      : %-22d |\n", SEUIL_ALERTE, compterAlertes(qte, n));
    printf("|  Valeur totale de l'inventaire  : %-18.2f DH  |\n", valeur_stock);
    afficherLigne();
    printf("|  Nombre de ventes effectuees    : %-22d |\n", nb_v);
    printf("|  Chiffre d'affaires total       : %-18.2f DH  |\n", ca);
    afficherLigne();

    if (n > 0) {
        printf("  Produit le plus cher  : %s (ID %d) -> %.2f DH\n",
               nom[pos_max], id[pos_max], prix[pos_max]);
        printf("  Produit le moins cher : %s (ID %d) -> %.2f DH\n",
               nom[pos_min], id[pos_min], prix[pos_min]);
    }
}

// 6. Sauvegarde dans produits.txt et ventes.txt (Chapitre 10 : Les fichiers)
void sauvegarderDonnees(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n,
                        int v_id[], int v_qte[], float v_tot[], int nb_v) {
    int i;
    FILE *f = fopen("produits.txt", "w");
    if (f == NULL) {
        fprintf(stderr, "[ERREUR] Impossible d'ouvrir produits.txt en ecriture.\n");
        return;
    }
    for (i = 0; i < n; i++) {
        fprintf(f, "%d %s %.2f %d\n", id[i], nom[i], prix[i], qte[i]);
    }
    fclose(f);

    f = fopen("ventes.txt", "w");
    if (f == NULL) {
        fprintf(stderr, "[ERREUR] Impossible d'ouvrir ventes.txt en ecriture.\n");
        return;
    }
    for (i = 0; i < nb_v; i++) {
        fprintf(f, "%d %d %.2f\n", v_id[i], v_qte[i], v_tot[i]);
    }
    fclose(f);
}

// 7. Chargement automatique au demarrage (Chapitre 10 : Les fichiers)
void chargerDonnees(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int *n,
                    int v_id[], int v_qte[], float v_tot[], int *nb_v) {
    FILE *f = fopen("produits.txt", "r");
    *n = 0;
    if (f != NULL) {
        while (*n < MAX && fscanf(f, "%d %49s %f %d",
                                  &id[*n], nom[*n], &prix[*n], &qte[*n]) == 4) {
            (*n)++;
        }
        fclose(f);
    }

    f = fopen("ventes.txt", "r");
    *nb_v = 0;
    if (f != NULL) {
        while (*nb_v < MAX_VENTES && fscanf(f, "%d %d %f",
                                            &v_id[*nb_v], &v_qte[*nb_v], &v_tot[*nb_v]) == 3) {
            (*nb_v)++;
        }
        fclose(f);
    }
}
