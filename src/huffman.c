
#include "huffman.h"
#include <string.h>
#include <limits.h>


/* Decrire un octet de facon lisible (evite d'envoyer des octets de
   controle ou des octets >= 127 bruts vers la console) */
static void decrireCaractere(unsigned char c, char *tampon, size_t taille) {

    if (c == '\n') {
        snprintf(tampon, taille, "[LF]");
    }
    else if (c == '\r') {
        snprintf(tampon, taille, "[CR]");
    }
    else if (c == ' ') {
        snprintf(tampon, taille, "[ESPACE]");
    }
    else if (c == '\t') {
        snprintf(tampon, taille, "[TAB]");
    }
    else if (c > 32 && c < 127) {
        snprintf(tampon, taille, "%c", c);
    }
    else {
        snprintf(tampon, taille, "[Octet %d]", c);
    }
}

/* =========================================
   1. FONCTIONS DU TAS MINIMUM
   ========================================= */

/* Creer un nouveau noeud */
Noeud *nouveauNoeud(unsigned char caractere, int frequence) {

    Noeud *noeud = (Noeud *)malloc(sizeof(Noeud));

    if (noeud == NULL) {
        printf("Erreur d'allocation memoire.\n");
        return NULL;
    }

    noeud->caractere = caractere;
    noeud->frequence = frequence;
    noeud->gauche = NULL;
    noeud->droite = NULL;

    return noeud;
}


/* Creer un tas minimum */
TasMin *creerTasMin(int capacite) {

    if (capacite <= 0) {
        return NULL;
    }

    TasMin *tas = (TasMin *)malloc(sizeof(TasMin));

    if (tas == NULL) {
        return NULL;
    }

    tas->taille = 0;
    tas->capacite = capacite;

    tas->tableau = (Noeud **)malloc(
        capacite * sizeof(Noeud *)
    );

    if (tas->tableau == NULL) {
        free(tas);
        return NULL;
    }

    return tas;
}


/* Echanger deux noeuds */
void echangerNoeuds(Noeud **a, Noeud **b) {

    Noeud *temporaire = *a;
    *a = *b;
    *b = temporaire;
}


/* Maintenir la propriete du tas minimum */
void entasserMin(TasMin *tas, int i) {

    if (tas == NULL || i < 0 || i >= tas->taille) {
        return;
    }

    int plusPetit = i;
    int gauche = 2 * i + 1;
    int droite = 2 * i + 2;

    if (gauche < tas->taille &&
        tas->tableau[gauche]->frequence <
        tas->tableau[plusPetit]->frequence) {

        plusPetit = gauche;
    }

    if (droite < tas->taille &&
        tas->tableau[droite]->frequence <
        tas->tableau[plusPetit]->frequence) {

        plusPetit = droite;
    }

    if (plusPetit != i) {

        echangerNoeuds(
            &tas->tableau[i],
            &tas->tableau[plusPetit]
        );

        entasserMin(tas, plusPetit);
    }
}


/* Extraire le noeud de frequence minimale */
Noeud *extraireTasMin(TasMin *tas) {

    if (tas == NULL || tas->taille <= 0) {
        return NULL;
    }

    Noeud *minimum = tas->tableau[0];

    tas->tableau[0] = tas->tableau[tas->taille - 1];

    tas->taille--;

    if (tas->taille > 0) {
        entasserMin(tas, 0);
    }

    return minimum;
}


/* Inserer un noeud dans le tas */
void insererTasMin(TasMin *tas, Noeud *noeud) {

    if (tas == NULL || noeud == NULL ||
        tas->taille >= tas->capacite) {

        return;
    }

    int i = tas->taille;

    tas->tableau[i] = noeud;
    tas->taille++;

    while (i > 0) {

        int parent = (i - 1) / 2;

        if (tas->tableau[parent]->frequence <=
            tas->tableau[i]->frequence) {

            break;
        }

        echangerNoeuds(
            &tas->tableau[parent],
            &tas->tableau[i]
        );

        i = parent;
    }
}


/* Construire le tas minimum */
void construireTasMin(TasMin *tas) {

    if (tas == NULL || tas->taille <= 1) {
        return;
    }

    int i;

    for (i = (tas->taille - 2) / 2; i >= 0; i--) {
        entasserMin(tas, i);
    }
}


/* Initialiser un tas minimum a partir d'un tableau */
TasMin *initialiserTasMin(Noeud **noeuds, int n) {

    if (noeuds == NULL || n <= 0) {
        return NULL;
    }

    TasMin *tas = creerTasMin(n);

    if (tas == NULL) {
        return NULL;
    }

    int i;

    for (i = 0; i < n; i++) {
        tas->tableau[i] = noeuds[i];
    }

    tas->taille = n;

    construireTasMin(tas);

    return tas;
}


