#include "outils.hh"

#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <cassert>
#include <stdint.h>
#include <iostream>
#include <fstream>

void printNoeud(Noeud* n, std::string indent, bool last, std::unordered_set<Noeud*>& visites) {
    if (!n) return;

    // éviter les cycles
    if (visites.count(n)) {
        std::cout << indent << (last ? "└── " : "├── ") << "(cycle)\n";
        return;
    }
    visites.insert(n);

    std::cout << indent;

    if (last) {
        std::cout << "└── ";
        indent += "    ";
    } else {
        std::cout << "├── ";
        indent += "│   ";
    }

    // texte affiché :
    if (n->valeur == "")
        std::cout << "[" << n->poids << "]\n";
    else
        std::cout << n->valeur << " (" << n->poids << ")\n";

    // enfants
    bool hasLeft  = (n->enfant_gauche != nullptr);
    bool hasRight = (n->enfant_droit  != nullptr);

    if (hasLeft)
        printNoeud(n->enfant_gauche, indent, !hasRight, visites);
    if (hasRight)
        printNoeud(n->enfant_droit, indent, true, visites);
}

void afficherArbre(const Arbre& A) {
    if (!A.racine) {
        std::cout << "(arbre vide)\n";
        return;
    }
    std::unordered_set<Noeud*> visites;
    printNoeud(A.racine, "", true, visites);
}

void compress_char(Arbre *arbre, const char character, uint8_t &octet, int &count, std::ofstream &output) {
    bool isNew = false;
    std::string keyTable = std::string(1, character);
    if(arbre->caracteres.find(keyTable) == arbre->caracteres.end()){
        isNew = true;
        keyTable = "#"; // on utilise le NYT
    }

    std::cout << "Je suis dans le cas de : " << character << std::endl;

    // On récupère le noeud courant
    Noeud *courant = arbre->caracteres[keyTable];

    // On construit le code binaire depuis la feuille vers la racine
    std::vector<int> bits;
    if(courant->parent == nullptr && courant->valeur == "#") bits.push_back(0);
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
                std::bitset<8> b(octet);
                //std::cout << "cas 2 : Binaire : " << b << std::endl;
                octet = 0;
                count = 0;
            }
        }
    }
}

/*void printTree(Noeud* node, int indent = 0) {
    if (node == nullptr) return;

    // Affiche d'abord le sous-arbre droit
    printTree(node->enfant_droit, indent + 4);

    // Indentation
    if (indent > 0)
        std::cout << std::string(indent, ' ');

    // Affiche le noeud
    if (node->prec_gdbh != nullptr && node->suiv_gdbh != nullptr)
        std::cout << "[" << node->valeur << ":" << node->poids << ":" << node->prec_gdbh->valeur << ":" << node->suiv_gdbh->valeur << "]" << std::endl;
    else
    std::cout << "[" << node->valeur << ":" << node->poids << "]" << std::endl;

    // Sous-arbre gauche
    printTree(node->enfant_gauche, indent + 4);
}*/

std::string toString(Noeud *node) {
    if (node == nullptr) return "nullptr";
    else {
        std::string p;
        std::string g;
        std::string d;
        std::string pr;
        std::string s;
        if (node->parent == nullptr) p = "nullptr";
        else p = node->parent->valeur;

        if (node->enfant_gauche == nullptr) g = "nullptr";
        else g = node->enfant_gauche->valeur;

        if (node->enfant_droit == nullptr) d = "nullptr";
        else d = node->enfant_droit->valeur;

        if (node->prec_gdbh == nullptr) pr = "nullptr";
        else pr = node->prec_gdbh->valeur;

        if (node->suiv_gdbh == nullptr) s = "nullptr";
        else s = node->suiv_gdbh->valeur;

        return "{valeur:" + node->valeur + ",parent:" + p + ",gauche:" + g + ",droit:" + d + ",prec:" + pr + ",suiv:" + s + "}";
    }
}

/* Constructeurs */

/* Initialise un noeud */
Noeud *noeud(const std::string &val, int pds, Noeud *parent, Noeud *g, Noeud *d, Noeud *prec, Noeud *suiv) {
    Noeud *n = new Noeud;
    n->valeur = val;
    n->poids = pds;
    n->parent = parent;
    n->enfant_gauche = g;
    n->enfant_droit = d;
    n->prec_gdbh = prec;
    n->suiv_gdbh = suiv;
    return n;
}

/* Crée un arbre contenant uniquement la feuille "#" à la racine */
Arbre *arbreVide() {
    Arbre *a = new Arbre;
    a->racine = noeud("#", 0, nullptr, nullptr, nullptr, nullptr, nullptr);
    a->special = a->racine;
    a->caracteres.clear();
    a->caracteres["#"] = a->special;
    return a;
}

/* Primitives */

/* Remplace la feuille # par un noeud dont le fils gauche est la feuille #
   et le fils droit est un nouveau noeud contenant le nouveau symbole. */
