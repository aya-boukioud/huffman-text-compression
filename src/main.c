#include <stdio.h>
#include <stdlib.h>
#include "huffman.h"

/* Chercher un fichier de test dans tests/, puis ../tests/, puis
   ../../tests/ afin que le programme fonctionne qu'il soit lance
   depuis la racine du projet ou depuis le dossier des sources */
static const char *localiserTest(const char *nom,
                                 char *chemin,
                                 size_t taille) {

    const char *dossiers[] = {"tests/", "../tests/", "../../tests/"};
    int i;

    for (i = 0; i < 3; i++) {

        snprintf(chemin, taille, "%s%s", dossiers[i], nom);

        FILE *f = fopen(chemin, "rb");

        if (f != NULL) {
            fclose(f);
            return chemin;
        }
    }

    /* Introuvable : on renvoie le premier chemin pour le message d'erreur */
    snprintf(chemin, taille, "%s%s", dossiers[0], nom);

    return chemin;
}

int main(void) {

    int choix;
    const char *nomTest = NULL;
    char cheminTest[256];
    const char *fichierSource = NULL;

    printf("========================================\n");
    printf("          PROJET HUFFMAN\n");
    printf("========================================\n");

    /* MENU DE SELECTION DES TESTS */

    printf("\n========== MENU DES TESTS ==========\n");
    printf("1. Test 1 : Un seul caractere\n");
    printf("2. Test 2 : Texte varie\n");
    printf("3. Test 3 : Texte de plusieurs lignes\n");
    printf("4. Test 4 : Fichier vide\n");
    printf("5. Test 5 : Caracteres speciaux (UTF-8, tabulation)\n");
    printf("6. Test 6 : Fichier binaire (256 valeurs d'octet)\n");
    printf("7. Test 7 : Deux caracteres seulement\n");
    printf("8. Test 8 : Gros fichier (environ 1 Mo)\n");
    printf("0. Quitter\n");
    printf("====================================\n");

    printf("\nChoisissez un test : ");

    if (scanf("%d", &choix) != 1) {
        printf("Choix invalide.\n");
        return 1;
    }

    /* SELECTION DU FICHIER */

    switch (choix) {

        case 1:
            nomTest = "test1.txt";
            break;

        case 2:
            nomTest = "test2.txt";
            break;

        case 3:
            nomTest = "test3.txt";
            break;

        case 4:
            nomTest = "test4.txt";
            break;

        case 5:
            nomTest = "test5.txt";
            break;

        case 6:
            nomTest = "test6.bin";
            break;

        case 7:
            nomTest = "test7.txt";
            break;

        case 8:
            nomTest = "test8.txt";
            break;

        case 0:
            printf("\nFin du programme.\n");
            return 0;

        default:
            printf("\nChoix invalide !\n");
            return 1;
    }

    fichierSource = localiserTest(nomTest, cheminTest, sizeof(cheminTest));

    printf("\nTest selectionne : %s\n", fichierSource);

    /* VARIABLES */

    unsigned char *texte = NULL;
    long taille = 0;

    int frequences[256];
    int nombreNoeuds = 0;

    Noeud **noeuds = NULL;
    Noeud *racine = NULL;

    char code[256];

    /* 1. LECTURE DU FICHIER */

    printf("\n=== LECTURE DU FICHIER ===\n");

    if (!lireFichier(fichierSource, &texte, &taille)) {
        printf("Impossible de lire le fichier.\n");
        return 1;
    }

    printf("Fichier lu avec succes.\n");
    printf("Taille originale : %ld octets\n", taille);

    /* 2. CALCUL DES FREQUENCES */

    printf("\n=== FREQUENCES DES CARACTERES ===\n");

    calculerFrequences(texte, taille, frequences);
    afficherFrequences(frequences);

    /* 3. CREATION DES NOEUDS */

    noeuds = creerListeNoeuds(frequences, &nombreNoeuds);

    if (taille > 0 && noeuds == NULL) {
        printf("Erreur lors de la creation des noeuds.\n");
        free(texte);
        return 1;
    }

    /* 4. CONSTRUCTION DE L'ARBRE */

    racine = construireArbreHuffman(noeuds, nombreNoeuds);

    free(noeuds);

    if (taille > 0 && racine == NULL) {
        printf("Erreur lors de la construction de l'arbre.\n");
        free(texte);
        return 1;
    }

    printf("\n=== ARBRE HUFFMAN CONSTRUIT ===\n\n");

    if (racine != NULL) {
        afficherArbre(racine, 0);
        printf("\nFrequence totale : %d\n", racine->frequence);
    }

    /* 5. GENERATION DES CODES */

    printf("\n=== CODES HUFFMAN ===\n\n");

    if (racine != NULL) {
        genererCodes(racine, code, 0);
    }

    /* 6. ENCODAGE */

    printf("\n=== ENCODAGE ===\n");

    if (!encoderFichier(
            "compressed.bin",
            texte,
            taille,
            frequences,
            racine)) {

        printf("Erreur pendant l'encodage.\n");
        libererArbre(racine);
        free(texte);
        return 1;
    }

    /* 7. DECOMPRESSION */

    printf("\n=== DECOMPRESSION ===\n");

    if (!decoderFichier(
            "compressed.bin",
            "decompressed.txt")) {

        printf("Erreur pendant la decompression.\n");
        libererArbre(racine);
        free(texte);
        return 1;
    }

    /* 8. VERIFICATION */

    printf("\n=== VERIFICATION DU RESULTAT ===\n");

    if (comparerFichiers(
            fichierSource,
            "decompressed.txt")) {

        printf("Les deux fichiers sont identiques !\n");
        printf("Compression et decompression correctes.\n");

    } else {
        printf("ERREUR : les fichiers sont differents.\n");
    }

    /* 9. LIBERATION DE LA MEMOIRE */

    libererArbre(racine);
    free(texte);

    printf("\n========================================\n");
    printf("             FIN DU PROGRAMME\n");
    printf("========================================\n");

    return 0;
}
