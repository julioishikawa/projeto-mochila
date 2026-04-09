#include <stdio.h>
#include <string.h>
#include "componente.h"
#include "utils.h"

Componente mochila[MAX_COMPONENTES];
int total = 0;
int ordenadoPorNome = 0;

void mostrarComponentes(Componente componentes[], int total) {
    printf("\n--- INVENTARIO ATUAL (%d/%d) ---\n", total, MAX_COMPONENTES);
    printf("--------------------------------------------------------------------------\n");
    if (total == 0) {
        printf("Nenhum componente cadastrado ainda.\n");
    } else {
        printf("%-3s | %-28s | %-12s | %-10s | %s\n",
               "N",
               "NOME",
               "TIPO",
               "QUANTIDADE",
               "PRIORIDADE");
        printf("--------------------------------------------------------------------------\n");
        for (int i = 0; i < total; i++) {
            printf("%-3d | %-28s | %-12s | %-10d | %d\n",
                   i + 1,
                   componentes[i].nome,
                   componentes[i].tipo,
                   componentes[i].quantidade,
                   componentes[i].prioridade);
        }
    }
    printf("--------------------------------------------------------------------------\n");
}

void cadastrarComponente(void) {
    if (total >= MAX_COMPONENTES) {
        printf("\nLimite de %d componentes atingido!\n", MAX_COMPONENTES);
        return;
    }

    printf("\n--- COLETANDO NOVO COMPONENTE ---\n");

    printf("Nome: ");
    fgets(mochila[total].nome, MAX_NOME, stdin);
    removerNovaLinha(mochila[total].nome);

    if (mochila[total].nome[0] == '\0') {
        printf("Nome nao pode ser vazio.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        if (strcmp(mochila[i].nome, mochila[total].nome) == 0) {
            printf("Ja existe um componente com esse nome!\n");
            return;
        }
    }

    printf("Tipo (controle, suporte, propulsao): ");
    fgets(mochila[total].tipo, MAX_TIPO, stdin);
    removerNovaLinha(mochila[total].tipo);

    if (!tipoValido(mochila[total].tipo)) {
        printf("Tipo invalido! Use: controle, suporte ou propulsao.\n");
        return;
    }

    printf("Quantidade: ");
    if (scanf("%d", &mochila[total].quantidade) != 1) {
        printf("Quantidade invalida.\n");
        limparBufferEntrada();
        return;
    }
    limparBufferEntrada();

    if (mochila[total].quantidade < 1) {
        printf("Quantidade deve ser maior que zero.\n");
        return;
    }

    printf("Prioridade de Montagem (1-10): ");
    if (scanf("%d", &mochila[total].prioridade) != 1) {
        printf("Prioridade invalida.\n");
        limparBufferEntrada();
        return;
    }
    limparBufferEntrada();

    if (mochila[total].prioridade < 1 || mochila[total].prioridade > 10) {
        printf("Prioridade deve estar entre 1 e 10.\n");
        return;
    }

    total++;
    ordenadoPorNome = 0;
    printf("\nComponente '%s' adicionado!\n", mochila[total - 1].nome);
    mostrarComponentes(mochila, total);
    pausarTela();
}

void removerComponente(void) {
    if (total == 0) {
        printf("Nenhum componente para remover.\n");
        return;
    }

    char nome[MAX_NOME];
    printf("\n--- DESCARTAR COMPONENTE ---\n");
    printf("Nome do componente a remover: ");
    fgets(nome, MAX_NOME, stdin);
    removerNovaLinha(nome);

    for (int i = 0; i < total; i++) {
        if (strcmp(mochila[i].nome, nome) == 0) {
            for (int j = i; j < total - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            total--;
            ordenadoPorNome = 0;
            printf("\nComponente '%s' descartado!\n", nome);
            mostrarComponentes(mochila, total);
            pausarTela();
            return;
        }
    }

    printf("Componente nao encontrado.\n");
    pausarTela();
}
