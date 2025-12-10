#include "compression.hh"
#include "../Arbre/arbre.hh"
#include "../Affichage/affichage.hh"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <bitset>

using namespace std;

int compress_char(Arbre *arbre, std::string character, uint8_t &octet, int &count, std::ofstream &output) {
    int nbOctetOut = 0;
    bool isNew = false;
    std::string keyTable = character;
    if(arbre->caracteres.find(keyTable) == arbre->caracteres.end()){
        isNew = true;
        keyTable = "special";
    }

    // On récupère le noeud courant
    Noeud *courant = arbre->caracteres[keyTable];

    // On construit le code binaire depuis la feuille vers la racine
    std::vector<int> bits;
    while(courant->parent != nullptr){
        if(courant->parent->enfant_droit == courant){
            bits.push_back(1);
        }
        else{
            bits.push_back(0);
        }
        courant = courant->parent;
    }

    // On écrit les bits de la racine vers la feuille
    for(int i = bits.size()-1; i >= 0; i--){
        octet |= (bits[i] << (7 - count));
        count++;
        
        if(count == 8){
            nbOctetOut++;
            output.put(octet);
            octet = 0;
            count = 0;
        }
    }

    // Si caractère nouveau, écrire son encodage Unicode (1, 2, 3 ou 4 octets max possible donc .size() <= 4)
    if(isNew){
        for(size_t i = 0; i < character.size(); i++){
            for(int j = 7; j >= 0; j--){
                int b = (character[i] >> j) & 1;
                octet |= (b << (7 - count));
                count++;
                if(count == 8){
                    output.put(octet);
                    octet = 0;
                    count = 0;
                    nbOctetOut++;
                }
            }
        }
    }
    return nbOctetOut;
}

Noeud *parcourirNoeud(Noeud *source, int direction){
    if(source->valeur == "special" && source->parent == nullptr){
        return source;
    }
    if(direction == 0) return source->enfant_gauche;
    return source->enfant_droit;
}


static int utf8Size(unsigned char b) {
    if ((b & 0x80) == 0x00) return 1;
    if ((b & 0xE0) == 0xC0) return 2;
    if ((b & 0xF0) == 0xE0) return 3;
    if ((b & 0xF8) == 0xF0) return 4;
    return -1;
}


int decompresse_huffman(char **argv){
    auto debut =std::chrono::high_resolution_clock::now();

    string filename = argv[2];
    string outname = argv[3];

    ifstream texte_compresse(filename, ios::binary);
    ofstream texte(outname, ios::binary);

    if(!texte.is_open() || !texte_compresse.is_open()){
        cout << "Erreur à l'ouveture des fichiers\n";
        return 1;
    } 

    //Ici, on va stocker tous les octets du fichier dans un vecteur
    unsigned char c;
    std::vector<uint8_t> octets;
    while(texte_compresse.get(reinterpret_cast<char&>(c))){
        octets.emplace_back(c);
    }

    int nbOctetsIn = octets.size();
    int nbOctetsOut = 0;

    Arbre *arbre = arbreVide();

    size_t count_bucket = 0;
    int count = 0;
    Noeud *current = arbre->racine;

    // Récupère le nombre de bits valides dans le dernier octet
    uint8_t last_valid_bits = octets.back();
    octets.pop_back(); // On le retire de la liste

    while(count_bucket < octets.size()){
        // Déterminer combien de bits à lire dans l'octet courant
        int bits_in_current_octet = 8;
        if(count_bucket == octets.size() - 1) bits_in_current_octet = last_valid_bits; // Dans le cas du dernier octets, on lit que les last_valid_bits bits.

        if(count >= bits_in_current_octet){
            count = 0;
            count_bucket++;
            continue;
        }

        int direction = (octets[count_bucket] >> (7 - count)) & 1;
        count++;

        //Dans le cas où on lit le tout premier octets, on veut que la direction soit 0 pour qu'il tombe sur le caractère spécial
        if(count_bucket == 0 && count == 1){
            direction = 0;
            count = 0;
        }

        current = parcourirNoeud(current, direction);

        if(current->valeur == "special") {
            std::string s;
            unsigned char first = 0;

            // Lire le premier octet
            for(int i = 0; i < 8; i++){
                if(count >= bits_in_current_octet){
                    count = 0;
                    count_bucket++;
                    bits_in_current_octet = (count_bucket == octets.size() - 1) ? last_valid_bits : 8;
                }
                int bit = (octets[count_bucket] >> (7 - count)) & 1;
                first |= (bit << (7 - i));
                count++;
            }

            s.push_back(first);
            int remaining = utf8Size(first) - 1;

            // Lire les octets restants du caractère UTF-8
            for(int r = 0; r < remaining; r++){
                unsigned char next = 0;
                for(int i = 0; i < 8; i++){
                    if(count >= bits_in_current_octet){
                        count = 0;
                        count_bucket++;
                        bits_in_current_octet = (count_bucket == octets.size() - 1) ? last_valid_bits : 8;
                    }
                    int bit = (octets[count_bucket] >> (7 - count)) & 1;
                    next |= (bit << (7 - i));
                    count++;
                }
                s.push_back(next);
            }

            // Maintenant s contient tout le caractère UTF-8. On utilise write parce que sinon ça fait un décodage bizarre dans le texte décompressé.
            texte.write(s.data(), s.size());
            nbOctetsOut += s.size();
            std::cout << "La je m'occupe du caractère " << s << " de taille " << s.size() << std::endl;
            arbre = modification(arbre, s);
            printTree(arbre->racine, 0);
            current = arbre->racine;
        }

        else if(current->valeur != ""){
            std::string s = "";
            for(size_t i = 0; i < current->valeur.size(); i++){
                char decoded_char = current->valeur[i];
                texte.put(decoded_char);
                nbOctetsOut++;
                s.push_back(decoded_char);
            }
            std::cout << "La je m'occupe du caractère " << s << " de taille " << s.size() << std::endl;
            arbre = modification(arbre, s);
            printTree(arbre->racine, 0);
            current = arbre->racine;
        }

    }

    //Ça c'est pour les statistiques
    double t = static_cast<double>(nbOctetsOut) / nbOctetsIn;
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%.5f", t);

    auto fin = std::chrono::high_resolution_clock::now();

    auto time = std::chrono::duration_cast<std::chrono::milliseconds>(fin - debut).count();

    std::string decompression_texte = filename + "; " + outname + "; " + std::to_string(nbOctetsIn) + "; " + std::to_string(nbOctetsOut) + "; " + buffer + "; " + std::to_string(time) + "ms"; 

    std::ofstream fic("decompression.txt", std::ios::app);
    if (!fic) {
        std::cerr << "Impossible d'ouvrir decompression.txt\n";
    } else {
        fic << decompression_texte << "\n";
    }

    delete arbre;

    return 0;
}

