## Informations sur le projet

* **Langage utilisé :** C++
* **Version du langage :** C++20 (ou dernière version disponible)
* **Compilateur :** g++
* **Version du compilateur :** g++ 12+ (ou `g++ --version` pour vérifier)

## Lancement des tests

### Prérequis

* Un compilateur C++ compatible avec le `Makefile`
* `make`
* (Optionnel mais fortement recommandé) **Graphviz** pour générer les graphes en PDF
  → nécessite l’outil `dot`

Installation de Graphviz (exemples) :

```bash
# Debian / Ubuntu
sudo apt install graphviz

# macOS (Homebrew)
brew install graphviz
```

---

### Scripts disponibles

#### 1. Compression d’un fichier unique

Script : `compression.sh`

```bash
./compression.sh <fichier_entree> <fichier_sortie>
```

Fonctionnement :

* Compile le projet avec `make`
* Lance le programme principal en mode compression (`-c`)

Exemple :

```bash
./compression.sh texte.txt texte.huf
```

---

#### 2. Décompression d’un fichier unique

Script : `decompression.sh`

```bash
./decompression.sh <fichier_compresse> <fichier_sortie>
```

Fonctionnement :

* Compile le projet avec `make`
* Lance le programme principal en mode décompression (`-d`)

Exemple :

```bash
./decompression.sh texte.huf texte_decompresse.txt
```

---

#### 3. Compression de tous les fichiers de test

Script : `compressionAll.sh`

```bash
./compressionAll.sh
```

Fonctionnement :

* Compile le projet
* Parcourt automatiquement les répertoires suivants :

  * `partie-4/Gutenberg/26`
  * `partie-4/Gutenberg/chinois`
  * `partie-4/Gutenberg/japonais`
  * `partie-4/Codes/C_Cpp`
  * `partie-4/Codes/HTML_CSS`
  * `partie-4/Codes/Java`
  * `partie-4/Codes/Javascript`
  * `partie-4/Codes/Python`
  * `partie-4/Aleatoire`
* Ignore les fichiers vides
* Crée un dossier `Compression/` dans chaque répertoire
* Compresse chaque fichier en `.huf`

---

#### 4. Décompression de tous les fichiers compressés

Script : `decompressionAll.sh`

```bash
./decompressionAll.sh
```

Fonctionnement :

* Compile le projet
* Parcourt tous les dossiers `Compression/`
* Crée un dossier `Decompression/` associé
* Décompresse chaque fichier `.huf` en `.txt`

---

### Graphes de Huffman (optionnel)

L’installation de **Graphviz** et de l’outil `dot` est **très utile** pour :

* Générer automatiquement les graphes de Huffman
* Obtenir des fichiers **PDF lisibles** représentant les arbres de compression

Sans Graphviz, le programme fonctionne normalement, mais les graphes ne pourront pas être produits.
