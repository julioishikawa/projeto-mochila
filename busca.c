#include <stdio.h>
#include <string.h>
#include <time.h>
#include "busca.h"
#include "componente.h"
#include "utils.h"

static long comparacoesBusca = 0;

int buscaBinariaPorNome(const Componente componentes[], int total, const char chave[]) {
    comparacoesBusca = 0;
    int esquerda = 0;
    int direita = total - 1;

    while (esquerda <= direita) {
        int meio = (esquerda + direita) / 2;
        comparacoesBusca++;
        int resultado = strcmp(chave, componentes[meio].nome);

        if (resultado == 0) {
            return meio;
        } else if (resultado < 0) {
            direita = meio - 1;
        } else {
            esquerda = meio + 1;
        }
    }
    return -1;
}

long obterComparacoesBusca(void) {
    return comparacoesBusca;
}

void executarBuscaBinaria(void) {
    if (!ordenadoPorNome) {
        printf("\nVoce PRECISA ordenar por NOME primeiro (opcao 4)!\n");
        pausarTela();
        return;
    }

    if (total == 0) {
        printf("Nenhum componente cadastrado.\n");
        pausarTela();
        return;
    }

    char chave[MAX_NOME];
    printf("\n--- BUSCA BINARIA POR COMPONENTE-CHAVE ---\n");
    printf("Nome do componente-chave: ");
    fgets(chave, MAX_NOME, stdin);
    removerNovaLinha(chave);

    if (chave[0] == '\0') {
        printf("Nome nao pode ser vazio.\n");
        pausarTela();
        return;
    }

    clock_t inicio = clock();
    int indice = buscaBinariaPorNome(mochila, total, chave);
    double tempo = (double)(clock() - inicio) / CLOCKS_PER_SEC;

    printf("\n--- RESULTADO DA BUSCA BINARIA ---\n");
    if (indice != -1) {
        printf("COMPONENTE-CHAVE ENCONTRADO!\n");
        printf("Posicao: %d\n", indice + 1);
        printf("Nome: %s\n", mochila[indice].nome);
        printf("Tipo: %s\n", mochila[indice].tipo);
        printf("Quantidade: %d\n", mochila[indice].quantidade);
        printf("Prioridade: %d\n", mochila[indice].prioridade);
    } else {
        printf("Componente-chave '%s' NAO ENCONTRADO!\n", chave);
    }
    printf("Comparacoes realizadas: %ld\n", obterComparacoesBusca());
    printf("Tempo: %.6f segundos\n", tempo);
    printf("----------------------------------------------\n");
    pausarTela();
}
