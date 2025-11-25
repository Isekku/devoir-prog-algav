#include <iostream>
#include <fstream>

#include "Arbre/arbre.hh"
#include "Compression/compression.hh"
#include "Affichage/affichage.hh"


int main(int argc, char **argv) {
    if (argc == 3 && strcmp(argv[1], "-c") == 0) return compresse_huffman(argc, argv);
    else if (argc == 3 && strcmp(argv[1], "-d") == 0) return decompresse_huffman(argc, argv);
    else{
        std::cout << "usage : " << argv[0] << " [-c, -d] <filename>" << std::endl;
        return 1;
    }
}
