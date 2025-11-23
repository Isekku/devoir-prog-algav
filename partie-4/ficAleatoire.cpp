#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unordered_map>
#include <random>

bool verifier_extension(const char *filename, const char *ext) {
    const char *point = strrchr(filename, '.'); 
    if (!point) return false;                    
    return strcmp(point, ext) == 0;             
}

int alea(int nb) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, nb - 1);
    return dist(gen);
}

void genererFichierAleatoire(const char *filename, int nb) {
    FILE *ft = fopen(filename, "wb");
    if (!ft) {
        perror("Erreur lors de l'ouverture du fichier textuel");
        return;
    }

    std::unordered_map<unsigned char, int> caracteres;
    int val = 1;
    for (int i = 0; i < nb; i += val) {
        int rd = alea(5);
        int rand = alea(222) + 33;
        unsigned char c = static_cast<unsigned char>(rand);
        if (rd == 0) {
            int r = alea(5) + 2;
            caracteres[c] = r;
            val = r;
        }
        else {
            caracteres[c] = 1;
            val = 1;
        }
    }

    for (int i = 0; i < nb; ++i) {
        unsigned char c;
        int total_occ = 0;
        for (auto &[ch, occ] : caracteres) total_occ += occ;
        int random = alea(total_occ);
        int cpt = 0;
        for (auto &[ch, occ] : caracteres) {
            cpt += occ;
            if (random < cpt) {
                c = ch;
                break;
            }
        }
        fputc(c, ft);
        caracteres[c]--;
        if (caracteres[c] == 0) caracteres.erase(c);
    }

    fclose(ft);
}

int main (int argc, char * argv[]) {
    if (argc != 3) {
        printf("Usage : %s <nombre_caractères> <fic.txt>\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    char *filename = argv[2];
    if (!verifier_extension(filename, ".txt")) {
        printf("Il faut un fichier textuel \".txt\"\n");
        return 1;
    }
    genererFichierAleatoire(filename, N);
}