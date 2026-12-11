#ifndef LISTA_H
#define LISTA_H

#include <stdbool.h>
#include "carta.h"

typedef struct lista Lista;
typedef struct iterador_lista IteradorLista;

Lista *lista_criar(void);

void lista_destruir(Lista **l);

bool lista_inserir_inicio(Lista *l, Item elem);

bool lista_inserir_fim(Lista *l, Item elem);

bool lista_remover_inicio(Lista *l, Item *removido);

bool lista_remover_fim(Lista *l, Item *removido);

bool lista_vazia(const Lista *l);

int lista_tamanho(const Lista *l);

IteradorLista *iterador_criar(Lista *l);

void iterador_destruir(IteradorLista **it);

bool iterador_valido(const IteradorLista *it);

void iterador_avancar(IteradorLista *it);

void iterador_voltar(IteradorLista *it);

bool iterador_obter(const IteradorLista *it, Item *saida);

bool iterador_alterar(IteradorLista *it, Item elem);

bool iterador_remover_atual(IteradorLista *it, Item *removido);

#endif // LISTA_H
