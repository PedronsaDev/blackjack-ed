#include "test_suites.h"
#include "carta.h"

#include <stddef.h>

START_TEST(test_carta_criar_campos) {
    Carta c = carta_criar(ESPADAS, AS, true);

    ck_assert_int_eq(c.naipe, ESPADAS);
    ck_assert_int_eq(c.valor, AS);
    ck_assert(c.virada);

    Carta oculta = carta_criar(COPAS, REI, false);
    ck_assert_int_eq(oculta.naipe, COPAS);
    ck_assert_int_eq(oculta.valor, REI);
    ck_assert(!oculta.virada);
}
END_TEST

START_TEST(test_carta_valor_blackjack_todos) {
    ck_assert_int_eq(carta_valor_blackjack(AS), 11);
    ck_assert_int_eq(carta_valor_blackjack(DOIS), 2);
    ck_assert_int_eq(carta_valor_blackjack(CINCO), 5);
    ck_assert_int_eq(carta_valor_blackjack(DEZ), 10);
    ck_assert_int_eq(carta_valor_blackjack(VALETE), 10);
    ck_assert_int_eq(carta_valor_blackjack(DAMA), 10);
    ck_assert_int_eq(carta_valor_blackjack(REI), 10);
    ck_assert_int_eq(carta_valor_blackjack((ValorCarta)0), 0);
    ck_assert_int_eq(carta_valor_blackjack((ValorCarta)99), 0);
}
END_TEST

START_TEST(test_carta_virar_e_nulo) {
    Carta c = carta_criar(OUROS, SETE, false);

    carta_virar(&c);
    ck_assert(c.virada);

    carta_virar(&c);
    ck_assert(!c.virada);

    /* Nao deve causar erro com ponteiro nulo */
    carta_virar(NULL);
}
END_TEST

Suite *carta_suite(void) {
    Suite *s = suite_create("Carta");
    TCase *tc = tcase_create("Core");

    tcase_add_test(tc, test_carta_criar_campos);
    tcase_add_test(tc, test_carta_valor_blackjack_todos);
    tcase_add_test(tc, test_carta_virar_e_nulo);

    suite_add_tcase(s, tc);
    return s;
}
