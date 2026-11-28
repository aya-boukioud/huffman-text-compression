/* Test de robustesse du decodeur : fichiers compresses corrompus.
   Compilation (depuis la racine du projet) :
   gcc -std=c11 -Wall -Wextra "codes sources/huffman.c" tests/test_robustesse.c -o test_robustesse
   Le decodeur doit REFUSER (retour 0) sans planter. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../codes sources/huffman.h"

static long taille(const char *nom) {
    FILE *f = fopen(nom, "rb"); long t;
    if (!f) return -1;
    fseek(f, 0, SEEK_END); t = ftell(f); fclose(f); return t;
}

static void copier(const char *src, const char *dst, long nb, long pos, int val) {
    FILE *a = fopen(src, "rb"), *b = fopen(dst, "wb"); long i; int c;
    for (i = 0; i < nb && (c = fgetc(a)) != EOF; i++) {
        if (i == pos) c = val;
        fputc(c, b);
    }
    fclose(a); fclose(b);
}

static int attendu0(const char *titre, int r) {
    printf("%-52s : decodeur retourne %d -> %s\n", titre, r, r == 0 ? "REFUSE (attendu)" : "ACCEPTE (inattendu)");
    return r == 0;
}

int main(void) {
    int ok = 1; long n;
    FILE *f;
    /* fichier de reference valide : on le fabrique avec le code du projet */
    unsigned char *t; long tl; int fr[256]; int nn; Noeud **l; Noeud *r;
    if (!lireFichier("tests/test2.txt", &t, &tl)) return 2;
    calculerFrequences(t, tl, fr);
    l = creerListeNoeuds(fr, &nn); r = construireArbreHuffman(l, nn); free(l);
    if (!encoderFichier("ref.bin", t, tl, fr, r)) return 2;
    libererArbre(r); free(t);
    n = taille("ref.bin");

    ok &= attendu0("fichier compresse inexistant", decoderFichier("nexiste_pas.bin", "out.tmp"));
    f = fopen("vide.bin", "wb"); fclose(f);
    ok &= attendu0("fichier compresse de 0 octet", decoderFichier("vide.bin", "out.tmp"));
    copier("ref.bin", "sig.bin", n, 0, 'X');
    ok &= attendu0("signature invalide (HUF1 -> XUF1)", decoderFichier("sig.bin", "out.tmp"));
    copier("ref.bin", "ent.bin", 100, -1, 0);
    ok &= attendu0("en-tete tronque (100 octets)", decoderFichier("ent.bin", "out.tmp"));
    copier("ref.bin", "freq.bin", n, 12 + 4 * 'e', 0x7F);
    ok &= attendu0("frequence alteree (somme != taille)", decoderFichier("freq.bin", "out.tmp"));
    copier("ref.bin", "data.bin", n - 8, -1, 0);
    ok &= attendu0("donnees compressees tronquees", decoderFichier("data.bin", "out.tmp"));

    remove("ref.bin"); remove("vide.bin"); remove("sig.bin"); remove("ent.bin");
    remove("freq.bin"); remove("data.bin"); remove("out.tmp");
    printf(ok ? "BILAN : 6/6 cas refuses proprement\n" : "BILAN : ECHEC\n");
    return ok ? 0 : 1;
}