void remplaceSpecial(Noeud *spec, const std::string &sym, Arbre *a) {
    Noeud *n2 = noeud(sym, 1, nullptr, nullptr, nullptr, spec, nullptr);
    Noeud *n1 = noeud("", 1, spec->parent, spec, n2, n2, spec->suiv_gdbh);

    n2->parent = n1;
    n2->suiv_gdbh = n1;

    spec->parent = n1;
    spec->suiv_gdbh = n2;

    if(n1->parent != nullptr) {
        (n1->parent)->enfant_gauche = n1;
    }

    if(n1->suiv_gdbh != nullptr) {
        (n1->suiv_gdbh)->prec_gdbh = n1;
    }

    a->caracteres[sym] = n2;

}

/* Retourne le dernier noeud dans le parcourt GDBH ayant le même poids que le noeuds donné en argument */
Noeud *finBloc(Noeud *q) {
    assert(q != nullptr);
    int poids = q->poids;
    std::cout << "Q poids : " << poids << std::endl;
    Noeud *temp = q;
    while(q != nullptr && q->poids == poids && temp->suiv_gdbh != nullptr && temp->suiv_gdbh->poids == poids) temp = temp->suiv_gdbh;
    return temp;
}

/* Retourne true si le chemin gamma est incrémentable ou false sinon */
bool gammaIncrementable(Noeud *q) {
    assert(q != nullptr);
    Noeud *temp = q;
    while(temp != nullptr){
        if(temp->suiv_gdbh == nullptr) return true;
        if(temp->poids >= temp->suiv_gdbh->poids) return false;
        temp = temp->parent;
    }
    return true;
}

/* Retourne le premier noeud dans le chemin du noeud Q à la racine 
   tel que son poids soit égal à celui d'après dans l'ordre GDBH. */
Noeud *trouverM(Noeud *Q) {
    if (Q == nullptr) return nullptr;
    if (Q->suiv_gdbh == nullptr) return Q;
    else if (Q->poids >= (Q->suiv_gdbh)->poids) return Q;
    else{
        //std::cout << "Il échange mal ? : " << Q << std::endl;
        return trouverM(Q->parent);
    }
}

/* Incrémente le poids de tous les noeuds 
   entre Q et Q_m dans le chemin direct à la racine */
void incrementerQaQM(Noeud *Q, Noeud *Q_m) {
    Noeud *n = Q;
    while (n != nullptr && n != Q_m) {
        n->poids++;
        //std::cout << "INC : " << n->valeur << ", " << n->poids << std::endl;
        n = n->parent;
    }
    if (n == Q_m) n->poids++;
    //std::cout << "INC : " << n->valeur << ", " << n->poids << std::endl;
}

void echange(Noeud *Q_m, Noeud *Q_b) {
    if (Q_m == Q_b) exit(1);
    std::cout << "Q_m : " << toString(Q_m) << std::endl;
    std::cout << "Q_b : " << toString(Q_b) << std::endl;
    // Cas où Q_m et Q_b sont frères
    if (Q_m->parent == Q_b->parent) {
        puts("MEME PARENTS\n");
        // Changements pour le père
        Noeud *pere = Q_m->parent;
        pere->enfant_gauche = Q_b;
        pere->enfant_droit = Q_m;
        if (Q_b->suiv_gdbh == pere) pere->prec_gdbh = Q_m;

        // Changements pour Q_m et Q_b
        Noeud *prec_m = Q_m->prec_gdbh;
        Noeud *suiv_b = Q_b->suiv_gdbh;
        Q_m->prec_gdbh = Q_b;
        Q_m->suiv_gdbh = Q_b->suiv_gdbh;

        Q_b->prec_gdbh = prec_m;
        Q_b->suiv_gdbh = Q_m;

        // Changements pour l'ancien précédent de Q_m dans l'ordre GDBH s'il existait
        if (prec_m != nullptr) prec_m->suiv_gdbh = Q_b;

        if (suiv_b != nullptr) suiv_b->prec_gdbh = Q_m;

    }
    
    // Cas où Q_m et Q_b ne sont pas frères
    else {
        // Cas où ils se suivent dans l'ordre GDBH
        if (Q_m->suiv_gdbh == Q_b) {
            puts("PARENTS != MAIS LIEN\n");
            (Q_m->parent)->enfant_droit = Q_b;
            (Q_b->parent)->enfant_gauche = Q_m;

            (Q_m->prec_gdbh)->suiv_gdbh = Q_b;
            (Q_b->suiv_gdbh)->prec_gdbh = Q_m;

            Noeud *prec_m = Q_m->prec_gdbh;
            Noeud *suiv_b = Q_b->suiv_gdbh;
            Noeud *pere_m = Q_m->parent;
            Q_m->suiv_gdbh = suiv_b;
            Q_m->prec_gdbh = Q_b;
            Q_m->parent = Q_b->parent;

            Q_b->prec_gdbh = prec_m;
            Q_b->suiv_gdbh = Q_m;
            Q_b->parent = pere_m;
        }

        // Cas où ils n'ont aucun lien 
        else {
            puts("RIEN EN COMMUN\n");
            Noeud *pere_m = Q_m->parent;
            if (pere_m->enfant_gauche == Q_m) pere_m->enfant_gauche = Q_b;
            else pere_m->enfant_droit = Q_b;
            Noeud *pere_b = Q_b->parent;
            if (pere_b->enfant_gauche == Q_b) pere_b->enfant_gauche = Q_m;
            else pere_b->enfant_droit = Q_m;
            Noeud *prec_m = Q_m->prec_gdbh;
            Noeud *suiv_m = Q_m->suiv_gdbh;

            Q_m->parent = Q_b->parent;
            Q_m->prec_gdbh = Q_b->prec_gdbh;
            if (Q_m->prec_gdbh != nullptr) (Q_m->prec_gdbh)->suiv_gdbh = Q_m;
            Q_m->suiv_gdbh = Q_b->suiv_gdbh;
            if (Q_m->suiv_gdbh != nullptr) (Q_m->suiv_gdbh)->prec_gdbh = Q_m;

            Q_b->parent = pere_m;
            Q_b->prec_gdbh = prec_m;
            if (Q_b->prec_gdbh != nullptr) (Q_b->prec_gdbh)->suiv_gdbh = Q_b;
            Q_b->suiv_gdbh = suiv_m;
            if (Q_b->suiv_gdbh != nullptr) (Q_b->suiv_gdbh)->prec_gdbh = Q_b;
        }
    }

    if (Q_m->prec_gdbh == Q_m) {
        puts("erreur lors de l'échange, prec m = m\n");
        //exit(1);
    }
    else if (Q_m->suiv_gdbh == Q_m ) {
        puts("erreur lors de l'échange, suiv m = m\n");
        //exit(1);
    }
    else if (Q_b->prec_gdbh == Q_b) {
        puts("erreur lors de l'échange, prec b = b\n");
        //exit(1);
    }
    else if (Q_b->suiv_gdbh == Q_b) {
        puts("erreur lors de l'échange, suiv b = b\n");
        //exit(1);
    }
}

