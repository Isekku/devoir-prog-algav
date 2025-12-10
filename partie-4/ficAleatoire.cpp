#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    if (argc != 4) {
        fprintf(stderr, "Usage : %s <N> <mode> <fichier>\n", argv[0]);
        fprintf(stderr, "Modes :\n");
        fprintf(stderr, "  1 : ASCII uniforme\n");
        fprintf(stderr, "  2 : UTF-8 aléatoire\n");
        return 1;
    }

    long N = atol(argv[1]);
    int mode = atoi(argv[2]);
    const char *filename = argv[3];

    if (N <= 0 || mode < 1 || mode > 2) {
        fprintf(stderr, "Arguments invalides : N doit être > 0, mode doit être soit 1 soit 2\n");
        return 1;
    }

    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("Erreur ouverture");
        return 1;
    }

    srand(time(NULL));

    for (long i = 0; i < N; i++) {
        char c;
        // Un retour à la ligne tous les 100 caractères
        if (i % 100 == 0) {
            char c = '\n';
            fputc(c, f);
        }
        else if (mode == 1) {
            char c = random_ascii();
            fputc(c, f);
        } else {
            unsigned char buf[4];
            int len = random_utf8_random(buf);
            fwrite(buf, 1, len, f);
        }
    }

    fclose(f);

    printf("Fichier généré : %s (%ld caractères, mode %d)\n", filename, N, mode);
    return 0;
}
