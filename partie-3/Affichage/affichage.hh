#include <unordered_set>
#include "../Arbre/arbre.hh"
#include <string>

#ifndef AFFICHAGE_H
#define AFFICHAGE_H

void printNoeud(Noeud* n, std::string indent, bool last, std::unordered_set<Noeud*>& visites);
void afficherArbre(const Arbre& A);
std::string toString(Noeud *node);
void printTree(Noeud* node, int indent);
void printCodesArbre(const Arbre& arbre);
void printCodes(Noeud* n, const std::string& code);
void ecrireDot(Noeud *n, std::ofstream &out);
void afficherArbrePDF(const Arbre &A, const std::string &fichierPDF);

#endif