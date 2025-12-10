#include "affichage.hh"
#include "../Arbre/arbre.hh"
#include <iostream>
#include <string>
#include <fstream>
#include <cctype> 

using namespace std;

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

void printTree(Noeud* node, int indent) {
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

static std::string escapeForDot(const std::string &s) {
    std::string out;
    out.reserve(s.size());

    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;   // échappe les guillemets
            case '\\': out += "\\\\"; break;   // échappe les backslashes
            case '\n': out += "\\n";  break;   // remplacement des retours à la ligne
            case '\t': out += "\\t";  break;   // tabulations optionnel
            default:
                // éviter les apostrophes problématiques dans les labels Graphviz
                if (c == '\'')
                    out += "\\\'";
                else
                    out += c;
        }
    }
    return out;
}

void ecrireDot(Noeud *n, std::ofstream &out) {
    if (!n) return;

    if ((n->valeur).empty()) {
        out << "  \"" << n << "\" [shape=circle, fixedsize=true, width=2.0, height=2.0, style=filled, fontsize=20, fillcolor=\"#fff0f3\", fontname=\"DejaVu Sans Mono\", color=black, penwidth=2, label=\""
            << n->poids << "\"];\n"; 
    }
    else if (n->valeur == "special") {
        std::string val = escapeForDot(n->valeur);
        out << "  \"" << n << "\" [shape=circle, fixedsize=true, width=2.0, height=2.0, style=filled, fontsize=20, fillcolor=\"#cdeefd\", fontname=\"DejaVu Sans Mono\", color=black, penwidth=2, label=\""
            << val << "\"];\n";  
    }
    else {
        std::string val = escapeForDot(n->valeur);
        out << "  \"" << n << "\" [shape=circle, fixedsize=true, width=2.0, height=2.0, style=filled, fontsize=20, fillcolor=\"#ffdbe0\", fontname=\"DejaVu Sans Mono\", color=black, penwidth=2, label=\""
            << "\'" << val << "\'" << ", " << n->poids << "\"];\n";
    }
    // enfant gauche
    if (n->enfant_gauche) {
        out << "  \"" << n << "\" -> \"" << n->enfant_gauche << "\";\n";
        ecrireDot(n->enfant_gauche, out);
    }

    // enfant droit
    if (n->enfant_droit) {
        out << "  \"" << n << "\" -> \"" << n->enfant_droit << "\";\n";
        ecrireDot(n->enfant_droit, out);
    }
}

void afficherArbrePDF(const Arbre &A, const std::string &fichierPDF = "arbre.pdf") {
    if (!A.racine) {
        std::cerr << "Arbre vide, rien à afficher.\n";
        return;
    }

    // 1) Génération du .dot
    std::ofstream out("arbre.dot");
    out << "digraph arbre {\n";
    out << "  node [style=filled, color=lightpink];\n";
    out << "  edge [arrowhead=none];\n"; // pas de flèche
    ecrireDot(A.racine, out);
    out << "}\n";
    out.close();

    // 2) Export PDF via Graphviz
    std::string commande = "dot -Tpdf arbre.dot -o " + fichierPDF;
    int code = system(commande.c_str());

    if (code != 0) {
        std::cerr << "Fichier arbre.dot créé, mais il faut installer Graphviz !\n";
        std::remove(fichierPDF.c_str());
    } else {
        std::cout << "PDF généré : " << fichierPDF << "\n";
    }
}