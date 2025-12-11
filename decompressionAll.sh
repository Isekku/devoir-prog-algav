#!/bin/bash

if ! make; then
    echo "[ERREUR] La compilation a échoué. Arrêt."
    exit 1
fi

MAIN=./partie-3/main 

for dir in partie-4/Gutenberg/26/Compression \
           partie-4/Gutenberg/chinois/Compression \
           partie-4/Gutenberg/japonais/Compression \
           partie-4/Codes/C_Cpp/Compression \
           partie-4/Codes/HTML_CSS/Compression \
           partie-4/Codes/Java/Compression \
           partie-4/Codes/Javascript/Compression \
           partie-4/Codes/Python/Compression \
           partie-4/Aleatoire/Compression; do

    if [ ! -d "$dir" ]; then
        echo "[WARN] Le répertoire $dir n'existe pas, ignoré."
        continue
    fi

    echo ">> Préparation de $dir"

    DECOMP_DIR="$(dirname "$dir")/Decompression"

    rm -rf "$DECOMP_DIR"
    mkdir -p "$DECOMP_DIR"

    echo ">> Décompression des fichiers dans $dir"

    find "$dir" -type f -name "*.huf" | while read -r file; do
        fname=$(basename "$file")

        echo "  -> Process : $file"

        OUT="$DECOMP_DIR/$fname.txt"

        "$MAIN" "-d" "$file" "$OUT"

        if [ $? -ne 0 ]; then
            echo "     [ERREUR] Échec sur $file"
        else
            echo "     [OK] → $OUT"
        fi
    done

done
