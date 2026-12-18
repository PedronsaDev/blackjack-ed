/**
 * @file jogo.h
 * @brief Regras do blackjack. Usa Pilha (shoe e descarte) e Lista (maos).
 *
 * Todas as acoes devolvem false quando invalidas para o estado atual, sem
 * alterar o jogo. As maos sao entregues a UI por copia (jogo_obter_mao_*).
 */
#ifndef JOGO_H
#define JOGO_H

#include <stdbool.h>
#include "carta.h"

/** Tipo opaco do jogo. */
typedef struct jogo Jogo;

typedef enum EstadoJogo {
    ESTADO_APOSTA,
    ESTADO_TURNO_JOGADOR,
    ESTADO_TURNO_DEALER,
    ESTADO_FIM_RODADA
} EstadoJogo;

typedef enum ResultadoMao {
    RESULTADO_PENDENTE,
    RESULTADO_BLACKJACK,
    RESULTADO_VITORIA,
    RESULTADO_DERROTA,
    RESULTADO_EMPATE
} ResultadoMao;

/** @brief Cria o jogo com N baralhos embaralhados. NULL se parametros invalidos ou sem memoria. */
Jogo *jogo_criar(int num_baralhos, int saldo_inicial);
void jogo_destruir(Jogo **j);

bool jogo_apostar(Jogo *j, int valor);
bool jogo_hit(Jogo *j);
bool jogo_stand(Jogo *j);
bool jogo_double(Jogo *j);
bool jogo_split(Jogo *j);
bool jogo_nova_rodada(Jogo *j);

EstadoJogo jogo_estado(const Jogo *j);
int jogo_saldo(const Jogo *j);
int jogo_aposta_principal(const Jogo *j);
int jogo_aposta_split(const Jogo *j);
int jogo_vitorias(const Jogo *j);
int jogo_derrotas(const Jogo *j);
int jogo_empates(const Jogo *j);

bool jogo_tem_split(const Jogo *j);
int jogo_mao_ativa(const Jogo *j);

int jogo_pontos_jogador(const Jogo *j);
int jogo_pontos_split(const Jogo *j);
int jogo_pontos_dealer(const Jogo *j);

bool jogo_pode_double(const Jogo *j);
bool jogo_pode_split(const Jogo *j);

ResultadoMao jogo_resultado_principal(const Jogo *j);
ResultadoMao jogo_resultado_split(const Jogo *j);

int jogo_cartas_shoe(const Jogo *j);
int jogo_cartas_descarte(const Jogo *j);

int jogo_obter_mao_jogador(const Jogo *j, Carta *buffer, int max_cartas);
int jogo_obter_mao_split(const Jogo *j, Carta *buffer, int max_cartas);
int jogo_obter_mao_dealer(const Jogo *j, Carta *buffer, int max_cartas);

#endif // JOGO_H
