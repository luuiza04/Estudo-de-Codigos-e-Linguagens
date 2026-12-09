#include <stdio.h>
#include <string.h>
#include "bplus.h"

typedef struct _Endereco {
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char uf[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
} Endereco;

int main(int argc, char** argv) {
    //confere o CEP 
    if (argc != 2 || strlen(argv[1]) != 8) {
        printf("Uso: %s CEP   (8 digitos, sem traco. Ex.: %s 69907190)\n",
               argv[0], argv[0]);
        return 1;
    }

    //Abre o indice (a arvore) e os enderecos
    BP_TREE* arvore = bp_open("indice-cep.dat");
    if (arvore == NULL) {
        printf("Nao achei o indice. Rode o ./indexa primeiro.\n");
        return 1;
    }
    FILE* f = fopen("cep.dat", "rb");
    if (f == NULL) {
        printf("Nao consegui abrir o arquivo cep.dat\n");
        bp_close(arvore);
        return 1;
    }

    //Procura o CEP na arvore
    //Se achar, a arvore devolve em "posicao" o numero do vagao
    unsigned long posicao;
    if (bp_find(arvore, argv[1], &posicao)) {
        //pula direto para o vagao certo e le so ele
        Endereco e;
        fseek(f, posicao * sizeof(Endereco), SEEK_SET);
        if (fread(&e, sizeof(Endereco), 1, f) == 1) {
            printf("Logradouro: %.72s\n", e.logradouro);
            printf("Bairro:     %.72s\n", e.bairro);
            printf("Cidade:     %.72s\n", e.cidade);
            printf("UF:         %.2s\n", e.sigla);
            printf("CEP:        %.8s\n", e.cep);
        }
    } else {
        printf("CEP %s nao encontrado\n", argv[1]);
    }

    //Fecha tudo
    fclose(f);
    bp_close(arvore);
    return 0;
}
