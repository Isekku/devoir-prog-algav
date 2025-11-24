#include <iostream>
#include <fstream>
#include "outils.hh"
#include <stdint.h>

using namespace std;

void printNode(const Noeud *n, const std::string &name) {
    if (!n) {
        std::cout << name << ": (nullptr)\n";
        return;
    }
    std::cout << name << ": valeur=" << n->valeur
              << ", poids=" << n->poids
              << ", parent=" << (n->parent ? n->parent->valeur : "NULL")
              << ", gauche=" << (n->enfant_gauche ? n->enfant_gauche->valeur : "NULL")
              << ", droit=" << (n->enfant_droit ? n->enfant_droit->valeur : "NULL")
              << ", prec=" << (n->prec_gdbh ? n->prec_gdbh->valeur : "NULL")
              << ", suiv=" << (n->suiv_gdbh ? n->suiv_gdbh->valeur : "NULL")
              << "\n";
}

void test(){
    // --- Feuilles niveau le plus bas ---
    Noeud *sharp = noeud("#", 0, nullptr, nullptr, nullptr, nullptr, nullptr);
    Noeud *r = noeud("r", 1, nullptr, nullptr, nullptr, nullptr, nullptr);

    // --- Nœud 1 ---
    Noeud *n1 = noeud("1", 1, nullptr, sharp, r, nullptr, nullptr);
    sharp->parent = n1;
    r->parent = n1;

    // --- Feuille a, poids 1 ---
    Noeud *a = noeud("a", 1, nullptr, nullptr, nullptr, nullptr, nullptr);

    // --- Nœud 2 ---
    Noeud *n2 = noeud("2", 2, nullptr, n1, a, nullptr, nullptr);
    n1->parent = n2;
    a->parent = n2;
    n2->enfant_gauche = n1;
    n2->enfant_droit = a;

    // --- Feuille c ---
    Noeud *c = noeud("c", 1, nullptr, nullptr, nullptr, nullptr, nullptr);

    // --- Racine : 3 ---
    Noeud *racine = noeud("racine", 3, nullptr, n2, c, nullptr, nullptr);
    n2->parent = racine;
    c->parent = racine;
    racine->enfant_gauche = n2;
    racine->enfant_droit = c;

    // --- gdbh (ordre arbitraire mais correct pour tester échange) ---
    // On fait c -> n2 -> a -> n1 -> r -> sharp -> racine (tu peux adapter)
    c->suiv_gdbh = racine;   n2->prec_gdbh = a;
    n2->suiv_gdbh = c;   a->prec_gdbh = n1;
    a->suiv_gdbh = n2;   n1->prec_gdbh = r;
    n1->suiv_gdbh = a;   r->prec_gdbh = sharp;
    r->suiv_gdbh = n1;   c->prec_gdbh = n2;
    sharp->suiv_gdbh = r; racine->prec_gdbh = c;
    racine->suiv_gdbh = nullptr;

    std::cout << "\n=== AVANT échange ===\n";
    printNode(racine, "racine");
    printNode(n2, "2");
    printNode(c, "c");
    printNode(n1, "1");
    printNode(a, "a");
    printNode(sharp, "#");
    printNode(r, "r");

    // --- TEST : échange entre le nœud 2 et la feuille c ---
    echange(n2, c);

    std::cout << "\n=== APRES échange ===\n";
    printNode(racine, "racine");
    printNode(n2, "2");
    printNode(c, "c");
    printNode(a, "a");
}

void printCodes(Noeud* n, const string& code) {
    if (!n) return;

    // Si c'est une feuille avec une valeur
    if (!n->enfant_gauche && !n->enfant_droit && !n->valeur.empty()) {
        cout << "Caractère : '" << n->valeur << "' → Code Huffman : " << code << endl;
        return;
    }

    // Parcours gauche → ajoute '0' au code
    printCodes(n->enfant_gauche, code + "0");
    // Parcours droit → ajoute '1' au code
    printCodes(n->enfant_droit, code + "1");
}

// Wrapper pour l'arbre
void printCodesArbre(const Arbre& arbre) {
    if (!arbre.racine) {
        cout << "Arbre vide." << endl;
        return;
    }
    printCodes(arbre.racine, "");
}