/* Liberer le conteneur du tas sans liberer ses noeuds */
void libererTasMin(TasMin *tas) {

    if (tas != NULL) {
        free(tas->tableau);
        free(tas);
    }
}


/* =========================================
   2. CONSTRUCTION DE L'ARBRE HUFFMAN
   ========================================= */

/* Liberer tout ce qui reste en cas d'echec de la construction :
   les deux noeuds deja extraits, les noeuds encore dans le tas
   et le tas lui-meme */
static void abandonnerConstruction(TasMin *tas, Noeud *a, Noeud *b) {

    libererArbre(a);
    libererArbre(b);

    if (tas != NULL) {

        while (tas->taille > 0) {
            libererArbre(extraireTasMin(tas));
        }

        libererTasMin(tas);
    }
}


/* Construire l'arbre a partir des noeuds */
Noeud *construireArbreHuffman(Noeud **noeuds, int n) {

    if (noeuds == NULL || n <= 0) {
        return NULL;
    }

    TasMin *tas = initialiserTasMin(noeuds, n);

    if (tas == NULL) {

        int k;

        for (k = 0; k < n; k++) {
            libererArbre(noeuds[k]);
        }

        return NULL;
    }

    /* Fusionner les deux noeuds de frequence minimale */
    while (tas->taille > 1) {

        Noeud *gauche = extraireTasMin(tas);
        Noeud *droite = extraireTasMin(tas);

        if (gauche == NULL || droite == NULL) {
            abandonnerConstruction(tas, gauche, droite);
            return NULL;
        }

        if (gauche->frequence > INT_MAX - droite->frequence) {
            abandonnerConstruction(tas, gauche, droite);
            return NULL;
        }

        Noeud *parent = nouveauNoeud(
            0,
            gauche->frequence + droite->frequence
        );

        if (parent == NULL) {
            abandonnerConstruction(tas, gauche, droite);
            return NULL;
        }

        parent->gauche = gauche;
        parent->droite = droite;

        insererTasMin(tas, parent);
    }

    Noeud *racine = extraireTasMin(tas);

    libererTasMin(tas);

    return racine;
}


/* Afficher l'arbre Huffman */
void afficherArbre(Noeud *racine, int niveau) {

    if (racine == NULL) {
        return;
    }

    int i;

    afficherArbre(racine->droite, niveau + 1);

    for (i = 0; i < niveau; i++) {
        printf("    ");
    }

    if (racine->gauche == NULL &&
        racine->droite == NULL) {

        char nom[16];

        decrireCaractere(racine->caractere, nom, sizeof(nom));
        printf("%s (%d)\n", nom, racine->frequence);

    } else {
        printf("* (%d)\n", racine->frequence);
    }

    afficherArbre(racine->gauche, niveau + 1);
}


/* Liberer recursivement l'arbre */
void libererArbre(Noeud *racine) {

    if (racine == NULL) {
        return;
    }

    libererArbre(racine->gauche);
    libererArbre(racine->droite);

    free(racine);
}


/* =========================================
   3. GENERATION DES CODES HUFFMAN
   ========================================= */

/* Generer et afficher les codes */
void genererCodes(Noeud *racine, char code[], int profondeur) {

    if (racine == NULL) {
        return;
    }

    /* Si le noeud est une feuille */
    if (racine->gauche == NULL &&
        racine->droite == NULL) {

        if (profondeur == 0) {
            code[0] = '0';
            code[1] = '\0';
        } else {
            code[profondeur] = '\0';
        }

        char nom[16];

        decrireCaractere(racine->caractere, nom, sizeof(nom));
        printf("Caractere : %s | Code : %s\n", nom, code);

        return;
    }

    if (racine->gauche != NULL) {

        code[profondeur] = '0';

        genererCodes(
            racine->gauche,
            code,
            profondeur + 1
        );
    }

    if (racine->droite != NULL) {

        code[profondeur] = '1';

        genererCodes(
            racine->droite,
            code,
            profondeur + 1
        );
    }
}


