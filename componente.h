#ifndef COMPONENTE_H
#define COMPONENTE_H

#define MAX_COMPONENTES 20
#define MAX_NOME 30
#define MAX_TIPO 20

typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int quantidade;
    int prioridade;
} Componente;

extern Componente mochila[MAX_COMPONENTES];
extern int total;
extern int ordenadoPorNome;

void mostrarComponentes(Componente componentes[], int total);
void cadastrarComponente(void);
void removerComponente(void);

#endif
