#include "compression.hh"
#include "../Arbre/arbre.hh"
#include "../Affichage/affichage.hh"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>

using namespace std;

int compress_char(Arbre *arbre, const char character, uint8_t &octet, int &count, std::ofstream &output) {
    int nbOctetOut = 0;
    bool isNew = false;
    std::string keyTable = std::string(1, character);
    if(arbre->caracteres.find(keyTable) == arbre->caracteres.end()){
        isNew = true;
        keyTable = "special"; // on utilise le NYT
    }

    //std::cout << "Je suis dans le cas de : " << character << std::endl;

    // On récupère le noeud courant
    Noeud *courant = arbre->caracteres[keyTable];

    // On construit le code binaire depuis la feuille vers la racine
    std::vector<int> bits;
    //if(courant->parent == nullptr && courant->valeur == "special") bits.push_back(0);
    while(courant->parent != nullptr){
        if(courant->parent->enfant_droit == courant){
            //std::cout << "j'ai push le bit 1" << std::endl;
            bits.push_back(1);
        }
        else{
            //std::cout << "j'ai push le bit 0" << std::endl;
            bits.push_back(0);
        }
        courant = courant->parent;
    }

    // On écrit les bits de la racine vers la feuille
    for(int i = bits.size()-1; i >= 0; i--){
        //std::cout << "ok maintenant je push lui : " << bits[i] << std::endl;
        octet |= (bits[i] << (7 - count));
        count++;
        
        if(count == 8){
            //std::bitset<8> b(octet);
            //std::cout << "cas 1 : Binaire : " << b << std::endl;
            nbOctetOut++;
            output.put(octet);
            octet = 0;
            count = 0;
        }
    }

    // Si caractère nouveau, écrire les 8 bits ASCII
    if(isNew){
        for(int i = 7; i >= 0; i--){
            int b = (character >> i) & 1;
            //std::cout << "Je suis entrain de mettre le bit courant : " << b << std::endl;
            octet |= (b << (7 - count));
            count++;
            if(count == 8){
                output.put(octet);
                //std::cout << "cas 2 : Binaire : " << b << std::endl;
                octet = 0;
                count = 0;
                nbOctetOut++;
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

    char c;
    std::vector<uint8_t> octets;
    while(texte_compresse.get(c)){
        octets.emplace_back(c);
    }

    int nbOctetsIn = octets.size();
    int nbOctetsOut = 0;

    // --- Début du BOM check ---
    if (octets.size() >= 3 &&
        octets[0] == 0xEF &&
        octets[1] == 0xBB &&
        octets[2] == 0xBF) 
    {
        // Retirer les 3 premiers octets (BOM)
        octets.erase(octets.begin(), octets.begin() + 3);
        nbOctetsOut = 3;
    }

    // --- Fin du BOM check ---


    Arbre *arbre = arbreVide();

    size_t count_bucket = 0;
    int count = 0;
    Noeud *current = arbre->racine;
    //int i = 0;
    while(count_bucket < octets.size()){
        //std::cout << "Etape " << i++ << ": " << "count bucket : " << count_bucket << ", count_octet : " << count << std::endl;
        if(count >= 8){
            //puts("j'ai hissé le calamar 0");
            count = 0;
            count_bucket++;
        }
        if(count_bucket == octets.size()-2 && count >= octets[octets.size()-1]) break;

        int direction = (octets[count_bucket] >> (7 - count)) & 1;
        //std::cout << "La actuellement je suis entrain de lire le bit : " << direction << std::endl;
        count++;
        if(count_bucket == 0 && count == 1){
            direction = 0;
            count = 0;
        }
        if(count >= 8){
            //puts("j'ai hissé le calamar 1");
            count = 0;
            count_bucket++;
        }
        current = parcourirNoeud(current, direction);

        if(current->valeur == "special"){
            //std::cout << "Je suis tombé sur # donc nouveau caractère" << std::endl;
            char buf = 0;
            for(int i = 0; i < 8; i++){
                if(count >= 8){
                    //puts("j'ai hissé le calamar 2");
                    count = 0;
                    count_bucket++;
                    if(count_bucket >= octets.size()) break;
                }

                int bit = (octets[count_bucket] >> (7 - count)) & 1;
                buf |= (bit << (7 - i));

                count++;
            }
            //std::cout << "ajout du nouveau caractère : " << buf << std::endl;
            //printTree(arbre->racine, 0);
            texte.put(buf);
            nbOctetsOut++;
            arbre = modification(arbre, std::string(1, buf));
            current = arbre->racine;
        }
        else if(current->valeur != ""){
            //std::cout << "J'ai trouvé un caractère, c'est : " << current->valeur << ", mais moi je le lis comme : " << current->valeur[0] << std::endl;
            //std::cout << "je suis arrivé sur ce cas là avec la valeur : " << current->valeur << std::endl;
            //printTree(arbre->racine, 0);
            char decoded_char = current->valeur[0];
            texte.put(decoded_char);
            nbOctetsOut++;
            arbre = modification(arbre, std::string(1, decoded_char));
            current = arbre->racine;
        }
    }

    double t = static_cast<double>(nbOctetsOut) / nbOctetsIn;
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%.5f", t);

    auto fin = std::chrono::high_resolution_clock::now();

    auto time = std::chrono::duration_cast<std::chrono::microseconds>(fin - debut).count();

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

    unsigned char bom[3];
    texte.read((char*)bom, 3);
    bool hasBOM = (bom[0] == 0xEF && bom[1] == 0xBB && bom[2] == 0xBF);

    if (hasBOM) {
        // Écrire le BOM directement dans le fichier compressé
        texte_compresse.put(0xEF);
        texte_compresse.put(0xBB);
        texte_compresse.put(0xBF);
        nbOctetsOut = 3;
        nbOctetsIn = 3;
    } else {
        // Pas de BOM → revenir au début
        texte.seekg(0);
    }

    Arbre *arbre = arbreVide();

    char c;

    uint8_t octet = 0;
    int count = 0;
    while(texte.get(c)){
        std::string s = std::string(1, c);
        nbOctetsOut += compress_char(arbre, c, octet, count, texte_compresse);
        arbre = modification(arbre, s);
        nbOctetsIn++;
        //printTree(arbre->racine, 0);
        //std::cout << "Ajout de " << c << std::endl;
    }

    if(count != 0){
        texte_compresse.put(octet); 
        texte_compresse.put((uint8_t)count);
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

    auto time = std::chrono::duration_cast<std::chrono::microseconds>(fin - debut).count();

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