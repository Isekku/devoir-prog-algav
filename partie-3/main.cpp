#include <iostream>
#include <fstream>

#include "Arbre/arbre.hh"
#include "Compression/compression.hh"
#include "Affichage/affichage.hh"


int main(int argc, char **argv) {
    if (argc == 4 && strcmp(argv[1], "-c") == 0) return compresse_huffman(argv);
    else if (argc == 4 && strcmp(argv[1], "-d") == 0) return decompresse_huffman(argv);
    else{
        std::cout << "usage : " << argv[0] << " [-c, -d] <filename> <outname>" << std::endl;
        return 1;
    }
}
