#ifndef COMPRESSION_H
#define COMPRESSION_H

#include "../Arbre/arbre.hh"

void compress_char(Arbre *arbre, const char character, uint8_t &octet, int &count, std::ofstream &output);
Noeud *parcourirNoeud(Noeud *source, int direction);
int decompresse_huffman(int argc, char **argv);
int compresse_huffman(int argc, char **argv);

#endif