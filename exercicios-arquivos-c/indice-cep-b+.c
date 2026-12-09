#include <stdio.h>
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

int main() {
    //Abre o trem de enderecos para leitura binaria
    FILE* f = fopen("cep.dat", "rb");
    if (f == NULL) {
        printf("Nao consegui abrir o arquivo cep.dat\n");
        return 1;
    }

    //cria a arvore B+ vazia.
    //remove() apaga um indice antigo, pra poder rodar o programa de novo.
    //8   = tamanho da chave em bytes (o CEP tem 8 digitos)
    //300 = quantas chaves cabem em cada pagina da arvore
    remove("indice-cep.dat");
    bp_create_if_not_exists("indice-cep.dat", 8, 300);
    BP_TREE* arvore = bp_open("indice-cep.dat");
    if (arvore == NULL) {
        printf("Nao consegui criar o indice\n");
        fclose(f);
        return 1;
    }

    //Percorre o trem vagao por vagao.
    //para cada endereco, guarda na arvore: CEP -> numero do vagao.
    Endereco e;
    unsigned long posicao = 0;
    long repetidos = 0;

    while (fread(&e, sizeof(Endereco), 1, f) == 1) {
        if (!bp_insert(arvore, e.cep, posicao)) {
            repetidos++;
        }
        posicao++;
    }

    //mostra um resumo e fecha tudo
    printf("Enderecos lidos: %lu\n", posicao);
    printf("CEPs repetidos (ficou so o primeiro): %ld\n", repetidos);

    bp_close(arvore);
    fclose(f);
    return 0;
}
