#include "../include/lista.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct no {
    Item dado;
    struct no *ant;
    struct no *prox;
} No;

struct lista {
    No *sentinela;
    int tamanho;
};

struct iterador_lista {
    Lista *lista;
    No *atual;
};

static bool inserir_entre(Lista *l, No *esq, No *dir, Item elem) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        return false;
    }

    novo->dado = elem;
    novo->ant = esq;
    novo->prox = dir;

    esq->prox = novo;
    dir->ant = novo;

    l->tamanho++;
    return true;
}

static void remover_no(Lista *l, No *alvo, Item *removido) {
    alvo->ant->prox = alvo->prox;
    alvo->prox->ant = alvo->ant;

    if (removido != NULL) {
        *removido = alvo->dado;
    }

    free(alvo);
    l->tamanho--;
}

Lista *lista_criar(void) {
    Lista *l = malloc(sizeof(Lista));
    if (l == NULL) {
        return NULL;
    }

    No *s = malloc(sizeof(No));
    if (s == NULL) {
        free(l);
        return NULL;
    }

    s->prox = s;
    s->ant = s;

    l->sentinela = s;
    l->tamanho = 0;
    return l;
}

void lista_destruir(Lista **l) {
    if (l == NULL || *l == NULL) {
        return;
    }

    while (!lista_vazia(*l)) {
        lista_remover_inicio(*l, NULL);
    }

    free((*l)->sentinela);
    free(*l);
    *l = NULL;
}

bool lista_inserir_inicio(Lista *l, Item elem) {
    if (l == NULL) {
        return false;
    }

    return inserir_entre(l, l->sentinela, l->sentinela->prox, elem);
}

bool lista_inserir_fim(Lista *l, Item elem) {
    if (l == NULL) {
        return false;
    }

    return inserir_entre(l, l->sentinela->ant, l->sentinela, elem);
}

bool lista_remover_inicio(Lista *l, Item *removido) {
    if (lista_vazia(l)) {
        return false;
    }

    remover_no(l, l->sentinela->prox, removido);
    return true;
}

bool lista_remover_fim(Lista *l, Item *removido) {
    if (lista_vazia(l)) {
        return false;
    }

    remover_no(l, l->sentinela->ant, removido);
    return true;
}

bool lista_vazia(const Lista *l) {
    return (l == NULL || l->tamanho == 0);
}

int lista_tamanho(const Lista *l) {
    if (l == NULL) {
        return 0;
    }

    return l->tamanho;
}

IteradorLista *iterador_criar(Lista *l) {
    if (l == NULL) {
        return NULL;
    }

    IteradorLista *it = malloc(sizeof(IteradorLista));
    if (it == NULL) {
        return NULL;
    }

    it->lista = l;
    it->atual = l->sentinela->prox;
    return it;
}

void iterador_destruir(IteradorLista **it) {
    if (it == NULL || *it == NULL) {
        return;
    }

    free(*it);
    *it = NULL;
}

bool iterador_valido(const IteradorLista *it) {
    return (it != NULL && it->lista != NULL && it->atual != it->lista->sentinela);
}

void iterador_avancar(IteradorLista *it) {
    if (!iterador_valido(it)) {
        return;
    }

    it->atual = it->atual->prox;
}

void iterador_voltar(IteradorLista *it) {
    if (!iterador_valido(it)) {
        return;
    }

    it->atual = it->atual->ant;
}

bool iterador_obter(const IteradorLista *it, Item *saida) {
    if (!iterador_valido(it) || saida == NULL) {
        return false;
    }

    *saida = it->atual->dado;
    return true;
}

bool iterador_alterar(IteradorLista *it, Item elem) {
    if (!iterador_valido(it)) {
        return false;
    }

    it->atual->dado = elem;
    return true;
}

bool iterador_remover_atual(IteradorLista *it, Item *removido) {
    if (!iterador_valido(it)) {
        return false;
    }

    No *alvo = it->atual;
    it->atual = alvo->prox;
    remover_no(it->lista, alvo, removido);
    return true;
}
