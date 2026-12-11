#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>
#include "carta.h"

typedef struct pilha Pilha;

Pilha *pilha_criar(int capacidade_inicial);

void pilha_destruir(Pilha **p);

bool pilha_empilhar(Pilha *p, Item elem);

bool pilha_desempilhar(Pilha *p, Item *removido);

bool pilha_topo(const Pilha *p, Item *topo);

bool pilha_vazia(const Pilha *p);

int pilha_tamanho(const Pilha *p);

#endif // PILHA_H
