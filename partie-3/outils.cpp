#include "outils.hh"

#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <cassert>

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
void remplaceSpecial(const std::string &sym, Arbre *a) {
    Noeud *old_suiv = a->special->suiv_gdbh;
    Noeud *n1 = noeud("", 1, a->special->parent, a->special, nullptr, nullptr, old_suiv);
    Noeud *n2 = noeud(sym, 1, n1, nullptr, nullptr, a->special, n1);

    Noeud *p_spe = a->special->parent;

    n1->enfant_droit = n2;
    a->special->suiv_gdbh = n2;
    n2->suiv_gdbh = n1;
    n1->suiv_gdbh = old_suiv;
    n2->prec_gdbh = a->special;
    n1->prec_gdbh = n2;
    if (old_suiv) old_suiv->prec_gdbh = n1;
    a->special->parent = n1;
    a->caracteres[sym] = n2;

    if(p_spe != nullptr) p_spe -> enfant_gauche = n1;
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
    else if (Q->poids == (Q->suiv_gdbh)->poids) return Q;
    else{
        std::cout << "Il échange mal ? : " << Q << std::endl;
        return trouverM(Q->parent);
    }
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
    if(Q_m == Q_b) return; // rien faire si c'est le même noeud

    /* Echanger le fils gauche et le fils droit s'ils ont le même père */
    if (Q_m->parent == Q_b->parent) {
        puts("MEME PARENT");
        struct Noeud *gauche = (Q_m->parent)->enfant_gauche;
        (Q_m->parent)->enfant_gauche = (Q_m->parent)->enfant_droit;
        (Q_m->parent)->enfant_droit = gauche;
        Q_m->parent->prec_gdbh = Q_m;
        Q_m->prec_gdbh = Q_b;
        Q_b->suiv_gdbh = Q_m;
    }

    /* Cas où ils n'ont pas le même parent */
    else {
        puts("PARENTS DIFF");
        if ((Q_m->parent)->enfant_gauche == Q_m){
            puts("Si je suis l'enfant gauche de mon parent (Q_m)");
            (Q_m->parent)->enfant_gauche = Q_b;
        }
        else { 
            puts("Si je suis l'enfant droit de mon parent (Q_m)");
            (Q_m->parent)->enfant_droit = Q_b;
            (Q_m->parent)->prec_gdbh = Q_b;
        }
        Q_b->parent = (Q_m->parent);

        if ((Q_b->parent)->enfant_gauche == Q_b){
            puts("Si je suis l'enfant gauche de mon parent (Q_b)");
            (Q_b->parent)->enfant_gauche = Q_m;
        }
        else {
            puts("Si je suis l'enfant droit de mon parent (Q_b)");
            (Q_b->parent)->enfant_droit = Q_m;
            (Q_b->parent)->prec_gdbh = Q_m;
        }
        Q_m->parent = (Q_b->parent);

        struct Noeud* prec_m = Q_m->prec_gdbh; 
        struct Noeud* suiv_m = Q_m->suiv_gdbh; 

        if (Q_b->prec_gdbh == Q_m){
            puts("verification a");
            Q_m->prec_gdbh = Q_b;
        }
        else{
            puts("verification b");
            Q_m->prec_gdbh = Q_b->prec_gdbh;
        }
        Q_m->suiv_gdbh = Q_b->suiv_gdbh; 

        Q_b->prec_gdbh = prec_m;
        Q_b->suiv_gdbh = suiv_m;
    }    

    puts("suivant du gamin");
    (Q_m->prec_gdbh)->suiv_gdbh = Q_b;
}

/* Compression */

// TODO: fonction modification
Arbre *modification(Arbre *arbre, const std::string &symbole) {
    Noeud *q = nullptr;
    afficherArbre(*arbre);
    if(arbre->racine == arbre->special){
        std::cout << "L'arbre est vide : " << symbole << std::endl;
        remplaceSpecial(symbole, arbre);
        arbre->racine = arbre->special->parent;
        return arbre;
    }

    else if(arbre->caracteres.find(symbole) == arbre->caracteres.end()){
        std::cout << "L'arbre ne contient pas le caractère : " << symbole << std::endl;
        q = arbre->special->parent;
        remplaceSpecial(symbole, arbre);
    }

    else{
        std::cout << "L'arbre contient déjà le caractère : " << symbole << std::endl;
        q = arbre->caracteres[symbole];
        if((q->parent->enfant_droit == arbre->special || q->parent->enfant_gauche == arbre->special) && (q->parent == finBloc(q))){
            puts("En plus je suis l'enfant et je suis fin bloc ! j'suis pas un boss ?");
            q->poids = 1;
            q = q->parent;
        }
    }

    return traitement(arbre, q);
}

// TODO: fonction traitement
Arbre *traitement(Arbre *arbre, Noeud *noeud) {
    puts("est-ce que je passe par là");
    if(gammaIncrementable(noeud)){
        std::cout << "Le gamma est incrémentable !!!!" << std::endl;
        incrementerQaQM(noeud, arbre->racine);
        puts("j'ai bien incrémenté :)))))))))");
        //afficherArbre(*arbre);
        return arbre;
    }
    else{
        std::cout << "j'suis pas incrémentable :(" << std::endl;
        Noeud *m = trouverM(noeud);
        puts("j'ai bien trouverM :)))))))))");
        Noeud *b = finBloc(noeud);
        puts("j'ai bien finBloc :)))))))))");
        incrementerQaQM(noeud, m);
        puts("j'ai bien incrémenté :DDDDDDDD");
        echange(m, b);
        puts("j'me suis échangé x)");
        //afficherArbre(*arbre);
        return traitement(arbre, m->parent);
    }
}
