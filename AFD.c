// afd.c
#include <stdio.h>
#include <stdlib.h>

static int es_mayus(int c) { return (c >= 'A' && c <= 'Z'); }
static int es_minus(int c) { return (c >= 'a' && c <= 'z'); }
static int es_digito(int c){ return (c >= '0' && c <= '9'); }
static int es_espacio(int c){ return (c==' '||c=='\t'||c=='\n'||c=='\r'); }

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: ./afd_tokens archivo.txt\n");
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        printf("NO ACEPTA\n");
        return 0;
    }

    // leer archivo completo
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (n < 0) {
        fclose(f);
        printf("NO ACEPTA\n");
        return 0;
    }

    char *buf = (char*)malloc((size_t)n + 1);
    if (!buf) {
        fclose(f);
        printf("NO ACEPTA\n");
        return 0;
    }

    size_t leidos = fread(buf, 1, (size_t)n, f);
    fclose(f);
    buf[leidos] = '\0';

    long i = 0;

    while (i < (long)leidos) {
        // START: saltar espacios
        while (i < (long)leidos && es_espacio((unsigned char)buf[i])) i++;
        if (i >= (long)leidos) break;

        unsigned char c = (unsigned char)buf[i];

        // START -> PLUS
        if (c == '+') {
            if (i + 1 < (long)leidos && buf[i + 1] == '+') {
                printf("INCR\n");
                i += 2;
            } else {
                printf("SUMA\n");
                i += 1;
            }

            // después de + o ++ no puede venir minúscula/dígito pegado
            if (i < (long)leidos) {
                unsigned char nxt = (unsigned char)buf[i];
                if (es_minus(nxt) || es_digito(nxt)) {
                    free(buf);
                    printf("NO ACEPTA\n");
                    return 0;
                }
            }
            continue;
        }

        // START -> ID
        if (es_mayus(c)) {
            long j = i + 1;
            while (j < (long)leidos) {
                unsigned char t = (unsigned char)buf[j];
                if (es_minus(t) || es_digito(t)) j++;
                else break;
            }

            // Validar separador / siguiente inicio permitido
            if (j < (long)leidos) {
                unsigned char nxt = (unsigned char)buf[j];
                if (!(es_espacio(nxt) || nxt == '+' || es_mayus(nxt))) {
                    free(buf);
                    printf("NO ACEPTA\n");
                    return 0;
                }
            }

            printf("ID ");
            for (long k = i; k < j; k++) putchar(buf[k]);
            putchar('\n');

            i = j;
            continue;
        }

        // símbolo inválido
        free(buf);
        printf("NO ACEPTA\n");
        return 0;
    }

    free(buf);
    return 0;
}