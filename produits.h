#ifndef PRODUITS_H
#define PRODUITS_H

#define MAX 200
#define TAILLE_NOM 50
#define SEUIL_ALERTE 5

int chercherParId(int id[], int n, int x);
int compterAlertes(int qte[], int n);
void ajouterProduit(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int *n);
void afficherProduits(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n);
void afficherAlertes(int id[], char nom[][TAILLE_NOM], int qte[], int n);
void rechercherParNom(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n);
void modifierProduit(int id[], char nom[][TAILLE_NOM], float prix[], int n);
void gererStock(int id[], char nom[][TAILLE_NOM], int qte[], int n);
void supprimerProduit(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int *n);
void trierParPrix(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n);

#endif
