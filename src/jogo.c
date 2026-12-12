#include "jogo.h"
#include "lista.h"
#include "pilha.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

#define CARTAS_POR_BARALHO 52

struct jogo {
    Pilha *shoe;
    Pilha *descarte;

    Lista *mao_jogador;
    Lista *mao_split;
    Lista *mao_dealer;

    int num_baralhos;
    int saldo;
    int aposta_principal;
    int aposta_split;

    int vitorias;
    int derrotas;
    int empates;

    bool tem_split;
    int mao_ativa; /* 0 = principal, 1 = split */

    EstadoJogo estado;
    ResultadoMao resultado_principal;
    ResultadoMao resultado_split;
};

static bool popular_shoe(Pilha *shoe, int num_baralhos) {
    for (int b = 0; b < num_baralhos; b++) {
        for (int n = COPAS; n <= PAUS; n++) {
            for (int v = AS; v <= REI; v++) {
                Carta c = carta_criar((Naipe)n, (ValorCarta)v, true);
                if (!pilha_empilhar(shoe, c)) {
                    return false;
                }
            }
        }
    }
    return true;
}

// Usa Fisher-Yates para embaralhar
static bool embaralhar_pilha(Pilha *p) {
    int n = pilha_tamanho(p);
    if (n <= 1) {
        return true;
    }

    Carta *temp = malloc((size_t)n * sizeof(Carta));
    if (temp == NULL) {
        return false;
    }

    for (int i = 0; i < n; i++) {
        if (!pilha_desempilhar(p, &temp[i])) {
            free(temp);
            return false;
        }
    }

    /* Algoritmo de Fisher-Yates */
    for (int i = n - 1; i > 0; i--) {
        int k = rand() % (i + 1);
        Carta aux = temp[i];
        temp[i] = temp[k];
        temp[k] = aux;
    }

    bool ok = true;
    for (int i = 0; i < n; i++) {
        if (!pilha_empilhar(p, temp[i])) {
            ok = false;
            break;
        }
    }

    free(temp);
    return ok;
}

static bool reciclar_shoe(Jogo *j) {
    Carta c;
    while (pilha_desempilhar(j->descarte, &c)) {
        c.virada = true;
        if (!pilha_empilhar(j->shoe, c)) {
            return false;
        }
    }

    return embaralhar_pilha(j->shoe);
}

static bool sacar_carta(Jogo *j, Carta *saida, bool virada) {
    if (pilha_vazia(j->shoe)) {
        if (!reciclar_shoe(j) || pilha_vazia(j->shoe)) {
            return false;
        }
    }

    if (!pilha_desempilhar(j->shoe, saida)) {
        return false;
    }

    saida->virada = virada;
    return true;
}

static bool comprar_para_mao(Jogo *j, Lista *mao, bool virada) {
    Carta c;
    if (!sacar_carta(j, &c, virada)) {
        return false;
    }

    return lista_inserir_fim(mao, c);
}

static int calcular_pontos(Lista *mao, bool apenas_visiveis) {
    if (lista_vazia(mao)) {
        return 0;
    }

    IteradorLista *it = iterador_criar(mao);
    if (it == NULL) {
        return 0;
    }

    int pontos = 0;
    int ases = 0;

    while (iterador_valido(it)) {
        Carta c;
        if (iterador_obter(it, &c)) {
            if (!apenas_visiveis || c.virada) {
                pontos += carta_valor_blackjack(c.valor);
                if (c.valor == AS) {
                    ases++;
                }
            }
        }
        iterador_avancar(it);
    }

    iterador_destruir(&it);

    while (pontos > 21 && ases > 0) {
        pontos -= 10;
        ases--;
    }

    return pontos;
}

static int copiar_mao(Lista *mao, Carta *buffer, int max_cartas) {
    if (mao == NULL || buffer == NULL || max_cartas <= 0) {
        return 0;
    }

    IteradorLista *it = iterador_criar(mao);
    if (it == NULL) {
        return 0;
    }

    int count = 0;
    while (iterador_valido(it) && count < max_cartas) {
        if (iterador_obter(it, &buffer[count])) {
            count++;
        }
        iterador_avancar(it);
    }

    iterador_destruir(&it);
    return count;
}

