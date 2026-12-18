/**
 * @file lista.h
 * @brief TAD Lista duplamente encadeada, circular, com no sentinela.
 *
 * O no sentinela fica entre o ultimo e o primeiro elemento: sentinela->prox e
 * o inicio e sentinela->ant e o fim. Com isso nenhuma operacao precisa tratar
 * lista vazia ou extremidades como caso especial. Insercoes e remocoes nas
 * extremidades sao diretas; a remocao em posicao intermediaria e feita
 * exclusivamente por meio do iterador.
 */
#ifndef LISTA_H
#define LISTA_H

#include <stdbool.h>
#include "carta.h"

/** Tipo opaco da lista. */
typedef struct lista Lista;

/** Tipo opaco do iterador. Aponta para um elemento ou para o fim (sentinela). */
typedef struct iterador_lista IteradorLista;

/**
 * @brief Cria uma lista vazia (aloca a lista e o sentinela).
 * @return Nova lista, ou NULL se faltar memoria.
 * @note Complexidade: O(1).
 */
Lista *lista_criar(void);

/**
 * @brief Remove todos os elementos, libera a lista e zera o ponteiro do chamador.
 * @param l Endereco do ponteiro da lista. NULL ou *l == NULL e ignorado.
 * @note Complexidade: O(n).
 */
void lista_destruir(Lista **l);

/** @brief Insere no inicio. false se l for NULL ou faltar memoria. O(1). */
bool lista_inserir_inicio(Lista *l, Item elem);

/** @brief Insere no fim. false se l for NULL ou faltar memoria. O(1). */
bool lista_inserir_fim(Lista *l, Item elem);

/**
 * @brief Remove o primeiro elemento.
 * @param l Lista alvo.
 * @param removido Recebe o elemento removido; pode ser NULL.
 * @return false se a lista for NULL ou estiver vazia. O(1).
 */
bool lista_remover_inicio(Lista *l, Item *removido);

/**
 * @brief Remove o ultimo elemento.
 * @param l Lista alvo.
 * @param removido Recebe o elemento removido; pode ser NULL.
 * @return false se a lista for NULL ou estiver vazia. O(1).
 */
bool lista_remover_fim(Lista *l, Item *removido);

/** @brief Indica se a lista esta vazia (NULL conta como vazia). O(1). */
bool lista_vazia(const Lista *l);

/** @brief Quantidade de elementos (0 para NULL). O(1), pois o tamanho e mantido. */
int lista_tamanho(const Lista *l);

/**
 * @brief Cria um iterador posicionado no primeiro elemento.
 * @return Novo iterador, ou NULL se l for NULL ou faltar memoria.
 * @warning Inserir ou remover pela lista enquanto o iterador existe pode
 *          invalidar a posicao dele. Remova apenas via iterador_remover_atual.
 */
IteradorLista *iterador_criar(Lista *l);

/** @brief Libera o iterador e zera o ponteiro do chamador. A lista nao e afetada. */
void iterador_destruir(IteradorLista **it);

/** @brief true enquanto o iterador aponta para um elemento (nao para o sentinela). */
bool iterador_valido(const IteradorLista *it);

/** @brief Move para o proximo elemento. Sem efeito se o iterador for invalido. O(1). */
void iterador_avancar(IteradorLista *it);

/** @brief Move para o elemento anterior. Sem efeito se o iterador for invalido. O(1). */
void iterador_voltar(IteradorLista *it);

/** @brief Copia o elemento atual para saida. false se invalido ou saida == NULL. O(1). */
bool iterador_obter(const IteradorLista *it, Item *saida);

/** @brief Substitui o elemento atual. false se o iterador for invalido. O(1). */
bool iterador_alterar(IteradorLista *it, Item elem);

/**
 * @brief Remove o elemento atual e avanca o iterador para o proximo.
 * @param it Iterador posicionado no elemento a remover.
 * @param removido Recebe o elemento removido; pode ser NULL.
 * @return false se o iterador for invalido. O(1).
 */
bool iterador_remover_atual(IteradorLista *it, Item *removido);

#endif // LISTA_H
