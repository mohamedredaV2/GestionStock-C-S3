#ifndef VENTES_FICHIER_H
#define VENTES_FICHIER_H

#include "produits.h"

#define MAX_VENTES 500

void effectuerVente(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n,
                    int v_id[], int v_qte[], float v_tot[], int *nb_v);
void afficherVentes(int v_id[], int v_qte[], float v_tot[], int nb_v);
float chiffreAffairesRec(float v_tot[], int nb_v);
int calculerTotalUnites(int *qte, int n);
void afficherStatistiques(int id[], char nom[][TAILLE_NOM], float *prix,
                          int *qte, int n, float v_tot[], int nb_v);
void sauvegarderDonnees(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int n,
                        int v_id[], int v_qte[], float v_tot[], int nb_v);
void chargerDonnees(int id[], char nom[][TAILLE_NOM], float prix[], int qte[], int *n,
                    int v_id[], int v_qte[], float v_tot[], int *nb_v);

#endif
