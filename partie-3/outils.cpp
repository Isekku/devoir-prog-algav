#include "outils.hh"

#include <iostream>
#include <string>
#include <unordered_map>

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
    return a;
}

/* Primitives */

/* Remplace la feuille # par un noeud dont le fils gauche est la feuille #
   et le fils droit est un nouveau noeud contenant le nouveau symbole. */
void remplaceSpecial(Noeud *spec, const std::string &sym, Arbre *a) {
    Noeud *old_suiv = spec->suiv_gdbh;
    Noeud *n1 = noeud("", 1, spec->parent, spec, nullptr, nullptr, old_suiv);
    Noeud *n2 = noeud(sym, 1, n1, nullptr, nullptr, spec, n1);

    n1->enfant_droit = n2;
    spec->suiv_gdbh = n2;
    n2->suiv_gdbh = n1;
    n1->suiv_gdbh = old_suiv;
    n2->prec_gdbh = spec;
    n1->prec_gdbh = n2;
    if (old_suiv) old_suiv->prec_gdbh = n1;
    spec->parent = n1;
    a->caracteres[sym] = n2;
    a->special = spec;
}

/* TODO: primitive finBloc */
Noeud *finBloc(Noeud *q) {
    // Implémentation dépend de ta définition de l'ordre GDBH.
    return nullptr;
}

/* TODO: primitive gammaIncrementable */
bool gammaIncrementable(Noeud *q) {
    return false;
}

/* Retourne le premier noeud dans le chemin du noeud Q à la racine 
   tel que son poids soit égal à celui d'après dans l'ordre GDBH. */
Noeud *trouverM(Noeud *Q) {
    if (Q == nullptr) return nullptr;
    if (Q->suiv_gdbh == nullptr) return Q;
    else if (Q->poids == (Q->suiv_gdbh)->poids) return Q;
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

/* Echange entre le sous-arbre enraciné en Q_m avec le sous-arbre enraciné en Q_b */
void echange (struct Noeud *Q_m, struct Noeud *Q_b) { 
    struct Noeud* parent = Q_m->parent; 
    struct Noeud* prec = Q_m->prec_gdbh; 
    struct Noeud* suiv = Q_m->suiv_gdbh; 
    Q_m->parent = Q_b->parent; 
    if (Q_b->prec_gdbh == Q_m) Q_m->prec_gdbh = Q_b;
    else Q_m->prec_gdbh = Q_b->prec_gdbh; 
    Q_m->suiv_gdbh = Q_b->suiv_gdbh; 
    Q_b->parent = parent; 
    Q_b->prec_gdbh = prec;
    if (suiv == Q_b) Q_b->suiv_gdbh = Q_m; 
    else Q_b->suiv_gdbh = suiv;

    if (Q_m->prec_gdbh != nullptr) (Q_m->prec_gdbh)->suiv_gdbh = Q_m;
    if (Q_m->suiv_gdbh != nullptr) (Q_m->suiv_gdbh)->prec_gdbh = Q_m;

    if (Q_b->prec_gdbh != nullptr) (Q_b->prec_gdbh)->suiv_gdbh = Q_b;
    if (Q_b->suiv_gdbh != nullptr) (Q_b->suiv_gdbh)->prec_gdbh = Q_b;

    if (Q_m->parent == Q_b->parent) {
        struct Noeud *gauche = (Q_m->parent)->enfant_gauche;
        (Q_m->parent)->enfant_gauche = (Q_m->parent)->enfant_droit;
        (Q_m->parent)->enfant_droit = gauche;
    }
}

/* Compression */

// TODO: fonction modification
Arbre *modification(Arbre *arbre, const std::string &symbole) {
    return nullptr;
}

// TODO: fonction traitement
Arbre *traitement(Arbre *arbre, Noeud *noeud) {
    return nullptr;
}
