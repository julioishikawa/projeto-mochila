#include <stdio.h>
#include "componente.h"
#include "ordenacao.h"
#include "busca.h"
#include "utils.h"

void exibirCabecalho(void) {
    printf("\n==============================================================\n");
    printf("   PLANO DE FUGA - CODIGO DA ILHA (NIVEL MESTRE)\n");
    printf("==============================================================\n");
    printf("Itens na Mochila: %d/%d\n", total, MAX_COMPONENTES);
    printf("Status da Ordenacao por Nome: %s\n",
           ordenadoPorNome ? "ORDENADO" : "NAO ORDENADO");
}

int main(void) {
    int opcao;

    printf("PREPARANDO PLANO DE FUGA...\n\n");

    do {
        exibirCabecalho();
        printf("\n1. Adicionar Componente\n");
        printf("2. Descartar Componente\n");
        printf("3. Listar Componentes (Inventario)\n");
        printf("4. Organizar Mochila (Ordenar Componentes)\n");
        printf("5. Busca Binaria por Componente-Chave (por nome)\n");
        printf("0. ATIVAR TORRE DE FUGA (Sair)\n");
        printf("--------------------------------------------------------------\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida.\n");
            limparBufferEntrada();
            continue;
        }
        limparBufferEntrada();

        switch (opcao) {
            case 1:
                cadastrarComponente();
                break;
            case 2:
                removerComponente();
                break;
            case 3:
                mostrarComponentes(mochila, total);
                pausarTela();
                break;
            case 4:
                executarOrdenacao();
                break;
            case 5:
                executarBuscaBinaria();
                break;
            case 0:
                printf("\nTorre ativada. Boa fuga!\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