/* Compression */

// TODO: fonction modification
Arbre *modification(Arbre *arbre, const std::string &symbole) {
    Noeud *q = nullptr;
    //afficherArbre(*arbre);
    if(arbre->racine == arbre->special){
        //std::cout << "L'arbre est vide : " << symbole << std::endl;
        remplaceSpecial(arbre->special, symbole, arbre);
        arbre->racine = arbre->special->parent;
        return arbre;
    }

    else if(arbre->caracteres.find(symbole) == arbre->caracteres.end()){
        //std::cout << "L'arbre ne contient pas le caractère : " << symbole << std::endl;
        q = arbre->special->parent;
        remplaceSpecial(arbre->special, symbole, arbre);
    }

    else{
        //std::cout << "L'arbre contient déjà le caractère : " << symbole << std::endl;
        q = arbre->caracteres[symbole];
        if((q->parent->enfant_droit == arbre->special || q->parent->enfant_gauche == arbre->special) && (q->parent == finBloc(q))){
            //puts("En plus je suis l'enfant et je suis fin bloc ! j'suis pas un boss ?");
            q->poids++;
            //std::cout << "nouveau poids Q : " << q->poids << std::endl; 
            q = q->parent;
        }
    }

    return traitement(arbre, q);
}

// TODO: fonction traitement
Arbre *traitement(Arbre *arbre, Noeud *noeud) {
    //puts("est-ce que je passe par là");
    //std::cout << "Q poids : " << noeud->poids << std::endl;
    if(gammaIncrementable(noeud)){
        //std::cout << "Le gamma est incrémentable !!!!" << std::endl;
        //std::cout << "poids de Q (" << noeud->valeur << ") : " << noeud->poids << std::endl;
        incrementerQaQM(noeud, arbre->racine);
        //puts("j'ai bien incrémenté :)))))))))");
        //std::cout << "poids de Q (" << noeud->valeur << ") : " << noeud->poids << std::endl;
        //afficherArbre(*arbre);
        //printTree(arbre->racine);
        return arbre;
    }
    else{
        //std::cout << "j'suis pas incrémentable :(" << std::endl;
        std::cout << "Q : " << toString(noeud) << std::endl;
        Noeud *m = trouverM(noeud);
        std::cout << "M trouvé : " << toString(m) << std::endl;
        Noeud *b = finBloc(m);
        std::cout << "B trouvé : " << toString(b) << std::endl;
        incrementerQaQM(noeud, m);
        puts("j'ai bien incrémenté :DDDDDDDD");
        echange(m, b);
        puts("j'me suis échangé x)");
        //printTree(arbre->racine);
        //afficherArbre(*arbre);
        std::cout << "Appel récursif de traitement sur : " << toString(m->parent) << std::endl;
        return traitement(arbre, m->parent);
    }
}

Noeud *parcourirNoeud(Noeud *source, int direction){
    if(source->valeur == "#" && source->parent == nullptr){
        return source;
    }
    if(direction == 0) return source->enfant_gauche;
    return source->enfant_droit;
}