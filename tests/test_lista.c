#include "test_suites.h"
#include "lista.h"

#include <stddef.h>

START_TEST(test_lista_vazia_e_nula) {
    Item out;

    ck_assert(lista_vazia(NULL));
    ck_assert_int_eq(lista_tamanho(NULL), 0);
    ck_assert(!lista_inserir_inicio(NULL, carta_criar(COPAS, AS, true)));
    ck_assert(!lista_inserir_fim(NULL, carta_criar(COPAS, AS, true)));
    ck_assert(!lista_remover_inicio(NULL, &out));
    ck_assert(!lista_remover_fim(NULL, &out));
    ck_assert_ptr_null(iterador_criar(NULL));
    lista_destruir(NULL);
    iterador_destruir(NULL);

    Lista *l = lista_criar();
    ck_assert_ptr_nonnull(l);
    ck_assert(lista_vazia(l));
    ck_assert_int_eq(lista_tamanho(l), 0);
    ck_assert(!lista_remover_inicio(l, &out));
    ck_assert(!lista_remover_fim(l, &out));

    lista_destruir(&l);
    ck_assert_ptr_null(l);
    /* Destruicao dupla segura */
    lista_destruir(&l);
}
END_TEST

START_TEST(test_lista_inserir_e_remover_extremidades) {
    Lista *l = lista_criar();
    ck_assert_ptr_nonnull(l);

    /* Ordem esperada apos insercoes: [DOIS, CINCO, DEZ, REI] */
    ck_assert(lista_inserir_inicio(l, carta_criar(COPAS, CINCO, true)));
    ck_assert(lista_inserir_fim(l, carta_criar(OUROS, DEZ, true)));
    ck_assert(lista_inserir_inicio(l, carta_criar(ESPADAS, DOIS, true)));
    ck_assert(lista_inserir_fim(l, carta_criar(PAUS, REI, true)));

    ck_assert(!lista_vazia(l));
    ck_assert_int_eq(lista_tamanho(l), 4);

    Item out;
    ck_assert(lista_remover_inicio(l, &out));
    ck_assert_int_eq(out.valor, DOIS);

    ck_assert(lista_remover_fim(l, &out));
    ck_assert_int_eq(out.valor, REI);

    /* Remocao com removido == NULL */
    ck_assert(lista_remover_inicio(l, NULL));
    ck_assert_int_eq(lista_tamanho(l), 1);

    ck_assert(lista_remover_fim(l, &out));
    ck_assert_int_eq(out.valor, DEZ);
    ck_assert(lista_vazia(l));
    ck_assert_int_eq(lista_tamanho(l), 0);

    /* Garantir que a sentinela permanece integra apos esvaziar */
    ck_assert(!lista_remover_inicio(l, &out));
    ck_assert(lista_inserir_fim(l, carta_criar(COPAS, AS, true)));
    ck_assert_int_eq(lista_tamanho(l), 1);

    /* Destruir lista nao-vazia sem vazamentos */
    lista_destruir(&l);
    ck_assert_ptr_null(l);
}
END_TEST

START_TEST(test_iterador_lista_vazia_e_borda_sentinela) {
    Lista *l = lista_criar();
    ck_assert_ptr_nonnull(l);

    IteradorLista *it = iterador_criar(l);
    ck_assert_ptr_nonnull(it);
    ck_assert(!iterador_valido(it));

    Item out;
    ck_assert(!iterador_obter(it, &out));
    ck_assert(!iterador_alterar(it, carta_criar(COPAS, AS, true)));
    ck_assert(!iterador_remover_atual(it, &out));

    /* Avancar/voltar na sentinela nao deve corromper ou validar */
    iterador_avancar(it);
    ck_assert(!iterador_valido(it));
    iterador_voltar(it);
    ck_assert(!iterador_valido(it));

    iterador_destruir(&it);
    ck_assert_ptr_null(it);
    iterador_destruir(&it);

    lista_destruir(&l);
}
END_TEST