/* Construire la table des codes */
static void construireTableCodes(
    Noeud *racine,
    char code[],
    int profondeur,
    char codes[256][256]) {

    if (racine == NULL) {
        return;
    }

    if (racine->gauche == NULL &&
        racine->droite == NULL) {

        unsigned char caractere = racine->caractere;

        if (profondeur == 0) {
            code[0] = '0';
            code[1] = '\0';
        } else {
            code[profondeur] = '\0';
        }

        strcpy(codes[caractere], code);

        return;
    }

    if (racine->gauche != NULL) {

        code[profondeur] = '0';

        construireTableCodes(
            racine->gauche,
            code,
            profondeur + 1,
            codes
        );
    }

    if (racine->droite != NULL) {

        code[profondeur] = '1';

        construireTableCodes(
            racine->droite,
            code,
            profondeur + 1,
            codes
        );
    }
}


/* =========================================
   4. LECTURE DU FICHIER ET FREQUENCES
   ========================================= */

/* Lire le contenu d'un fichier */
int lireFichier(const char *nomFichier,
                unsigned char **texte,
                long *taille) {

    if (nomFichier == NULL || texte == NULL || taille == NULL) {
        return 0;
    }

    FILE *fichier = fopen(nomFichier, "rb");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir %s.\n", nomFichier);
        return 0;
    }

    if (fseek(fichier, 0, SEEK_END) != 0) {
        fclose(fichier);
        return 0;
    }

    long longueur = ftell(fichier);

    if (longueur < 0 || fseek(fichier, 0, SEEK_SET) != 0) {
        fclose(fichier);
        return 0;
    }

    unsigned char *buffer = NULL;

    if (longueur > 0) {

        buffer = (unsigned char *)malloc((size_t)longueur);

        if (buffer == NULL) {
            fclose(fichier);
            return 0;
        }

        if (fread(buffer, 1, (size_t)longueur, fichier)
            != (size_t)longueur) {

            free(buffer);
            fclose(fichier);
            return 0;
        }
    }

    fclose(fichier);

    *texte = buffer;
    *taille = longueur;

    return 1;
}


/* Calculer les frequences des 256 valeurs possibles */
void calculerFrequences(unsigned char *texte,
                        long taille,
                        int frequences[256]) {

    int i;

    for (i = 0; i < 256; i++) {
        frequences[i] = 0;
    }

    long j;

    for (j = 0; j < taille; j++) {
        frequences[texte[j]]++;
    }
}


/* Afficher les frequences */
void afficherFrequences(int frequences[256]) {

    printf("\n=== FREQUENCES DES CARACTERES ===\n\n");

    int i;

    for (i = 0; i < 256; i++) {

        if (frequences[i] > 0) {

            if (i == '\n') {
                printf("[Retour a la ligne] : %d\n", frequences[i]);
            }
            else if (i == '\r') {
                printf("[Retour chariot] : %d\n", frequences[i]);
            }
            else if (i == ' ') {
                printf("[Espace] : %d\n", frequences[i]);
            }
            else if (i >= 32 && i <= 126) {
                printf("'%c' : %d\n", i, frequences[i]);
            }
            else {
                printf("[Octet %d] : %d\n", i, frequences[i]);
            }
        }
    }
}


/* Creer la liste des noeuds a partir des frequences */
Noeud **creerListeNoeuds(int frequences[256],
                         int *nombreNoeuds) {

    if (frequences == NULL || nombreNoeuds == NULL) {
        return NULL;
    }

    *nombreNoeuds = 0;

    int i;

    for (i = 0; i < 256; i++) {

        if (frequences[i] > 0) {
            (*nombreNoeuds)++;
        }
    }

    if (*nombreNoeuds == 0) {
        return NULL;
    }

    Noeud **noeuds = (Noeud **)malloc(
        (*nombreNoeuds) * sizeof(Noeud *)
    );

    if (noeuds == NULL) {
        *nombreNoeuds = 0;
        return NULL;
    }

    int position = 0;

    for (i = 0; i < 256; i++) {

        if (frequences[i] > 0) {

            noeuds[position] = nouveauNoeud(
                (unsigned char)i,
                frequences[i]
            );

            if (noeuds[position] == NULL) {

                int j;

                for (j = 0; j < position; j++) {
                    free(noeuds[j]);
                }

                free(noeuds);
                *nombreNoeuds = 0;

                return NULL;
            }

            position++;
        }
    }

    return noeuds;
}


/* =========================================
   5. ENCODAGE ET SAUVEGARDE
   ========================================= */

