#ifndef COMPRESSION_H
#define COMPRESSION_H

#include "../Arbre/arbre.hh"

int compress_char(Arbre *arbre, std::string character, uint8_t &octet, int &count, std::ofstream &output);
Noeud *parcourirNoeud(Noeud *source, int direction);
int decompresse_huffman(char **argv);
int compresse_huffman(char **argv);

#endif