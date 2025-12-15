#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <list>

// Convertit un codepoint en UTF-8
int encode_utf8(unsigned int cp, unsigned char out[4]) {
    if (cp <= 0x7F) {
        out[0] = cp;
        return 1;
    } else if (cp <= 0x7FF) {
        out[0] = 0xC0 | (cp >> 6);
        out[1] = 0x80 | (cp & 0x3F);
        return 2;
    } else if (cp <= 0xFFFF) {
        out[0] = 0xE0 | (cp >> 12);
        out[1] = 0x80 | ((cp >> 6) & 0x3F);
        out[2] = 0x80 | (cp & 0x3F);
        return 3;
    } else {
        out[0] = 0xF0 | (cp >> 18);
        out[1] = 0x80 | ((cp >> 12) & 0x3F);
        out[2] = 0x80 | ((cp >> 6) & 0x3F);
        out[3] = 0x80 | (cp & 0x3F);
        return 4;
    }
}

// Mode 1 : ASCII imprimable
char random_ascii() {
    return (char)(32 + rand() % (126 - 32 + 1));
}

// Mode 2 : UTF-8 aléatoire 
int random_utf8_random(unsigned char out[4]) {
    unsigned int cp;
    while (1) {
        cp = rand() % 0x10FFFF;
        if (cp < 0xD800 || cp > 0xDFFF) break;
    }
    return encode_utf8(cp, out);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage : %s <A> <N> <mode> <fichier>\n", argv[0]);
        fprintf(stderr, "A : nombre de lettres dans l'alphabet de départ\n");
        fprintf(stderr, "N : nombre de caractères dans le fichier final\n");
        fprintf(stderr, "Modes :\n");
        fprintf(stderr, "  1 : ASCII uniforme\n");
        fprintf(stderr, "  2 : UTF-8 aléatoire\n");
        fprintf(stderr, "  3 : ASCII non uniforme\n");
        return 1;
    }

    int A = atoi(argv[1]);
    long N = atol(argv[2]);
    int mode = atoi(argv[3]);
    const char *filename = argv[4];

    if (N <= 0 || mode < 1 || mode > 3) {
        fprintf(stderr, "Arguments invalides : A et N doivent être > 0, mode doit être soit 1 soit 2\n");
        return 1;
    }

    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("Erreur ouverture");
        return 1;
    }

    srand(time(NULL));

    if (mode == 1) {
        std::list<char> list;
        int cpt = 0;
        while (cpt != A) {
            char c = random_ascii();
            if (std::find(list.begin(), list.end(), c) == list.end()) {
                list.push_back(c);
                cpt++;
            }
        }
        for (int i = 0; i < N; ++i) {
            //if (i % 100 == 0 && i != 0) {}//fputc('\n', f);
            //else {
                int r = rand() % A;
                auto it = list.begin();
                std::advance(it, r);
                fputc(*it, f);
            //}
        }
    }
    else if (mode == 2) {
        std::list<std::string> list;
        int cpt = 0;
        while (cpt != A) {
            unsigned char buf[4];
            int len = random_utf8_random(buf);
            std::string s(reinterpret_cast<char*>(buf), len);
            if (std::find(list.begin(), list.end(), s) == list.end()) {
                list.push_back(s);
                cpt++;
            }
        }
        for (int i = 0; i < N; ++i) {
            if (i % 100 == 0 && i != 0) fputc('\n', f);
            else {
                int r = rand() % A;
                auto it = list.begin();
                std::advance(it, r);
                fwrite(it->data(), 1, it->size(), f);
            }
        }
    }
    else if (mode == 3) {
        std::list<char> list;
        int cpt = 0;

        // Construction de l'alphabet
        while (cpt != A) {
            char c = random_ascii();
            if (std::find(list.begin(), list.end(), c) == list.end()) {
                list.push_back(c);
                cpt++;
            }
        }

        // Premier caractère = dominant
        char dominant = list.front();

        for (int i = 0; i < N; ++i) {
            int r = rand() % 100;
            if (r < 80) {
                // 80% du temps : caractère dominant
                fputc(dominant, f);
            } else {
                // 20% du temps : autre caractère
                int idx = 1 + rand() % (A - 1);
                auto it = list.begin();
                std::advance(it, idx);
                fputc(*it, f);
            }
        }
    }


    fclose(f);

    printf("Fichier généré : %s (%ld caractères, mode %d)\n", filename, N, mode);
    return 0;
}