static void revelar_mao_dealer(Jogo *j) {
    IteradorLista *it = iterador_criar(j->mao_dealer);
    if (it == NULL) {
        return;
    }

    while (iterador_valido(it)) {
        Carta c;
        if (iterador_obter(it, &c) && !c.virada) {
            carta_virar(&c);
            iterador_alterar(it, c);
        }
        iterador_avancar(it);
    }

    iterador_destruir(&it);
}

static void descartar_mao(Lista *mao, Pilha *descarte) {
    Carta c;
    while (lista_remover_inicio(mao, &c)) {
        c.virada = true;
        pilha_empilhar(descarte, c);
    }
}

static Lista *obter_mao_ativa(Jogo *j) {
    return (j->mao_ativa == 0) ? j->mao_jogador : j->mao_split;
}

static void resolver_mao(Jogo *j, Lista *mao, int aposta, int pts_dealer, ResultadoMao *res) {
    int pts = calcular_pontos(mao, false);

    if (pts > 21) {
        *res = RESULTADO_DERROTA;
        j->derrotas++;
    } else if (pts_dealer > 21 || pts > pts_dealer) {
        *res = RESULTADO_VITORIA;
        j->saldo += aposta * 2;
        j->vitorias++;
    } else if (pts == pts_dealer) {
        *res = RESULTADO_EMPATE;
        j->saldo += aposta;
        j->empates++;
    } else {
        *res = RESULTADO_DERROTA;
        j->derrotas++;
    }
}

static void executar_turno_dealer(Jogo *j) {
    j->estado = ESTADO_TURNO_DEALER;
    revelar_mao_dealer(j);

    bool jogador_vivo = (calcular_pontos(j->mao_jogador, false) <= 21);
    if (j->tem_split && calcular_pontos(j->mao_split, false) <= 21) {
        jogador_vivo = true;
    }

    if (jogador_vivo) {
        while (calcular_pontos(j->mao_dealer, false) < 17) {
            if (!comprar_para_mao(j, j->mao_dealer, true)) {
                break;
            }
        }
    }

    int pts_dealer = calcular_pontos(j->mao_dealer, false);
    resolver_mao(j, j->mao_jogador, j->aposta_principal, pts_dealer, &j->resultado_principal);

    if (j->tem_split) {
        resolver_mao(j, j->mao_split, j->aposta_split, pts_dealer, &j->resultado_split);
    }

    j->estado = ESTADO_FIM_RODADA;
}

static void avancar_turno(Jogo *j) {
    if (j->tem_split && j->mao_ativa == 0) {
        j->mao_ativa = 1;
        if (calcular_pontos(j->mao_split, false) >= 21) {
            executar_turno_dealer(j);
        }
        return;
    }

    executar_turno_dealer(j);
}

Jogo *jogo_criar(int num_baralhos, int saldo_inicial) {
    if (num_baralhos <= 0 || saldo_inicial < 0) {
        return NULL;
    }

    Jogo *j = calloc(1, sizeof(Jogo));
    if (j == NULL) {
        return NULL;
    }

    int capacidade = num_baralhos * CARTAS_POR_BARALHO;

    j->shoe = pilha_criar(capacidade);
    j->descarte = pilha_criar(capacidade);
    j->mao_jogador = lista_criar();
    j->mao_split = lista_criar();
    j->mao_dealer = lista_criar();

    if (j->shoe == NULL || j->descarte == NULL ||
        j->mao_jogador == NULL || j->mao_split == NULL || j->mao_dealer == NULL) {
        jogo_destruir(&j);
        return NULL;
    }

    j->num_baralhos = num_baralhos;
    j->saldo = saldo_inicial;
    j->estado = ESTADO_APOSTA;
    j->resultado_principal = RESULTADO_PENDENTE;
    j->resultado_split = RESULTADO_PENDENTE;

    if (!popular_shoe(j->shoe, num_baralhos) || !embaralhar_pilha(j->shoe)) {
        jogo_destruir(&j);
        return NULL;
    }

    return j;
}

void jogo_destruir(Jogo **j) {
    if (j == NULL || *j == NULL) {
        return;
    }

    pilha_destruir(&(*j)->shoe);
    pilha_destruir(&(*j)->descarte);
    lista_destruir(&(*j)->mao_jogador);
    lista_destruir(&(*j)->mao_split);
    lista_destruir(&(*j)->mao_dealer);

    free(*j);
    *j = NULL;
}

