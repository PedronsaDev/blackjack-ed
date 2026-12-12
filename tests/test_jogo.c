#include "test_suites.h"
#include "jogo.h"

#include <stddef.h>
#include <stdlib.h>

START_TEST(test_jogo_criar_e_destruir) {
    ck_assert_ptr_null(jogo_criar(0, 1000));
    ck_assert_ptr_null(jogo_criar(-2, 1000));
    ck_assert_ptr_null(jogo_criar(1, -10));

    Jogo *j = jogo_criar(2, 500);
    ck_assert_ptr_nonnull(j);
    ck_assert_int_eq(jogo_estado(j), ESTADO_APOSTA);
    ck_assert_int_eq(jogo_saldo(j), 500);
    ck_assert_int_eq(jogo_cartas_shoe(j), 104);
    ck_assert_int_eq(jogo_cartas_descarte(j), 0);
    ck_assert_int_eq(jogo_vitorias(j), 0);
    ck_assert_int_eq(jogo_derrotas(j), 0);
    ck_assert_int_eq(jogo_empates(j), 0);

    jogo_destruir(&j);
    ck_assert_ptr_null(j);
    jogo_destruir(&j);
    jogo_destruir(NULL);
}
END_TEST

START_TEST(test_jogo_aposta_invalida_e_acoes_bloqueadas) {
    Jogo *j = jogo_criar(1, 100);
    ck_assert_ptr_nonnull(j);

    ck_assert(!jogo_apostar(j, 0));
    ck_assert(!jogo_apostar(j, -50));
    ck_assert(!jogo_apostar(j, 150));
    ck_assert(!jogo_hit(j));
    ck_assert(!jogo_stand(j));
    ck_assert(!jogo_double(j));
    ck_assert(!jogo_split(j));
    ck_assert(!jogo_nova_rodada(j));

    jogo_destruir(&j);
}
END_TEST

START_TEST(test_jogo_ciclo_rodadas_e_reciclagem) {
    srand(42);
    Jogo *j = jogo_criar(1, 10000);
    ck_assert_ptr_nonnull(j);

    /* Joga 20 rodadas para exercitar stand, double, split (quando ocorrer) e reciclagem do shoe */
    for (int r = 0; r < 20; r++) {
        ck_assert_int_eq(jogo_estado(j), ESTADO_APOSTA);
        ck_assert(jogo_apostar(j, 100));

        Carta mao_j[16];
        Carta mao_d[16];
        int nj = jogo_obter_mao_jogador(j, mao_j, 16);
        int nd = jogo_obter_mao_dealer(j, mao_d, 16);
        ck_assert_int_eq(nj, 2);
        ck_assert_int_eq(nd, 2);

        if (jogo_estado(j) == ESTADO_TURNO_JOGADOR) {
            /* Segunda carta do dealer deve estar oculta durante o turno do jogador */
            ck_assert(mao_d[0].virada);
            ck_assert(!mao_d[1].virada);

            if (jogo_pode_split(j)) {
                ck_assert(jogo_split(j));
                ck_assert(jogo_tem_split(j));
            }

            while (jogo_estado(j) == ESTADO_TURNO_JOGADOR) {
                if (jogo_pode_double(j) && (r % 3 == 0)) {
                    ck_assert(jogo_double(j));
                } else {
                    ck_assert(jogo_stand(j));
                }
            }
        }

        ck_assert_int_eq(jogo_estado(j), ESTADO_FIM_RODADA);

        /* Conservacao total de cartas: shoe + descarte + maos == 52 */
        int n_split = jogo_obter_mao_split(j, mao_j, 16);
        nj = jogo_obter_mao_jogador(j, mao_j, 16);
        nd = jogo_obter_mao_dealer(j, mao_d, 16);
        ck_assert_int_eq(jogo_cartas_shoe(j) + jogo_cartas_descarte(j) + nj + n_split + nd, 52);

        /* Todas as cartas do dealer devem estar reveladas no fim da rodada */
        for (int i = 0; i < nd; i++) {
            ck_assert(mao_d[i].virada);
        }

        ck_assert(jogo_nova_rodada(j));
        ck_assert_int_eq(jogo_cartas_shoe(j) + jogo_cartas_descarte(j), 52);
    }

    ck_assert_int_ge(jogo_vitorias(j) + jogo_derrotas(j) + jogo_empates(j), 20);
    jogo_destruir(&j);
}
END_TEST

Suite *jogo_suite(void) {
    Suite *s = suite_create("Jogo");
    TCase *tc = tcase_create("Core");

    tcase_add_test(tc, test_jogo_criar_e_destruir);
    tcase_add_test(tc, test_jogo_aposta_invalida_e_acoes_bloqueadas);
    tcase_add_test(tc, test_jogo_ciclo_rodadas_e_reciclagem);

    suite_add_tcase(s, tc);
    return s;
}
