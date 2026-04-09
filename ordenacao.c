#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdarg.h>
#include "ordenacao.h"
#include "componente.h"
#include "utils.h"

static long comparacoesBubble = 0;
static long comparacoesInsertion = 0;
static long comparacoesSelection = 0;

void bubbleSortNome(Componente componentes[], int total) {
    comparacoesBubble = 0;
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            comparacoesBubble++;
            if (strcmp(componentes[j].nome, componentes[j + 1].nome) > 0) {
                Componente temp = componentes[j];
                componentes[j] = componentes[j + 1];
                componentes[j + 1] = temp;
            }
        }
    }
}

void insertionSortTipo(Componente componentes[], int total) {
    comparacoesInsertion = 0;
    for (int i = 1; i < total; i++) {
        Componente chave = componentes[i];
        int j = i - 1;
        while (j >= 0) {
            comparacoesInsertion++;
            if (strcmp(chave.tipo, componentes[j].tipo) < 0) {
                componentes[j + 1] = componentes[j];
                j--;
            } else {
                break;
            }
        }
        componentes[j + 1] = chave;
    }
}

void selectionSortPrioridade(Componente componentes[], int total) {
    comparacoesSelection = 0;
    for (int i = 0; i < total - 1; i++) {
        int indiceMaior = i;
        for (int j = i + 1; j < total; j++) {
            comparacoesSelection++;
            if (componentes[j].prioridade > componentes[indiceMaior].prioridade) {
                indiceMaior = j;
            }
        }
        if (indiceMaior != i) {
            Componente temp = componentes[i];
            componentes[i] = componentes[indiceMaior];
            componentes[indiceMaior] = temp;
        }
    }
}

double medirTempo(void (*algoritmo)(), ...) {
    va_list args;
    va_start(args, algoritmo);
    Componente *componentes = va_arg(args, Componente *);
    int total = va_arg(args, int);
    va_end(args);

    clock_t inicio = clock();
    ((void (*)(Componente[], int))algoritmo)(componentes, total);
    clock_t fim = clock();

    return (double)(fim - inicio) / CLOCKS_PER_SEC;
}

long obterComparacoesBubble(void) {
    return comparacoesBubble;
}

long obterComparacoesInsertion(void) {
    return comparacoesInsertion;
}

long obterComparacoesSelection(void) {
    return comparacoesSelection;
}

void executarOrdenacao(void) {
    if (total < 2) {
        printf("Precisa de pelo menos 2 componentes para ordenar.\n");
        pausarTela();
        return;
    }

    printf("\n--- ORGANIZAR MOCHILA ---\n");
    printf("1. Bubble Sort (por Nome)\n");
    printf("2. Insertion Sort (por Tipo)\n");
    printf("3. Selection Sort (por Prioridade)\n");
    printf("Escolha uma estrategia: ");

    int opcao;
    if (scanf("%d", &opcao) != 1) {
        printf("Opcao invalida.\n");
        limparBufferEntrada();
        return;
    }
    limparBufferEntrada();

    double tempo;
    switch (opcao) {
        case 1:
            tempo = medirTempo((void (*)())bubbleSortNome, mochila, total);
            printf("\nBubble Sort concluido!\n");
            printf("Comparacoes: %ld\n", obterComparacoesBubble());
            printf("Tempo: %.6f segundos\n", tempo);
            mostrarComponentes(mochila, total);
            ordenadoPorNome = 1;
            pausarTela();
            break;

        case 2:
            tempo = medirTempo((void (*)())insertionSortTipo, mochila, total);
            printf("\nInsertion Sort concluido!\n");
            printf("Comparacoes: %ld\n", obterComparacoesInsertion());
            printf("Tempo: %.6f segundos\n", tempo);
            mostrarComponentes(mochila, total);
            ordenadoPorNome = 0;
            pausarTela();
            break;

        case 3:
            tempo = medirTempo((void (*)())selectionSortPrioridade, mochila, total);
            printf("\nSelection Sort concluido!\n");
            printf("Comparacoes: %ld\n", obterComparacoesSelection());
            printf("Tempo: %.6f segundos\n", tempo);
            mostrarComponentes(mochila, total);
            ordenadoPorNome = 0;
            pausarTela();
            break;

        default:
            printf("Opcao invalida.\n");
            pausarTela();
    }
}
