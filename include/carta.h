/**
 * @file carta.h
 * @brief Tipo Carta e o alias Item usado como elemento das estruturas de dados.
 */
#ifndef CARTA_H
#define CARTA_H

#include <stdbool.h>

typedef enum Naipe {
    COPAS,
    OUROS,
    ESPADAS,
    PAUS
} Naipe;

typedef enum ValorCarta {
    AS = 1,
    DOIS = 2,
    TRES = 3,
    QUATRO = 4,
    CINCO = 5,
    SEIS = 6,
    SETE = 7,
    OITO = 8,
    NOVE = 9,
    DEZ = 10,
    VALETE = 11,
    DAMA = 12,
    REI = 13
} ValorCarta;

typedef struct Carta {
    Naipe naipe;
    ValorCarta valor;
    bool virada;
} Carta;

/** Tipo armazenado pela Pilha e pela Lista. Trocar este alias troca o elemento das duas TADs. */
typedef Carta Item;

/** @brief Monta uma carta com naipe, valor e estado (virada = visivel). */
Carta carta_criar(Naipe naipe, ValorCarta valor, bool virada);

/** @brief Pontos no blackjack: As = 11, figuras = 10, demais = valor face. */
int carta_valor_blackjack(ValorCarta valor);

/** @brief Inverte a visibilidade da carta. Ignora NULL. */
void carta_virar(Carta *carta);

#endif // CARTA_H