bool jogo_apostar(Jogo *j, int valor) {
    if (j == NULL || j->estado != ESTADO_APOSTA || valor <= 0 || valor > j->saldo) {
        return false;
    }

    j->saldo -= valor;
    j->aposta_principal = valor;
    j->aposta_split = 0;
    j->tem_split = false;
    j->mao_ativa = 0;
    j->resultado_principal = RESULTADO_PENDENTE;
    j->resultado_split = RESULTADO_PENDENTE;

    if (!comprar_para_mao(j, j->mao_jogador, true) ||
        !comprar_para_mao(j, j->mao_dealer, true) ||
        !comprar_para_mao(j, j->mao_jogador, true) ||
        !comprar_para_mao(j, j->mao_dealer, false)) {
        return false;
    }

    int pts_jogador = calcular_pontos(j->mao_jogador, false);
    int pts_dealer = calcular_pontos(j->mao_dealer, false);

    if (pts_jogador == 21 || pts_dealer == 21) {
        revelar_mao_dealer(j);
        if (pts_jogador == 21 && pts_dealer == 21) {
            j->resultado_principal = RESULTADO_EMPATE;
            j->saldo += j->aposta_principal;
            j->empates++;
        } else if (pts_jogador == 21) {
            j->resultado_principal = RESULTADO_BLACKJACK;
            j->saldo += j->aposta_principal + (j->aposta_principal * 3) / 2;
            j->vitorias++;
        } else {
            j->resultado_principal = RESULTADO_DERROTA;
            j->derrotas++;
        }
        j->estado = ESTADO_FIM_RODADA;
        return true;
    }

    j->estado = ESTADO_TURNO_JOGADOR;
    return true;
}

bool jogo_hit(Jogo *j) {
    if (j == NULL || j->estado != ESTADO_TURNO_JOGADOR) {
        return false;
    }

    Lista *mao = obter_mao_ativa(j);
    if (!comprar_para_mao(j, mao, true)) {
        return false;
    }

    if (calcular_pontos(mao, false) >= 21) {
        avancar_turno(j);
    }

    return true;
}

bool jogo_stand(Jogo *j) {
    if (j == NULL || j->estado != ESTADO_TURNO_JOGADOR) {
        return false;
    }

    avancar_turno(j);
    return true;
}

bool jogo_double(Jogo *j) {
    if (!jogo_pode_double(j)) {
        return false;
    }

    int *aposta = (j->mao_ativa == 0) ? &j->aposta_principal : &j->aposta_split;
    j->saldo -= *aposta;
    *aposta *= 2;

    Lista *mao = obter_mao_ativa(j);
    if (!comprar_para_mao(j, mao, true)) {
        return false;
    }

    avancar_turno(j);
    return true;
}

bool jogo_split(Jogo *j) {
    if (!jogo_pode_split(j)) {
        return false;
    }

    IteradorLista *it = iterador_criar(j->mao_jogador);
    if (it == NULL) {
        return false;
    }

    iterador_avancar(it); /* Posiciona na segunda carta */
    Carta segunda;
    bool removida = iterador_remover_atual(it, &segunda);
    iterador_destruir(&it);

    if (!removida || !lista_inserir_fim(j->mao_split, segunda)) {
        return false;
    }

    j->saldo -= j->aposta_principal;
    j->aposta_split = j->aposta_principal;
    j->tem_split = true;

    if (!comprar_para_mao(j, j->mao_jogador, true) ||
        !comprar_para_mao(j, j->mao_split, true)) {
        return false;
    }

    if (calcular_pontos(j->mao_jogador, false) >= 21) {
        avancar_turno(j);
    }

    return true;
}

bool jogo_nova_rodada(Jogo *j) {
    if (j == NULL || j->estado != ESTADO_FIM_RODADA) {
        return false;
    }

    descartar_mao(j->mao_jogador, j->descarte);
    descartar_mao(j->mao_split, j->descarte);
    descartar_mao(j->mao_dealer, j->descarte);

    j->aposta_principal = 0;
    j->aposta_split = 0;
    j->tem_split = false;
    j->mao_ativa = 0;
    j->resultado_principal = RESULTADO_PENDENTE;
    j->resultado_split = RESULTADO_PENDENTE;

    int corte = (j->num_baralhos * CARTAS_POR_BARALHO) / 4;
    if (pilha_tamanho(j->shoe) < corte) {
        reciclar_shoe(j);
    }

    j->estado = ESTADO_APOSTA;
    return true;
}

