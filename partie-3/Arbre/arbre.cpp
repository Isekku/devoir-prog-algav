#include "arbre.hh"
#include "../Affichage/affichage.hh"

#include <assert.h>
#include <iostream>
#include <string>
#include <stdio.h>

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
    a->racine = noeud("special", 0, nullptr, nullptr, nullptr, nullptr, nullptr);
    a->special = a->racine;
    a->caracteres.clear();
    a->caracteres["special"] = a->special;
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
    else return trouverM(Q->parent);
}

/* Incrémente le poids de tous les noeuds 
   entre Q et Q_m dans le chemin direct à la racine */
void incrementerQaQM(Noeud *Q, Noeud *Q_m) {
    Noeud *n = Q;
    while (n != nullptr && n != Q_m) {
        n->poids++;
        n = n->parent;
    }
    if (n == Q_m) n->poids++;
}

void echange(Noeud *Q_m, Noeud *Q_b) {
    if (Q_m == Q_b) exit(1);

    // Cas où Q_m et Q_b sont frères
    if (Q_m->parent == Q_b->parent) {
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
}

/* Compression */

/*

*/
Arbre *modification(Arbre *arbre, const std::string &symbole) {
    Noeud *q = nullptr;
    if(arbre->racine == arbre->special){
        remplaceSpecial(arbre->special, symbole, arbre);
        arbre->racine = arbre->special->parent;
        return arbre;
    }

    else if(arbre->caracteres.find(symbole) == arbre->caracteres.end()){
        q = arbre->special->parent;
        remplaceSpecial(arbre->special, symbole, arbre);
    }

    else{
        q = arbre->caracteres[symbole];
        if((q->parent->enfant_droit == arbre->special || q->parent->enfant_gauche == arbre->special) && (q->parent == finBloc(q))){
            q->poids++;
            q = q->parent;
        }
    }

    return traitement(arbre, q);
}

/*

*/
Arbre *traitement(Arbre *arbre, Noeud *noeud) {
    if(gammaIncrementable(noeud)){
        incrementerQaQM(noeud, arbre->racine);
        return arbre;
    }
    else{
        Noeud *m = trouverM(noeud);
        Noeud *b = finBloc(m);

        incrementerQaQM(noeud, m);
        echange(m, b);

        return traitement(arbre, m->parent);
    }
}

void libererNoeud(Noeud* n) {
    if (n == nullptr) return;

    libererNoeud(n->enfant_gauche);
    libererNoeud(n->enfant_droit);

    delete n;
}