int encoderFichier(const char *nomSortie,
                   unsigned char *texte,
                   long taille,
                   int frequences[256],
                   Noeud *racine) {

    if (nomSortie == NULL || frequences == NULL ||
        taille < 0 || (taille > 0 && (texte == NULL || racine == NULL))) {

        printf("Erreur : donnees invalides pour l'encodage.\n");
        return 0;
    }

    /* Construire la table des codes */
    char codes[256][256] = {{0}};
    char code[256];

    if (racine != NULL) {
        construireTableCodes(racine, code, 0, codes);
    }

    FILE *fichier = fopen(nomSortie, "wb");

    if (fichier == NULL) {
        printf("Erreur : impossible de creer %s.\n", nomSortie);
        return 0;
    }

    /* 1. Ecrire la signature */
    const char signature[4] = {'H', 'U', 'F', '1'};

    if (fwrite(signature, 1, 4, fichier) != 4) {
        fclose(fichier);
        return 0;
    }

    /* 2. Ecrire la taille originale */
    uint64_t tailleOriginale = (uint64_t)taille;

    if (fwrite(&tailleOriginale,
               sizeof(uint64_t), 1, fichier) != 1) {

        fclose(fichier);
        return 0;
    }

    /* 3. Ecrire les frequences */
    uint32_t frequencesFichier[256];

    int i;

    for (i = 0; i < 256; i++) {

        if (frequences[i] < 0) {
            fclose(fichier);
            return 0;
        }

        frequencesFichier[i] = (uint32_t)frequences[i];
    }

    if (fwrite(frequencesFichier,
               sizeof(uint32_t), 256, fichier) != 256) {

        fclose(fichier);
        return 0;
    }

    /* 4. Encoder les caracteres */
    unsigned char octet = 0;
    int nombreBits = 0;
    uint64_t totalBits = 0;

    long j;

    for (j = 0; j < taille; j++) {

        unsigned char caractere = texte[j];

        if (codes[caractere][0] == '\0') {

            printf("Erreur : caractere sans code Huffman "
                   "(frequences incoherentes).\n");

            fclose(fichier);
            remove(nomSortie);

            return 0;
        }

        int k;

        for (k = 0; codes[caractere][k] != '\0'; k++) {

            octet = (unsigned char)(octet << 1);

            if (codes[caractere][k] == '1') {
                octet = (unsigned char)(octet | 1);
            }

            nombreBits++;
            totalBits++;

            if (nombreBits == 8) {

                if (fwrite(&octet, 1, 1, fichier) != 1) {
                    fclose(fichier);
                    return 0;
                }

                octet = 0;
                nombreBits = 0;
            }
        }
    }

    /* Completer le dernier octet */
    if (nombreBits > 0) {

        octet = (unsigned char)(octet << (8 - nombreBits));

        if (fwrite(&octet, 1, 1, fichier) != 1) {
            fclose(fichier);
            return 0;
        }
    }

    long tailleCompressee = ftell(fichier);

    if (fclose(fichier) != 0 || tailleCompressee < 0) {
        return 0;
    }

    printf("\n=== ENCODAGE TERMINE ===\n");
    printf("Fichier cree : %s\n", nomSortie);
    printf("Taille originale : %ld octets\n", taille);
    printf("Nombre total de bits utiles : %llu\n",
           (unsigned long long)totalBits);
    printf("Taille du fichier compresse : %ld octets\n",
           tailleCompressee);

    if (taille > 0) {

        double taux = 100.0 *
            (1.0 - (double)tailleCompressee / (double)taille);

        printf("Taux de compression avec en-tete : %.2f %%\n", taux);
    }

    return 1;
}


/* =========================================
   6. DECODAGE ET DECOMPRESSION
   ========================================= */

