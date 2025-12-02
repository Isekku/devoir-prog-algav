#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string>
#include <iostream>
#include <fstream>
#include <ios>

bool verifier_extension(const char *filename, const char *ext) {
    const char *point = strrchr(filename, '.'); 
    if (!point) return false;                    
    return strcmp(point, ext) == 0;             
}

char valueToHex(int value) {
    if (value < 0 || value > 15) return '?';
    if (value < 10) return '0' + value;
    return 'A' + (value - 10);
}

void lecture (std::string filename) {
    std::ifstream fb(filename, std::ios::binary);

    char octet;
    while (fb.get(octet)) {
        for (int i = 7; i >= 0; i--) {
            printf("%c", (octet & (1 << i)) ? '1' : '0');
        }
        printf(" ");
    }

    printf("\n");
    fb.close();
}

void ecriture (std::string ficText, std::string ficBin) {

    std::ifstream ft(ficText, std::ios::binary);
    if (!ft.is_open()) {
        std::cerr << "Erreur: impossible d'ouvrir " << ficText << "\n";
    }

    std::ofstream fb(ficBin, std::ios::binary);
    if (!fb.is_open()) {
        std::cerr << "Erreur: impossible d'ouvrir " << ficBin << "\n";
    }

    char bit;
    int compteur = 0;
    int v1 = 0;
    int v2 = 0;

    while (ft.get(bit)) {
        if (bit != '0' && bit != '1') continue;

        int b = bit - '0';

        if (compteur < 4) {
            v1 = (v1 << 1) | b;
        } else {
            v2 = (v2 << 1) | b;
        }

        compteur++;

        if (compteur == 8) {
            unsigned char octet = (v1 << 4) | v2;
            fb.put(octet);
            compteur = 0;
            v1 = 0;
            v2 = 0;
        }
    }

    if (compteur > 0) {
        if (compteur <= 4) {
            v1 <<= (4 - compteur);
            v2 = 0;
        } else {
            v2 <<= (8 - compteur);
        }
        unsigned char octet = (v1 << 4) | v2;
        fb.put(octet);
    }

    ft.close();
    fb.close();
}

int main (int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage :\n");
        printf("%s -l <fic.bin>\n", argv[0]);
        printf("%s -e <fic1.txt> <fic2.bin>\n", argv[0]);
        return 1;
    }

    char *mode = argv[1];

    if (strcmp(mode, "-l") != 0 && strcmp(mode, "-e") != 0) {
        printf("Mode non valide ! Utilisez -l ou -e.\n");
        return 1;
    }
    
    /* Cas où on veut lire un fichier binaire */
    if (strcmp(mode, "-l") == 0) {
        char *filename = argv[2];
        /*
        if (!verifier_extension(filename, ".bin")) {
            printf("Il faut un fichier binaire \".bin\" pour le mode lecture\n");
            return 1;
        }
        */
        lecture(filename);
    }

    /* Cas où on veut écrire le contenu du fichier texte dans le fichier binaire */
    if (strcmp(mode, "-e") == 0) {
        char *filenameText = argv[2];
        char *filenameBin = argv[3];
        if (!verifier_extension(filenameText, ".txt") || !verifier_extension(filenameBin, ".bin")) {
            printf("Il faut un fichier textuel \".txt\" et un fichier binaire \".bin\" pour en mode écriture\n");
            return 1;
        }
        ecriture(filenameText, filenameBin);
    }

    return 0;
}