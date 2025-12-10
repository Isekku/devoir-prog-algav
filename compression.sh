#!/bin/bash

if ! make; then
    echo "[ERREUR] La compilation a échoué. Arrêt."
    exit 1
fi

MAIN=./partie-3/main               # binaire compilé

# Parcours de tous les fichiers des sous-répertoires
for dir in partie-4/Gutenberg/26 partie-4/Gutenberg/chinois partie-4/Gutenberg/japonais partie-4/Codes/C_Cpp partie-4/Codes/HTML_CSS partie-4/Codes/Java partie-4/Codes/Javascript partie-4/Codes/Python partie-4/Aleatoire; do
    if [ ! -d "$dir" ]; then
        echo "[WARN] Le répertoire $dir n'existe pas, ignoré."
        continue
    fi

    echo ">> Parcours de $dir"

    find "$dir" -type f | while read -r file; do

        # nom de fichier simple
        fname=$(basename "$file")

        echo "  -> Process : $file"

        COMP_DIR="$dir/Compression"
        mkdir -p "$COMP_DIR"

        OUT="$COMP_DIR/$fname.huf"
        
        # appel au main
        "$MAIN" "-c" "$file" "$OUT"

        # vérifier le retour
        if [ $? -ne 0 ]; then
            echo "     [ERREUR] Échec sur $file"
        else
            echo "     [OK] → $OUT"
        fi
    done
done