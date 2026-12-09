#include<stdio.h>
#include<string.h>
#include "bplus.h"

#define TAM_LINHA 2048
#define TAM_NIS 11
#define COLUNA_NIS 6

int pegaChave(const char* linha, int coluna, char chave[TAM_NIS]) {
    int atual = 0;
    const char* p = linha;

    //anda ate o comeco da coluna desejada, contando os ';'
    while (atual < coluna) {
        p = strchr(p, ';');
        if (p == NULL) return 0;   //a linha tem menos colunas 
        p++;
        atual++;
    }

    //copia ate o proximo ';' ou fim da linha, pulando as aspas
    memset(chave, ' ', TAM_NIS);
    int n = 0;
    while (*p != ';' && *p != '\n' && *p != '\r' && *p != '\0') {
        if (*p != '"' && n < TAM_NIS) {
            chave[n] = *p;
            n++;
        }
        p++;
    }
    return n > 0;
}

int main(int argc, char** argv) {
    if (argc != 4) {
        printf("Uso: %s arquivo1.csv arquivo2.csv saida.csv\n", argv[0]);
        return 1;
    }

    FILE* f1 = fopen(argv[1], "rb");
    FILE* f2 = fopen(argv[2], "rb");
    FILE* saida = fopen(argv[3], "wb");
    if (f1 == NULL || f2 == NULL || saida == NULL) {
        printf("Nao consegui abrir algum dos arquivos\n");
        return 1;
    }

    char linha[TAM_LINHA];
    char chave[TAM_NIS];

    //1: indexar o arquivo 2
    remove("indice-nis.dat");
    bp_create_if_not_exists("indice-nis.dat", TAM_NIS, 300);
    BP_TREE* arvore = bp_open("indice-nis.dat");
    if (arvore == NULL) {
        printf("Nao consegui criar o indice\n");
        return 1;
    }

    fgets(linha, TAM_LINHA, f2);          //pula o cabecalho
    long linhas2 = 0;
    unsigned long posicao = ftell(f2);    //onde comeca a proxima linha
    while (fgets(linha, TAM_LINHA, f2) != NULL) {
        if (pegaChave(linha, COLUNA_NIS, chave)) {
            bp_insert(arvore, chave, posicao);   //NIS -> posicao da linha
        }
        linhas2++;
        posicao = ftell(f2);
    }

    //2: percorrer o arquivo 1 e buscar na arvore
    fgets(linha, TAM_LINHA, f1);          //cabecalho do arquivo 1
    fputs(linha, saida);                  // a saida usa o mesmo cabecalho

    long linhas1 = 0, nosDois = 0;
    unsigned long achou;
    while (fgets(linha, TAM_LINHA, f1) != NULL) {
        linhas1++;
        if (pegaChave(linha, COLUNA_NIS, chave) && bp_find(arvore, chave, &achou)) {
            fputs(linha, saida);          //NIS esta nos dois arquivos
            nosDois++;
        }
    }

    printf("Linhas no arquivo 1: %ld\n", linhas1);
    printf("Linhas no arquivo 2: %ld\n", linhas2);
    printf("Pagamentos do arquivo 1 cujo NIS tambem esta no arquivo 2: %ld\n", nosDois);

    bp_close(arvore);
    fclose(f1);
    fclose(f2);
    fclose(saida);
    return 0;
}
