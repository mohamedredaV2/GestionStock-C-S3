# Système de Gestion de Stock — Petite Boutique (Langage C, S3)

Mini-projet de programmation en langage C réalisé à la **Faculté des Sciences de Tétouan (Université Abdelmalek Essaâdi)**.

- **Membre 1 :** Abarghache Mohamed Reda (`produits.h` / `produits.c`)
- **Membre 2 :** Zekhnini Mohamed Amine (`ventes_fichier.h` / `ventes_fichier.c`)
- **Encadré par :** Pr. Yassir SAMADI
- **Année Universitaire :** 2026 – 2027

## Conformité 100 % avec le cours S3
Ce projet applique uniquement les notions étudiées en cours :
- **Ch. 1 & 2 :** Variables, `#define`, `if/else`, opérateur `?:`, `switch`, `for`, `while`, `do...while`
- **Ch. 3 :** Tableaux 1D et 2D (tableaux parallèles sans `struct`)
- **Ch. 4 :** Recherche séquentielle, recherche du Min/Max, **Tri par sélection**
- **Ch. 5 :** Chaînes de caractères (`<string.h>` : `strcpy`, `strcmp`)
- **Ch. 6 :** Modularité, fichiers d'en-tête `.h` / `.c` et compilation séparée
- **Ch. 7 & 8 :** Pointeurs (`*p`, `p++`, `*(prix + i)`) et passage par adresse (`*n`, `*nb_v`)
- **Ch. 9 :** Fonction récursive (`chiffreAffairesRec`)
- **Ch. 10 :** Fichiers texte (`FILE*`, `fopen`, `fprintf`, `fscanf`, `fclose`, `stderr`)

## Structure du projet
```text
GestionStock/
├── GestionStock.cbp              # Projet Code::Blocks prêt à ouvrir (F9)
├── Lancer_Programme.bat          # Compilation + exécution automatique en 1 clic (Windows)
├── Push_GitHub.bat               # Envoi automatique vers GitHub en 1 clic (Windows)
├── main.c                        # Tableau de bord en direct & menu encadré (Commun)
├── interface.h / interface.c     # Interface console simple (<stdio.h> & <stdlib.h>)
├── produits.h / produits.c       # Catalogue, stock, alertes & tri (Abarghache Mohamed Reda)
├── ventes_fichier.h / .c         # Ventes, récursivité, pointeurs & fichiers (Zekhnini Mohamed Amine)
├── Makefile                      # Compilation rapide GCC
├── .gitignore                    # Fichiers ignorés sur GitHub
└── Soutenance/
    ├── Presentation_GestionStock_S3.pptx
    └── Guide_Explication_Membres.docx
```

## Lancer le programme (2 méthodes faciles)

### Méthode 1 — Code::Blocks (Recommandé)
1. Double-cliquez sur **`GestionStock.cbp`**.
2. Appuyez sur **F9** (*Build and Run*).

### Méthode 2 — En 1 clic sur Windows
Double-cliquez simplement sur **`Lancer_Programme.bat`**.

### Méthode 3 — Terminal (GCC)
```bash
gcc -Wall -Wextra main.c interface.c produits.c ventes_fichier.c -o gestion_stock
./gestion_stock
```
