#include <stdio.h>
#include <string.h>
#include "utils.h"

void removerNovaLinha(char *texto) {
    size_t tamanho = strlen(texto);
    if (tamanho > 0 && texto[tamanho - 1] == '\n') {
        texto[tamanho - 1] = '\0';
    }
}

void limparBufferEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        ;
    }
}

void pausarTela(void) {
    printf("\nPressione Enter para continuar...");
    getchar();
}

int tipoValido(const char *tipo) {
    const char *tiposValidos[] = {"controle", "suporte", "propulsao"};
    for (int i = 0; i < 3; i++) {
        if (strcmp(tipo, tiposValidos[i]) == 0) {
            return 1;
        }
    }
    return 0;
}