void printTree(Noeud* node, int indent = 0) {
    if (node == nullptr) return;

    printTree(node->enfant_droit, indent + 4);

    if (indent > 0) std::cout << std::string(indent, ' ');

    if (node->valeur.empty()) {
        if (node->suiv_gdbh == nullptr) std::cout << "[" << node->poids << "]" << std::endl;
        else std::cout << "[" << node->poids << ":" << node->prec_gdbh->valeur << ":" << node->suiv_gdbh->valeur << "]" << std::endl;
    }
    else {
        if (node->prec_gdbh == nullptr) std::cout << "[" << node->valeur << ":" << node->poids << "]" << std::endl;
        else std::cout << "[" << node->valeur << ":" << node->poids << ":" << node->prec_gdbh->valeur << ":" << node->suiv_gdbh->valeur << "]" << std::endl;
    }

    printTree(node->enfant_gauche, indent + 4);
}

int compresse_huffman(int argc, char **argv){
    string filename = argv[2];
    string outname = "compressed_" + filename;
    
    ifstream texte(filename);
    ofstream texte_compresse(outname, ios::binary);

    if(!texte.is_open() || !texte_compresse.is_open()){
        if(!texte.is_open()) cout << "Le texte à compressé pose problème" << endl;
        if(!texte_compresse.is_open()) cout << "Le fichier compressé ne veut pas s'être créer" << endl;
        cout << "Erreur à l'ouveture des fichiers\n";
        return 1;
    }

    Arbre *arbre = arbreVide();

    char c;

    uint8_t octet = 0;
    int count = 0;
    while(texte.get(c)){
        std::string s = std::string(1, c);
        compress_char(arbre, c, octet, count, texte_compresse);
        arbre = modification(arbre, s);
        printTree(arbre->racine);
        //std::cout << "Ajout de " << c << std::endl;
    }

    if(count != 0){
        texte_compresse.put(octet); 
        texte_compresse.put((uint8_t)count);
    } else {
        texte_compresse.put((uint8_t)8);
    }


    printTree(arbre->racine);

    printCodesArbre(*arbre);

    return 0;
}

int decompresse_huffman(int argc, char **argv){
    string filename = argv[2];
    string outname = "unzipped_" + filename;

    ifstream texte_compresse(filename, ios::binary);
    ofstream texte(outname);

    if(!texte.is_open() || !texte_compresse.is_open()){
        cout << "Erreur à l'ouveture des fichiers\n";
        return 1;
    } 

    char c;
    std::vector<uint8_t> octets;
    while(texte_compresse.get(c)){
        octets.emplace_back(c);
    }

    Arbre *arbre = arbreVide();

    int count_bucket = 0;
    int count = 0;
    char buf = 0;
    Noeud *current = arbre->racine;
    while(count_bucket < octets.size()){
        std::cout << "count bucket : " << count_bucket << ", count_octet : " << count << std::endl;
        if(count_bucket == octets.size()-2 && count >= octets[octets.size()-1]) break;

        int direction = (octets[count_bucket] >> (7 - count)) & 1;
        std::cout << "La actuellement je suis entrain de lire le bit : " << direction << std::endl;
        count++;
        if(count == 8){
            count = 0;
            count_bucket++;
        }
        current = parcourirNoeud(current, direction);

        if(current->valeur == "#"){
            char buf = 0;
            for(int i = 0; i < 8; i++){
                if(count >= 8){
                    count = 0;
                    count_bucket++;
                    if(count_bucket >= octets.size()) break;
                }

                int bit = (octets[count_bucket] >> (7 - count)) & 1;
                buf |= (bit << (7 - i));

                count++;
            }
            std::cout << "ajout du nouveau caractère : " << buf << std::endl;
            printTree(arbre->racine);
            texte.put(buf);
            arbre = modification(arbre, std::string(1, buf));
            current = arbre->racine;
        }
        else if(current->valeur != ""){
            std::cout << "je suis arrivé sur ce cas là avec la valeur : " << current->valeur << std::endl;
            printTree(arbre->racine);
            char decoded_char = current->valeur[0];
            texte.put(decoded_char);
            arbre = modification(arbre, std::string(1, decoded_char));
            current = arbre->racine;
        }
    }

    return 0;
}

int main(int argc, char **argv) {
    if(argc == 2 && strcmp(argv[1], "-test") == 0) test();
    else if (argc == 3 && strcmp(argv[1], "-c") == 0) return compresse_huffman(argc, argv);
    else if (argc == 3 && strcmp(argv[1], "-d") == 0) return decompresse_huffman(argc, argv);
    else{
        printf("usage : %s <filename>\n",argv[1]);
        return 1;
    }
}
