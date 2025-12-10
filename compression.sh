#!/bin/bash

if ! make; then
    echo "[ERREUR] La compilation a échoué. Arrêt."
    exit 1
fi

MAIN=./partie-3/main

# Parcours des répertoires
for dir in partie-4/Gutenberg/26 partie-4/Gutenberg/chinois partie-4/Gutenberg/japonais partie-4/Codes/C_Cpp partie-4/Codes/HTML_CSS partie-4/Codes/Java partie-4/Codes/Javascript partie-4/Codes/Python partie-4/Aleatoire; do
    if [ ! -d "$dir" ]; then
        echo "[WARN] Le répertoire $dir n'existe pas, ignoré."
        continue
    fi

    echo ">> Parcours de $dir"

    COMP_DIR="$dir/Compression"

    rm -rf "$COMP_DIR"

    mkdir -p "$COMP_DIR"

    find "$dir" -maxdepth 1 -type f | while read -r file; do

        # ignorer les fichiers vides
        if [ ! -s "$file" ]; then
            echo "  [SKIP] Fichier vide : $file"
            continue
        fi

        fname=$(basename "$file")

        echo "  -> Compression : $file"

        OUT="$COMP_DIR/$fname.huf"
        
        "$MAIN" "-c" "$file" "$OUT"

        if [ $? -ne 0 ]; then
            echo "     [ERREUR] Échec sur $file"
        else
            echo "     [OK] → $OUT"
        fi
    done
done
