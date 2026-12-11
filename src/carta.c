#include "carta.h"
#include <stddef.h>

Carta carta_criar(Naipe naipe, ValorCarta valor, bool virada) {
    Carta c;
    c.naipe = naipe;
    c.valor = valor;
    c.virada = virada;
    return c;
}

int carta_valor_blackjack(ValorCarta valor) {
    if (valor == AS) {
        return 11;
    }

    if (valor == VALETE || valor == DAMA || valor == REI) {
        return 10;
    }

    if (valor >= DOIS && valor <= DEZ) {
        return (int)valor;
    }

    return 0;
}

void carta_virar(Carta *carta) {
    if (carta == NULL) {
        return;
    }

    carta->virada = !carta->virada;
}