int decoderFichier(const char *nomEntree,
                   const char *nomSortie) {

    FILE *entree = fopen(nomEntree, "rb");

    if (entree == NULL) {
        printf("Erreur : impossible d'ouvrir %s.\n", nomEntree);
        return 0;
    }

    /* 1. Verifier la signature */
    char signature[4];

    if (fread(signature, 1, 4, entree) != 4 ||
        memcmp(signature, "HUF1", 4) != 0) {

        printf("Erreur : format de fichier invalide.\n");
        fclose(entree);
        return 0;
    }

    /* 2. Lire la taille originale */
    uint64_t tailleOriginale;

    if (fread(&tailleOriginale,
              sizeof(uint64_t), 1, entree) != 1) {

        printf("Erreur de lecture de la taille.\n");
        fclose(entree);
        return 0;
    }

    if (tailleOriginale > (uint64_t)LONG_MAX) {
        printf("Erreur : fichier trop volumineux.\n");
        fclose(entree);
        return 0;
    }

    /* 3. Lire les frequences */
    uint32_t frequencesFichier[256];
    int frequences[256];

    if (fread(frequencesFichier,
              sizeof(uint32_t), 256, entree) != 256) {

        printf("Erreur de lecture des frequences.\n");
        fclose(entree);
        return 0;
    }

    uint64_t somme = 0;
    int nombreNoeuds = 0;
    int i;

    for (i = 0; i < 256; i++) {

        if (frequencesFichier[i] > (uint32_t)INT_MAX) {
            printf("Erreur : frequence invalide.\n");
            fclose(entree);
            return 0;
        }

        frequences[i] = (int)frequencesFichier[i];

        somme += frequencesFichier[i];

        if (frequences[i] > 0) {
            nombreNoeuds++;
        }
    }

    if (somme != tailleOriginale) {
        printf("Erreur : frequences incoherentes.\n");
        fclose(entree);
        return 0;
    }

    /* 4. Creer le fichier de sortie */
    FILE *sortie = fopen(nomSortie, "wb");

    if (sortie == NULL) {
        printf("Erreur : impossible de creer %s.\n", nomSortie);
        fclose(entree);
        return 0;
    }

    /* Cas du fichier vide */
    if (tailleOriginale == 0) {

        fclose(entree);
        fclose(sortie);

        printf("\nFichier vide decompresse.\n");
        return 1;
    }

    if (nombreNoeuds == 0) {
        printf("Erreur : arbre Huffman vide.\n");
        fclose(entree);
        fclose(sortie);
        return 0;
    }

    /* 5. Reconstruire l'arbre */
    int n;

    Noeud **noeuds = creerListeNoeuds(frequences, &n);

    if (noeuds == NULL) {
        fclose(entree);
        fclose(sortie);
        return 0;
    }

    Noeud *racine = construireArbreHuffman(noeuds, n);

    free(noeuds);

    if (racine == NULL) {
        fclose(entree);
        fclose(sortie);
        return 0;
    }

    /* 6. Cas d'un seul caractere */
    if (racine->gauche == NULL &&
        racine->droite == NULL) {

        uint64_t j;

        for (j = 0; j < tailleOriginale; j++) {

            if (fputc(racine->caractere, sortie) == EOF) {

                libererArbre(racine);
                fclose(entree);
                fclose(sortie);

                return 0;
            }
        }
    }

    /* 7. Decoder les bits */
    else {

        Noeud *courant = racine;
        uint64_t caracteresDecodes = 0;
        int octet;

        while (caracteresDecodes < tailleOriginale &&
               (octet = fgetc(entree)) != EOF) {

            int bit;

            for (bit = 7; bit >= 0; bit--) {

                int valeurBit = (octet >> bit) & 1;

                if (valeurBit == 0) {
                    courant = courant->gauche;
                } else {
                    courant = courant->droite;
                }

                if (courant == NULL) {

                    printf("Erreur : sequence binaire invalide.\n");

                    libererArbre(racine);
                    fclose(entree);
                    fclose(sortie);

                    return 0;
                }

                if (courant->gauche == NULL &&
                    courant->droite == NULL) {

                    if (fputc(courant->caractere, sortie) == EOF) {

                        libererArbre(racine);
                        fclose(entree);
                        fclose(sortie);

                        return 0;
                    }

                    caracteresDecodes++;

                    courant = racine;

                    if (caracteresDecodes == tailleOriginale) {
                        break;
                    }
                }
            }
        }

        if (caracteresDecodes != tailleOriginale) {

            printf("Erreur : donnees compressees incompletes.\n");

            libererArbre(racine);
            fclose(entree);
            fclose(sortie);

            return 0;
        }
    }

    /* 8. Liberer la memoire */
    libererArbre(racine);

    fclose(entree);
    fclose(sortie);

    printf("\n=== DECOMPRESSION TERMINEE ===\n");
    printf("Fichier cree : %s\n", nomSortie);
    printf("Taille originale retrouvee : %llu octets\n",
           (unsigned long long)tailleOriginale);

    return 1;
}


/* =========================================
   7. COMPARAISON DE DEUX FICHIERS
   ========================================= */

int comparerFichiers(const char *fichier1,
                     const char *fichier2) {

    FILE *f1 = fopen(fichier1, "rb");
    FILE *f2 = fopen(fichier2, "rb");

    if (f1 == NULL || f2 == NULL) {

        if (f1 != NULL) {
            fclose(f1);
        }

        if (f2 != NULL) {
            fclose(f2);
        }

        return 0;
    }

    int c1, c2;
    int identiques = 1;

    do {

        c1 = fgetc(f1);
        c2 = fgetc(f2);

        if (c1 != c2) {
            identiques = 0;
            break;
        }

    } while (c1 != EOF && c2 != EOF);

    fclose(f1);
    fclose(f2);

    return identiques;
}

