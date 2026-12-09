#include <stdio.h>

#define TAMANHO_BARRA 50   /* a maior barra do histograma tem 50 # */

int main(int argc, char** argv) {
    //Confere se o nome do arquivo veio no comando de linha
    if (argc != 2) {
        printf("Uso: %s nome_do_arquivo\n", argv[0]);
        return 1;
    }

    FILE* f = fopen(argv[1], "rb");
    if (f == NULL) {
        printf("Nao consegui abrir o arquivo %s\n", argv[1]);
        return 1;
    }

    //Um contador para cada byte possivel (0 a 255), todos comecando em 0
    unsigned long contador[256] = {0};
    unsigned long total = 0;

    //Le o arquivo byte por byte. fgetc devolve o byte lido (0 a 255)
    //ou EOF quando o arquivo acaba. O proprio byte e a posicao do contador
    int c;
    while ((c = fgetc(f)) != EOF) {
        contador[c]++;
        total++;
    }
    fclose(f);

    //Acha a maior contagem, pra calcular o tamanho das barras
    unsigned long maior = 0;
    int distintos = 0;
    for (int i = 0; i < 256; i++) {
        if (contador[i] > maior) maior = contador[i];
        if (contador[i] > 0) distintos++;
    }

    //Imprime a tabela so com os bytes que apareceram
    printf("Byte  Caractere  Quantidade   Porcentagem  Histograma\n");
    for (int i = 0; i < 256; i++) {
        if (contador[i] == 0) continue;

        //Como mostrar o caractere: os "invisiveis" ganham um nome
        char nome[8];
        if (i == '\n')                sprintf(nome, "\\n");
        else if (i == '\r')           sprintf(nome, "\\r");
        else if (i == '\t')           sprintf(nome, "\\t");
        else if (i == ' ')            sprintf(nome, "espaco");
        else if (i > 32 && i < 127)   sprintf(nome, "%c", i);
        else                          sprintf(nome, "-");

        int tamanho = (int)(contador[i] * TAMANHO_BARRA / maior);
        if (tamanho == 0) tamanho = 1;   //todo byte que apareceu ganha pelo menos 1 #

        printf("%4d  %-9s  %10lu  %10.4f%%  ", i, nome, contador[i],
               100.0 * contador[i] / total);
        for (int j = 0; j < tamanho; j++) putchar('#');
        putchar('\n');
    }

    printf("\nTotal de bytes lidos: %lu\n", total);
    printf("Bytes diferentes que apareceram: %d de 256\n", distintos);
    return 0;
}
