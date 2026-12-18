/**
 * @file pilha.h
 * @brief TAD Pilha (LIFO) com armazenamento sequencial e crescimento dinamico.
 *
 * Os elementos ficam em um vetor alocado dinamicamente. Quando o vetor enche,
 * a capacidade e dobrada (realloc), o que da custo amortizado O(1) por insercao.
 * A estrutura interna e opaca: o usuario so enxerga o ponteiro Pilha*.
 */
#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>
#include "carta.h"

/** Tipo opaco da pilha. */
typedef struct pilha Pilha;

/**
 * @brief Cria uma pilha vazia.
 * @param capacidade_inicial Numero de elementos reservados (deve ser > 0).
 * @return Nova pilha, ou NULL se a capacidade for invalida ou faltar memoria.
 * @note Complexidade: O(1).
 */
Pilha *pilha_criar(int capacidade_inicial);

/**
 * @brief Libera a pilha e coloca o ponteiro do chamador em NULL.
 * @param p Endereco do ponteiro da pilha. NULL ou *p == NULL e ignorado.
 * @note Complexidade: O(1).
 */
void pilha_destruir(Pilha **p);

/**
 * @brief Insere um elemento no topo, dobrando a capacidade se estiver cheia.
 * @return true em caso de sucesso; false se p for NULL ou a realocacao falhar
 *         (nesse caso a pilha permanece intacta).
 * @note Complexidade: O(1) amortizado.
 */
bool pilha_empilhar(Pilha *p, Item elem);

/**
 * @brief Remove o elemento do topo.
 * @param p Pilha alvo.
 * @param removido Recebe o elemento removido; pode ser NULL se o valor for descartado.
 * @return true em caso de sucesso; false se a pilha for NULL ou estiver vazia.
 * @note Complexidade: O(1).
 */
bool pilha_desempilhar(Pilha *p, Item *removido);

/**
 * @brief Consulta o topo sem remover.
 * @param p Pilha consultada.
 * @param topo Recebe uma copia do elemento do topo (obrigatorio).
 * @return true em caso de sucesso; false se vazia, NULL ou topo == NULL.
 * @note Complexidade: O(1).
 */
bool pilha_topo(const Pilha *p, Item *topo);

/** @brief Indica se a pilha esta vazia (NULL conta como vazia). O(1). */
bool pilha_vazia(const Pilha *p);

/** @brief Quantidade de elementos armazenados (0 para NULL). O(1). */
int pilha_tamanho(const Pilha *p);

#endif // PILHA_H
