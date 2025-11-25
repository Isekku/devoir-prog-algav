#ifndef ARBRE_H
#define ARBRE_H

#include <string>
#include <unordered_map>

/* Structures */
struct Noeud {
    std::string valeur;
    int poids;
    Noeud *parent;
    Noeud *enfant_gauche;
    Noeud *enfant_droit;
    Noeud *prec_gdbh;
    Noeud *suiv_gdbh;
};

/* Mémoire */
//void libererNoeud(Noeud *noeud);

struct Arbre {
    Noeud *racine;
    std::unordered_map<std::string, Noeud*> caracteres;
    Noeud *special;

    /*~Arbre() {
        libererNoeud(racine);
        racine = nullptr;
        caracteres.clear();
        special = nullptr;
    }*/
};

/* Constructeurs */
Noeud *noeud(const std::string &val, int pds, Noeud *parent, Noeud *g, Noeud *d, Noeud *prec, Noeud *suiv);
Arbre *arbreVide();

/* Primitives */
void remplaceSpecial(Noeud *spec, const std::string &sym, Arbre *a);
Noeud *finBloc(Noeud *Q);            
bool gammaIncrementable(Noeud *Q);       
Noeud *trouverM(Noeud *Q);
void incrementerQaQM(Noeud *Q, Noeud *Q_m);
void echange(Noeud *Q_m, Noeud *Q_b);

/* Compression */
Arbre *modification(Arbre *arbre, const std::string &symbole); 
Arbre *traitement(Arbre *arbre, Noeud *noeud);      
void compress_char(Arbre *arbre, const char character, uint8_t &octet, int &count, std::ofstream &output);
Noeud *parcourirNoeud(Noeud *source, int direction); 

#endif 