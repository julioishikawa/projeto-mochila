#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "componente.h"

void bubbleSortNome(Componente componentes[], int total);
void insertionSortTipo(Componente componentes[], int total);
void selectionSortPrioridade(Componente componentes[], int total);

double medirTempo(void (*algoritmo)(), ...);

long obterComparacoesBubble(void);
long obterComparacoesInsertion(void);
long obterComparacoesSelection(void);

void executarOrdenacao(void);

#endif
