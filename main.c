#include <stdio.h>
#include "interface.h"
#include "produits.h"
#include "ventes_fichier.h"

/* ============================================================================
   PROJET LANGAGE C (S3) — SYSTEME DE GESTION DE STOCK POUR PETITE BOUTIQUE
   Faculte des Sciences de Tetouan - Universite Abdelmalek Essaadi
   Realise par : Abarghache Mohamed Reda (Membre 1)
                 Zekhnini Mohamed Amine  (Membre 2)
   Encadre par : Pr. Yassir SAMADI
   ============================================================================ */

int main() {
    // Tableaux paralleles pour les produits (Chapitres 3 et 5)
    int id[MAX];
    char nom[MAX][TAILLE_NOM];
    float prix[MAX];
    int qte[MAX];
    int n = 0;

    // Tableaux paralleles pour les ventes
    int v_id[MAX_VENTES];
    int v_qte[MAX_VENTES];
    float v_tot[MAX_VENTES];
    int nb_v = 0;

    int choix;

    // Chargement automatique des fichiers au demarrage (Chapitre 10)
    chargerDonnees(id, nom, prix, qte, &n, v_id, v_qte, v_tot, &nb_v);

    do {
        effacerEcran();
        printf("+==========================================================+\n");
        printf("|         SYSTEME DE GESTION DE STOCK - BOUTIQUE           |\n");
        printf("|    FS Tetouan (S3)  |  Encadre par Pr. Yassir SAMADI     |\n");
        printf("+==========================================================+\n");
        printf("| Produits: %-3d | Unites: %-4d | Alertes: %-2d | CA:%7.2f |\n",
               n, calculerTotalUnites(qte, n), compterAlertes(qte, n),
               chiffreAffairesRec(v_tot, nb_v));
        printf("+==========================================================+\n");
        printf("|  [ PRODUITS & STOCK ]                                    |\n");
        printf("|   1. Ajouter un nouveau produit                          |\n");
        printf("|   2. Afficher le catalogue complet                       |\n");
        printf("|   3. Rechercher un produit par nom                       |\n");
        printf("|   4. Modifier un produit (nom / prix)                    |\n");
        printf("|   5. Gerer le stock (ajouter / retirer)                  |\n");
        printf("|   6. Afficher les alertes de stock faible                |\n");
        printf("|   7. Supprimer un produit                                |\n");
        printf("|   8. Trier les produits par prix croissant               |\n");
        afficherLigne();
        printf("|  [ VENTES, STATISTIQUES & FICHIERS ]                     |\n");
        printf("|   9. Effectuer une vente                                 |\n");
        printf("|  10. Afficher l'historique des ventes                    |\n");
        printf("|  11. Statistiques completes de la boutique               |\n");
        printf("|  12. Sauvegarder les donnees maintenant                  |\n");
        afficherLigne();
        printf("|   0. Sauvegarder et Quitter                              |\n");
        printf("+==========================================================+\n");
        printf("  Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                effacerEcran();
                ajouterProduit(id, nom, prix, qte, &n);
                pauseEcran();
                break;
            case 2:
                effacerEcran();
                afficherProduits(id, nom, prix, qte, n);
                pauseEcran();
                break;
            case 3:
                effacerEcran();
                rechercherParNom(id, nom, prix, qte, n);
                pauseEcran();
                break;
            case 4:
                effacerEcran();
                modifierProduit(id, nom, prix, n);
                pauseEcran();
                break;
            case 5:
                effacerEcran();
                gererStock(id, nom, qte, n);
                pauseEcran();
                break;
            case 6:
                effacerEcran();
                afficherAlertes(id, nom, qte, n);
                pauseEcran();
                break;
            case 7:
                effacerEcran();
                supprimerProduit(id, nom, prix, qte, &n);
                pauseEcran();
                break;
            case 8:
                effacerEcran();
                trierParPrix(id, nom, prix, qte, n);
                pauseEcran();
                break;
            case 9:
                effacerEcran();
                effectuerVente(id, nom, prix, qte, n, v_id, v_qte, v_tot, &nb_v);
                pauseEcran();
                break;
            case 10:
                effacerEcran();
                afficherVentes(v_id, v_qte, v_tot, nb_v);
                pauseEcran();
                break;
            case 11:
                effacerEcran();
                afficherStatistiques(id, nom, prix, qte, n, v_tot, nb_v);
                pauseEcran();
                break;
            case 12:
                sauvegarderDonnees(id, nom, prix, qte, n, v_id, v_qte, v_tot, nb_v);
                printf("\n[OK] Donnees sauvegardees dans produits.txt et ventes.txt !\n");
                pauseEcran();
                break;
            case 0:
                sauvegarderDonnees(id, nom, prix, qte, n, v_id, v_qte, v_tot, nb_v);
                printf("\n[OK] Donnees sauvegardees. Au revoir !\n");
                break;
            default:
                printf("\n[ERREUR] Choix invalide. Veuillez reessayer.\n");
                pauseEcran();
        }
    } while (choix != 0);

    return 0;
}
