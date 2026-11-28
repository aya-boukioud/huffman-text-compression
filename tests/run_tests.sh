#!/bin/sh
# Lance les 8 tests du menu et verifie avec cmp (independant du programme)
# que le fichier decompresse est identique a l'original.
# Usage (depuis la racine du projet) :  sh tests/run_tests.sh [executable]
EXE=${1:-./Huffman}
OK=0; KO=0
for n in 1 2 3 4 5 6 7 8; do
    case $n in 6) f=tests/test6.bin ;; *) f=tests/test$n.txt ;; esac
    rm -f compressed.bin decompressed.txt
    echo $n | "$EXE" > "sortie_test$n.log" 2>&1
    rc=$?
    orig=$(wc -c < "$f")
    comp=$(wc -c < compressed.bin 2>/dev/null || echo "?")
    if [ $rc -eq 0 ] && cmp -s "$f" decompressed.txt; then
        res="REUSSI"; OK=$((OK+1))
    else
        res="ECHEC";  KO=$((KO+1))
    fi
    printf "Test %s | %-18s | original=%8s o | compresse=%8s o | %s\n" "$n" "$(basename $f)" "$orig" "$comp" "$res"
done
echo "Bilan : $OK reussi(s), $KO echec(s)"
[ $KO -eq 0 ]
