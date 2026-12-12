#include "test_suites.h"
#include "pilha.h"

#include <stddef.h>

START_TEST(test_pilha_criar_capacidade_invalida) {
    ck_assert_ptr_null(pilha_criar(0));
    ck_assert_ptr_null(pilha_criar(-1));
    ck_assert_ptr_null(pilha_criar(-100));
}
END_TEST

START_TEST(test_pilha_operacoes_vazia_e_nula) {
    Item out;

    ck_assert(pilha_vazia(NULL));
    ck_assert_int_eq(pilha_tamanho(NULL), 0);
    ck_assert(!pilha_empilhar(NULL, carta_criar(COPAS, AS, true)));
    ck_assert(!pilha_desempilhar(NULL, &out));
    ck_assert(!pilha_topo(NULL, &out));
    pilha_destruir(NULL);

    Pilha *p = pilha_criar(4);
    ck_assert_ptr_nonnull(p);
    ck_assert(pilha_vazia(p));
    ck_assert_int_eq(pilha_tamanho(p), 0);
    ck_assert(!pilha_desempilhar(p, &out));
    ck_assert(!pilha_topo(p, &out));
    ck_assert(!pilha_topo(p, NULL));

    pilha_destruir(&p);
    ck_assert_ptr_null(p);
    /* Destruicao dupla segura */
    pilha_destruir(&p);
}
END_TEST

START_TEST(test_pilha_lifo_e_topo) {
    Pilha *p = pilha_criar(4);
    ck_assert_ptr_nonnull(p);

    Carta c1 = carta_criar(COPAS, AS, true);
    Carta c2 = carta_criar(OUROS, DEZ, false);
    Carta c3 = carta_criar(PAUS, REI, true);

    ck_assert(pilha_empilhar(p, c1));
    ck_assert(pilha_empilhar(p, c2));
    ck_assert(pilha_empilhar(p, c3));
    ck_assert(!pilha_vazia(p));
    ck_assert_int_eq(pilha_tamanho(p), 3);

    Item topo;
    ck_assert(pilha_topo(p, &topo));
    ck_assert_int_eq(topo.naipe, PAUS);
    ck_assert_int_eq(topo.valor, REI);
    ck_assert_int_eq(pilha_tamanho(p), 3);
    ck_assert(!pilha_topo(p, NULL));

    Item removido;
    ck_assert(pilha_desempilhar(p, &removido));
    ck_assert_int_eq(removido.valor, REI);
    ck_assert_int_eq(pilha_tamanho(p), 2);

    /* Descarte com removido == NULL */
    ck_assert(pilha_desempilhar(p, NULL));
    ck_assert_int_eq(pilha_tamanho(p), 1);

    ck_assert(pilha_desempilhar(p, &removido));
    ck_assert_int_eq(removido.naipe, COPAS);
    ck_assert_int_eq(removido.valor, AS);
    ck_assert(pilha_vazia(p));

    pilha_destruir(&p);
    ck_assert_ptr_null(p);
}
END_TEST

START_TEST(test_pilha_redimensionamento_dinamico) {
    /* Capacidade inicial minima para forcar multiplas expansoes (2 -> 4 -> ... -> 128) */
    Pilha *p = pilha_criar(2);
    ck_assert_ptr_nonnull(p);

    const int total = 104; /* Equivalente a 2 baralhos completos */
    for (int i = 0; i < total; i++) {
        Naipe n = (Naipe)(i % 4);
        ValorCarta v = (ValorCarta)((i % 13) + 1);
        ck_assert(pilha_empilhar(p, carta_criar(n, v, true)));
        ck_assert_int_eq(pilha_tamanho(p), i + 1);
    }

    for (int i = total - 1; i >= 0; i--) {
        Item c;
        ck_assert(pilha_desempilhar(p, &c));
        ck_assert_int_eq(c.naipe, (Naipe)(i % 4));
        ck_assert_int_eq(c.valor, (ValorCarta)((i % 13) + 1));
    }

    ck_assert(pilha_vazia(p));
    pilha_destruir(&p);
    ck_assert_ptr_null(p);
}
END_TEST

Suite *pilha_suite(void) {
    Suite *s = suite_create("Pilha");
    TCase *tc = tcase_create("Core");

    tcase_add_test(tc, test_pilha_criar_capacidade_invalida);
    tcase_add_test(tc, test_pilha_operacoes_vazia_e_nula);
    tcase_add_test(tc, test_pilha_lifo_e_topo);
    tcase_add_test(tc, test_pilha_redimensionamento_dinamico);

    suite_add_tcase(s, tc);
    return s;
}
