#include "../include/pilha.h"

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

struct pilha {
    Item *dados;
    int topo;
    int capacidade;
};

Pilha *pilha_criar(int capacidade_inicial) {
    if (capacidade_inicial <= 0) {
        return NULL;
    }

    Pilha *p = malloc(sizeof(Pilha));
    if (p == NULL) {
        return NULL;
    }

    Item *arr = malloc((size_t)capacidade_inicial * sizeof(Item));
    if (arr == NULL) {
        free(p);
        return NULL;
    }

    p->dados = arr;
    p->topo = 0;
    p->capacidade = capacidade_inicial;

    return p;
}

void pilha_destruir(Pilha **p) {
    if (p == NULL || *p == NULL) {
        return;
    }

    free((*p)->dados);
    free(*p);
    *p = NULL;
}

bool pilha_vazia(const Pilha *p) {
    return (p == NULL || p->topo == 0);
}

bool pilha_empilhar(Pilha *p, Item elem) {
    if (p == NULL) {
        return false;
    }

    if (p->topo == p->capacidade) {
        if (p->capacidade > INT_MAX / 2) {
            return false;
        }

        int nova_cap = p->capacidade * 2;
        Item *novo = realloc(p->dados, (size_t)nova_cap * sizeof(Item));
        if (novo == NULL) {
            return false;
        }

        p->dados = novo;
        p->capacidade = nova_cap;
    }

    p->dados[p->topo++] = elem;
    return true;
}

bool pilha_desempilhar(Pilha *p, Item *removido) {
    if (pilha_vazia(p)) {
        return false;
    }

    p->topo--;
    if (removido != NULL) {
        *removido = p->dados[p->topo];
    }

    return true;
}

bool pilha_topo(const Pilha *p, Item *topo) {
    if (pilha_vazia(p) || topo == NULL) {
        return false;
    }

    *topo = p->dados[p->topo - 1];
    return true;
}

int pilha_tamanho(const Pilha *p) {
    if (p == NULL) {
        return 0;
    }

    return p->topo;
}