int compresse_huffman(char **argv){
    auto debut = std::chrono::high_resolution_clock::now();

    string filename = argv[2];
    string outname = argv[3];

    //Pour le fichier représentant l'arbre en PDF
    size_t pos = filename.find_last_of(".");
    string basename;
    if (pos != string::npos) {
        basename = filename.substr(0, pos);
    } else {
        basename = filename;
    }
    string arbrename = basename + "_arbre.pdf";
    
    ifstream texte(filename, ios::binary);
    ofstream texte_compresse(outname, ios::binary);

    if(!texte.is_open() || !texte_compresse.is_open()){
        if(!texte.is_open()) cout << "Le texte à compressé pose problème" << endl;
        if(!texte_compresse.is_open()) cout << "Le fichier compressé ne veut pas s'être créer" << endl;
        cout << "Erreur à l'ouveture des fichiers\n";
        return 1;
    }

    int nbOctetsIn = 0;
    int nbOctetsOut = 0;

    Arbre *arbre = arbreVide();

    uint8_t octet = 0;
    int count = 0;

    unsigned char c;
    while(texte.get(reinterpret_cast<char&>(c))){
        nbOctetsIn++;

        //if(c == '\r') continue;

        std::string s;
        s.push_back(c);
        size_t nBytes = utf8Size(c);

        int stocke = nBytes;

        for(size_t i = 1; i < nBytes; i++){
            if(!texte.get(reinterpret_cast<char&>(c)))break; // fin fichier
            s.push_back(c);
            nbOctetsIn++;
        }

        nbOctetsOut += compress_char(arbre, s, octet, count, texte_compresse);
        arbre = modification(arbre, s);

        std::cout << "Le caractère traité : " << s  << " de taille " << stocke << std::endl;
        printTree(arbre->racine, 0);
    }

    //Ça c'est pour nous indiquer la taille du 'vrai' dernier octet (ici la taille va représenter le dernier octet de notre fichier compressé)
    if(count != 0){
        texte_compresse.put(octet);
        texte_compresse.put(static_cast<uint8_t>(count));
        nbOctetsOut += 2;
    } else {
        texte_compresse.put((uint8_t)8);
        nbOctetsOut++;
    }

    double t = static_cast<double>(nbOctetsOut) / nbOctetsIn;
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%.5f", t);

    //printTree(arbre->racine, 0);
    afficherArbrePDF(*arbre, arbrename);

    printCodesArbre(*arbre);

    auto fin = std::chrono::high_resolution_clock::now();

    auto time = std::chrono::duration_cast<std::chrono::milliseconds>(fin - debut).count();

    std::string compression_texte = filename + "; " + outname + "; " + std::to_string(nbOctetsIn) + "; " + std::to_string(nbOctetsOut) + "; " + buffer + "; " + std::to_string(time) + "ms"; 

    std::ofstream fic("compression.txt", std::ios::app);
    if (!fic) {
        std::cerr << "Impossible d'ouvrir compression.txt\n";
    } else {
        fic << compression_texte << "\n";
    }

    delete arbre;

    return 0;
}