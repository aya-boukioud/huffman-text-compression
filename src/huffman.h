#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/* =========================================
   1. STRUCTURES DE DONNEES
   ========================================= */

/* Noeud de l'arbre Huffman */
typedef struct Noeud {
    unsigned char caractere;
    int frequence;
    struct Noeud *gauche;
    struct Noeud *droite;
} Noeud;

/* Tas minimum */
typedef struct TasMin {
    int taille;
    int capacite;
    Noeud **tableau;
} TasMin;


/* =========================================
   2. FONCTIONS DU TAS MINIMUM
   ========================================= */

Noeud *nouveauNoeud(unsigned char caractere, int frequence);

TasMin *creerTasMin(int capacite);

void echangerNoeuds(Noeud **a, Noeud **b);

void entasserMin(TasMin *tas, int i);

Noeud *extraireTasMin(TasMin *tas);

void insererTasMin(TasMin *tas, Noeud *noeud);

void construireTasMin(TasMin *tas);

TasMin *initialiserTasMin(Noeud **noeuds, int n);

void libererTasMin(TasMin *tas);


/* =========================================
   3. CONSTRUCTION DE L'ARBRE HUFFMAN
   ========================================= */

Noeud *construireArbreHuffman(Noeud **noeuds, int n);

void afficherArbre(Noeud *racine, int niveau);

void libererArbre(Noeud *racine);


/* =========================================
   4. GENERATION DES CODES
   ========================================= */

void genererCodes(Noeud *racine, char code[], int profondeur);


/* =========================================
   5. LECTURE ET FREQUENCES
   ========================================= */

int lireFichier(const char *nomFichier,
                unsigned char **texte,
                long *taille);

void calculerFrequences(unsigned char *texte,
                        long taille,
                        int frequences[256]);

void afficherFrequences(int frequences[256]);

Noeud **creerListeNoeuds(int frequences[256],
                         int *nombreNoeuds);


/* =========================================
   6. ENCODAGE ET SAUVEGARDE
   ========================================= */

int encoderFichier(const char *nomSortie,
                   unsigned char *texte,
                   long taille,
                   int frequences[256],
                   Noeud *racine);


/* =========================================
   7. DECODAGE ET DECOMPRESSION
   ========================================= */

int decoderFichier(const char *nomEntree,
                   const char *nomSortie);


/* =========================================
   8. COMPARAISON DES FICHIERS
   ========================================= */

int comparerFichiers(const char *fichier1,
                     const char *fichier2);

#endif