START_TEST(test_iterador_navegacao_bidirecional_e_alterar) {
    Lista *l = lista_criar();
    ck_assert_ptr_nonnull(l);

    ck_assert(lista_inserir_fim(l, carta_criar(COPAS, AS, true)));
    ck_assert(lista_inserir_fim(l, carta_criar(OUROS, OITO, false)));
    ck_assert(lista_inserir_fim(l, carta_criar(ESPADAS, DAMA, true)));

    IteradorLista *it = iterador_criar(l);
    ck_assert_ptr_nonnull(it);

    /* Percorre ate o ultimo elemento e vira a segunda carta */
    ValorCarta esperados[3] = { AS, OITO, DAMA };
    int idx = 0;
    while (iterador_valido(it)) {
        Item atual;
        ck_assert(iterador_obter(it, &atual));
        ck_assert_int_eq(atual.valor, esperados[idx]);

        if (idx == 1) {
            carta_virar(&atual);
            ck_assert(iterador_alterar(it, atual));
        }

        idx++;
        iterador_avancar(it);
    }
    ck_assert_int_eq(idx, 3);
    /* Apos atingir a sentinela, permanece invalido */
    ck_assert(!iterador_valido(it));
    ck_assert(!iterador_obter(it, NULL));

    iterador_destruir(&it);

    /* Verifica alteracao in-place e navegacao reversa com iterador_voltar */
    it = iterador_criar(l);
    iterador_avancar(it); /* Aponta para o segundo elemento (OITO) */
    Item segunda;
    ck_assert(iterador_obter(it, &segunda));
    ck_assert_int_eq(segunda.valor, OITO);
    ck_assert(segunda.virada);

    iterador_voltar(it); /* Volta para o primeiro elemento (AS) */
    Item primeira;
    ck_assert(iterador_obter(it, &primeira));
    ck_assert_int_eq(primeira.valor, AS);

    iterador_voltar(it); /* Atinge a sentinela */
    ck_assert(!iterador_valido(it));

    iterador_destruir(&it);
    lista_destruir(&l);
}
END_TEST

START_TEST(test_iterador_remover_atual_split_e_esvaziar) {
    Lista *l = lista_criar();
    ck_assert_ptr_nonnull(l);

    /* Simula mao com 3 cartas e extracao intermediaria (como Split) */
    ck_assert(lista_inserir_fim(l, carta_criar(COPAS, OITO, true)));
    ck_assert(lista_inserir_fim(l, carta_criar(ESPADAS, OITO, true)));
    ck_assert(lista_inserir_fim(l, carta_criar(PAUS, TRES, true)));

    IteradorLista *it = iterador_criar(l);
    iterador_avancar(it); /* Segundo no: ESPADAS OITO */

    Item extraida;
    ck_assert(iterador_remover_atual(it, &extraida));
    ck_assert_int_eq(extraida.naipe, ESPADAS);
    ck_assert_int_eq(extraida.valor, OITO);
    ck_assert_int_eq(lista_tamanho(l), 2);

    /* Cursor deve ter avancado com seguranca para o terceiro no (PAUS TRES) */
    ck_assert(iterador_valido(it));
    Item atual;
    ck_assert(iterador_obter(it, &atual));
    ck_assert_int_eq(atual.naipe, PAUS);
    ck_assert_int_eq(atual.valor, TRES);

    /* Remover ultimo no deve deixar o cursor na sentinela (invalido) */
    ck_assert(iterador_remover_atual(it, &extraida));
    ck_assert_int_eq(extraida.valor, TRES);
    ck_assert(!iterador_valido(it));
    ck_assert_int_eq(lista_tamanho(l), 1);

    iterador_destruir(&it);

    /* Remover o elemento restante via novo iterador */
    it = iterador_criar(l);
    ck_assert(iterador_remover_atual(it, &extraida));
    ck_assert_int_eq(extraida.naipe, COPAS);
    ck_assert_int_eq(extraida.valor, OITO);
    ck_assert(!iterador_valido(it));
    ck_assert(lista_vazia(l));

    iterador_destruir(&it);
    lista_destruir(&l);
}
END_TEST

Suite *lista_suite(void) {
    Suite *s = suite_create("Lista");
    TCase *tc = tcase_create("Core");

    tcase_add_test(tc, test_lista_vazia_e_nula);
    tcase_add_test(tc, test_lista_inserir_e_remover_extremidades);
    tcase_add_test(tc, test_iterador_lista_vazia_e_borda_sentinela);
    tcase_add_test(tc, test_iterador_navegacao_bidirecional_e_alterar);
    tcase_add_test(tc, test_iterador_remover_atual_split_e_esvaziar);

    suite_add_tcase(s, tc);
    return s;
}
