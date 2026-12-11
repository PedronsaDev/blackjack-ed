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

typedef Carta Item;

Carta carta_criar(Naipe naipe, ValorCarta valor, bool virada);

int carta_valor_blackjack(ValorCarta valor);

void carta_virar(Carta *carta);

#endif // CARTA_H