EstadoJogo jogo_estado(const Jogo *j) {
    if (j == NULL) {
        return ESTADO_APOSTA;
    }
    return j->estado;
}

int jogo_saldo(const Jogo *j) {
    return (j != NULL) ? j->saldo : 0;
}

int jogo_aposta_principal(const Jogo *j) {
    return (j != NULL) ? j->aposta_principal : 0;
}

int jogo_aposta_split(const Jogo *j) {
    return (j != NULL) ? j->aposta_split : 0;
}

int jogo_vitorias(const Jogo *j) {
    return (j != NULL) ? j->vitorias : 0;
}

int jogo_derrotas(const Jogo *j) {
    return (j != NULL) ? j->derrotas : 0;
}

int jogo_empates(const Jogo *j) {
    return (j != NULL) ? j->empates : 0;
}

bool jogo_tem_split(const Jogo *j) {
    return (j != NULL) ? j->tem_split : false;
}

int jogo_mao_ativa(const Jogo *j) {
    return (j != NULL) ? j->mao_ativa : 0;
}

int jogo_pontos_jogador(const Jogo *j) {
    if (j == NULL) {
        return 0;
    }
    return calcular_pontos(j->mao_jogador, false);
}

int jogo_pontos_split(const Jogo *j) {
    if (j == NULL || !j->tem_split) {
        return 0;
    }
    return calcular_pontos(j->mao_split, false);
}

int jogo_pontos_dealer(const Jogo *j) {
    if (j == NULL) {
        return 0;
    }
    return calcular_pontos(j->mao_dealer, true);
}

bool jogo_pode_double(const Jogo *j) {
    if (j == NULL || j->estado != ESTADO_TURNO_JOGADOR) {
        return false;
    }

    Lista *mao = (j->mao_ativa == 0) ? j->mao_jogador : j->mao_split;
    int aposta = (j->mao_ativa == 0) ? j->aposta_principal : j->aposta_split;

    return (lista_tamanho(mao) == 2 && j->saldo >= aposta);
}

bool jogo_pode_split(const Jogo *j) {
    if (j == NULL || j->estado != ESTADO_TURNO_JOGADOR || j->tem_split || j->mao_ativa != 0) {
        return false;
    }

    if (lista_tamanho(j->mao_jogador) != 2 || j->saldo < j->aposta_principal) {
        return false;
    }

    IteradorLista *it = iterador_criar(j->mao_jogador);
    if (it == NULL) {
        return false;
    }

    Carta c1, c2;
    bool ok = iterador_obter(it, &c1);
    iterador_avancar(it);
    ok = ok && iterador_obter(it, &c2);
    iterador_destruir(&it);

    if (!ok) {
        return false;
    }

    return (carta_valor_blackjack(c1.valor) == carta_valor_blackjack(c2.valor));
}

ResultadoMao jogo_resultado_principal(const Jogo *j) {
    return (j != NULL) ? j->resultado_principal : RESULTADO_PENDENTE;
}

ResultadoMao jogo_resultado_split(const Jogo *j) {
    return (j != NULL) ? j->resultado_split : RESULTADO_PENDENTE;
}

int jogo_cartas_shoe(const Jogo *j) {
    return (j != NULL) ? pilha_tamanho(j->shoe) : 0;
}

int jogo_cartas_descarte(const Jogo *j) {
    return (j != NULL) ? pilha_tamanho(j->descarte) : 0;
}

int jogo_obter_mao_jogador(const Jogo *j, Carta *buffer, int max_cartas) {
    if (j == NULL) {
        return 0;
    }
    return copiar_mao(j->mao_jogador, buffer, max_cartas);
}

int jogo_obter_mao_split(const Jogo *j, Carta *buffer, int max_cartas) {
    if (j == NULL || !j->tem_split) {
        return 0;
    }
    return copiar_mao(j->mao_split, buffer, max_cartas);
}

int jogo_obter_mao_dealer(const Jogo *j, Carta *buffer, int max_cartas) {
    if (j == NULL) {
        return 0;
    }
    return copiar_mao(j->mao_dealer, buffer, max_cartas);
}
