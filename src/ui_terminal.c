#include "ui_terminal.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARTAS_MAO 21
#define TAM_BUFFER_ENTRADA 128

#define COR_RESET    "\033[0m"
#define COR_NEGRITO  "\033[1m"
#define COR_VERMELHO "\033[31m"
#define COR_VERDE    "\033[32m"
#define COR_AMARELO  "\033[33m"
#define COR_AZUL     "\033[34m"
#define COR_CIANO    "\033[36m"

static const char *texto_valor(ValorCarta v) {
    switch (v) {
        case AS:     return "A";
        case DOIS:   return "2";
        case TRES:   return "3";
        case QUATRO: return "4";
        case CINCO:  return "5";
        case SEIS:   return "6";
        case SETE:   return "7";
        case OITO:   return "8";
        case NOVE:   return "9";
        case DEZ:    return "10";
        case VALETE: return "J";
        case DAMA:   return "Q";
        case REI:    return "K";
        default:     return "?";
    }
}

static const char *simbolo_naipe(Naipe n) {
    switch (n) {
        case COPAS:   return "\xe2\x99\xa5"; /* ♥ */
        case OUROS:   return "\xe2\x99\xa6"; /* ♦ */
        case ESPADAS: return "\xe2\x99\xa0"; /* ♠ */
        case PAUS:    return "\xe2\x99\xa3"; /* ♣ */
        default:      return "?";
    }
}

static const char *cor_naipe(Naipe n) {
    if (n == COPAS || n == OUROS) {
        return COR_VERMELHO;
    }
    return COR_NEGRITO;
}

static const char *texto_resultado(ResultadoMao res) {
    switch (res) {
        case RESULTADO_BLACKJACK: return COR_AMARELO COR_NEGRITO "BLACKJACK! (3:2)" COR_RESET;
        case RESULTADO_VITORIA:   return COR_VERDE COR_NEGRITO "VITORIA!" COR_RESET;
        case RESULTADO_DERROTA:   return COR_VERMELHO COR_NEGRITO "DERROTA" COR_RESET;
        case RESULTADO_EMPATE:    return COR_CIANO COR_NEGRITO "EMPATE (Push)" COR_RESET;
        case RESULTADO_PENDENTE:
        default:                  return "";
    }
}

static void desenhar_cartas(const Carta *cartas, int qtd) {
    if (qtd <= 0) {
        printf("  (sem cartas)\n");
        return;
    }

    /* Linha 1: topo */
    printf("  ");
    for (int i = 0; i < qtd; i++) {
        printf("%s\xe2\x94\x8c\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x90%s ",
               cartas[i].virada ? cor_naipe(cartas[i].naipe) : COR_AZUL,
               COR_RESET);
    }
    printf("\n");

    /* Linha 2: valor superior esquerdo */
    printf("  ");
    for (int i = 0; i < qtd; i++) {
        if (cartas[i].virada) {
            printf("%s\xe2\x94\x82%-2s   \xe2\x94\x82%s ",
                   cor_naipe(cartas[i].naipe),
                   texto_valor(cartas[i].valor),
                   COR_RESET);
        } else {
            printf("%s\xe2\x94\x82\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x94\x82%s ",
                   COR_AZUL, COR_RESET);
        }
    }
    printf("\n");

    /* Linha 3: naipe central */
    printf("  ");
    for (int i = 0; i < qtd; i++) {
        if (cartas[i].virada) {
            printf("%s\xe2\x94\x82  %s  \xe2\x94\x82%s ",
                   cor_naipe(cartas[i].naipe),
                   simbolo_naipe(cartas[i].naipe),
                   COR_RESET);
        } else {
            printf("%s\xe2\x94\x82\xe2\x96\x91\xe2\x96\x91?\xe2\x96\x91\xe2\x96\x91\xe2\x94\x82%s ",
                   COR_AZUL, COR_RESET);
        }
    }
    printf("\n");

    /* Linha 4: valor inferior direito */
    printf("  ");
    for (int i = 0; i < qtd; i++) {
        if (cartas[i].virada) {
            printf("%s\xe2\x94\x82   %2s\xe2\x94\x82%s ",
                   cor_naipe(cartas[i].naipe),
                   texto_valor(cartas[i].valor),
                   COR_RESET);
        } else {
            printf("%s\xe2\x94\x82\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x94\x82%s ",
                   COR_AZUL, COR_RESET);
        }
    }
    printf("\n");

    /* Linha 5: base */
    printf("  ");
    for (int i = 0; i < qtd; i++) {
        printf("%s\xe2\x94\x94\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x98%s ",
               cartas[i].virada ? cor_naipe(cartas[i].naipe) : COR_AZUL,
               COR_RESET);
    }
    printf("\n");
}

static bool ler_linha(char *buf, size_t tam) {
    if (fgets(buf, (int)tam, stdin) == NULL) {
        return false;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        if (len > 1 && buf[len - 2] == '\r') {
            buf[len - 2] = '\0';
        }
    } else {
        /* Descarta excesso no buffer de entrada para nao contaminar leituras futuras */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    return true;
}

static bool ler_inteiro(const char *prompt, int *saida, bool *eof_encontrado) {
    char buf[TAM_BUFFER_ENTRADA];
    printf("%s", prompt);
    fflush(stdout);

    if (!ler_linha(buf, sizeof(buf))) {
        *eof_encontrado = true;
        return false;
    }

    char *p = buf;
    while (isspace((unsigned char)*p)) {
        p++;
    }

    if (*p == '\0') {
        return false;
    }

    errno = 0;
    char *fim = NULL;
    long val = strtol(p, &fim, 10);
    if (errno == ERANGE || fim == p || val < INT_MIN || val > INT_MAX) {
        return false;
    }

    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    if (*fim != '\0') {
        return false;
    }

    *saida = (int)val;
    return true;
}

static bool ler_opcao(const char *prompt, char *saida, bool *eof_encontrado) {
    char buf[TAM_BUFFER_ENTRADA];
    printf("%s", prompt);
    fflush(stdout);

    if (!ler_linha(buf, sizeof(buf))) {
        *eof_encontrado = true;
        return false;
    }

    char *p = buf;
    while (isspace((unsigned char)*p)) {
        p++;
    }

    if (*p == '\0') {
        *saida = '\0';
        return true;
    }

    char opcao = (char)toupper((unsigned char)*p);
    p++;
    while (isspace((unsigned char)*p)) {
        p++;
    }

    if (*p != '\0') {
        return false;
    }

    *saida = opcao;
    return true;
}

void ui_terminal_desenhar_mesa(const Jogo *j) {
    if (j == NULL) {
        return;
    }

    printf("\n");
    printf(COR_CIANO "============================================================\n" COR_RESET);
    printf(COR_NEGRITO "  BLACKJACK 21  " COR_RESET
           "| Saldo: " COR_VERDE "$%d" COR_RESET
           " | Placar: %dV / %dD / %dE\n",
           jogo_saldo(j), jogo_vitorias(j), jogo_derrotas(j), jogo_empates(j));
    printf("  Shoe: %d cartas | Descarte: %d cartas\n",
           jogo_cartas_shoe(j), jogo_cartas_descarte(j));
    printf(COR_CIANO "============================================================\n" COR_RESET);

    EstadoJogo estado = jogo_estado(j);
    if (estado == ESTADO_APOSTA) {
        return;
    }

    /* Mao do Dealer */
    Carta mao_dealer[MAX_CARTAS_MAO];
    int qtd_dealer = jogo_obter_mao_dealer(j, mao_dealer, MAX_CARTAS_MAO);
    bool tem_oculta = false;
    for (int i = 0; i < qtd_dealer; i++) {
        if (!mao_dealer[i].virada) {
            tem_oculta = true;
            break;
        }
    }

    printf("\n" COR_NEGRITO "Dealer" COR_RESET " (%s: %d)\n",
           tem_oculta ? "Pontos visiveis" : "Pontos",
           jogo_pontos_dealer(j));
    desenhar_cartas(mao_dealer, qtd_dealer);

    /* Mao principal do Jogador */
    Carta mao_jog[MAX_CARTAS_MAO];
    int qtd_jog = jogo_obter_mao_jogador(j, mao_jog, MAX_CARTAS_MAO);
    bool ativa_principal = (estado == ESTADO_TURNO_JOGADOR && jogo_tem_split(j) && jogo_mao_ativa(j) == 0);

    printf("\n" COR_NEGRITO "%s" COR_RESET " (Pontos: %d | Aposta: $%d)%s",
           jogo_tem_split(j) ? "Jogador - Mao 1" : "Jogador",
           jogo_pontos_jogador(j),
           jogo_aposta_principal(j),
           ativa_principal ? COR_AMARELO "  <<< ATIVA" COR_RESET : "");

    if (estado == ESTADO_FIM_RODADA) {
        printf("  -> %s", texto_resultado(jogo_resultado_principal(j)));
    }
    printf("\n");
    desenhar_cartas(mao_jog, qtd_jog);

    /* Mao de Split, se existir */
    if (jogo_tem_split(j)) {
        Carta mao_sp[MAX_CARTAS_MAO];
        int qtd_sp = jogo_obter_mao_split(j, mao_sp, MAX_CARTAS_MAO);
        bool ativa_split = (estado == ESTADO_TURNO_JOGADOR && jogo_mao_ativa(j) == 1);

        printf("\n" COR_NEGRITO "Jogador - Mao 2 (Split)" COR_RESET " (Pontos: %d | Aposta: $%d)%s",
               jogo_pontos_split(j),
               jogo_aposta_split(j),
               ativa_split ? COR_AMARELO "  <<< ATIVA" COR_RESET : "");

        if (estado == ESTADO_FIM_RODADA) {
            printf("  -> %s", texto_resultado(jogo_resultado_split(j)));
        }
        printf("\n");
        desenhar_cartas(mao_sp, qtd_sp);
    }

    printf("\n");
}

static void limpar_tela(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

void ui_terminal_executar(Jogo *j) {
    if (j == NULL) {
        return;
    }

    bool rodando = true;
    bool eof = false;
    char aviso[TAM_BUFFER_ENTRADA] = "Bem-vindo ao Blackjack!";
    bool aviso_erro = false;

    while (rodando && !eof) {
        EstadoJogo estado = jogo_estado(j);

        limpar_tela();
        ui_terminal_desenhar_mesa(j);

        if (aviso[0] != '\0') {
            printf("%s%s%s\n\n",
                   aviso_erro ? COR_VERMELHO : COR_AMARELO COR_NEGRITO,
                   aviso,
                   COR_RESET);
            aviso[0] = '\0';
            aviso_erro = false;
        }

        if (estado == ESTADO_APOSTA) {
            if (jogo_saldo(j) <= 0) {
                printf(COR_VERMELHO "Seu saldo chegou a $0. Fim de jogo!\n" COR_RESET);
                break;
            }

            int aposta = 0;
            printf("Digite sua aposta (1 a %d) ou 0 para sair.\n", jogo_saldo(j));
            if (!ler_inteiro("Aposta: $", &aposta, &eof)) {
                if (!eof) {
                    snprintf(aviso, sizeof(aviso), "Entrada invalida. Informe um numero inteiro.");
                    aviso_erro = true;
                }
                continue;
            }

            if (aposta == 0) {
                rodando = false;
                continue;
            }

            if (!jogo_apostar(j, aposta)) {
                snprintf(aviso, sizeof(aviso),
                         "Aposta invalida. Escolha um valor entre 1 e %d.",
                         jogo_saldo(j));
                aviso_erro = true;
            }
        } else if (estado == ESTADO_TURNO_JOGADOR) {
            printf("Acoes: [H] Hit | [S] Stand");
            if (jogo_pode_double(j)) {
                printf(" | [D] Double");
            }
            if (jogo_pode_split(j)) {
                printf(" | [P] Split");
            }
            printf(" | [Q] Sair\n");

            char op = '\0';
            if (!ler_opcao("Escolha: ", &op, &eof)) {
                if (!eof) {
                    snprintf(aviso, sizeof(aviso), "Opcao invalida. Digite apenas uma letra.");
                    aviso_erro = true;
                }
                continue;
            }

            switch (op) {
                case 'H':
                    jogo_hit(j);
                    break;
                case 'S':
                    jogo_stand(j);
                    break;
                case 'D':
                    if (!jogo_double(j)) {
                        snprintf(aviso, sizeof(aviso), "Double indisponivel nesta jogada.");
                        aviso_erro = true;
                    }
                    break;
                case 'P':
                    if (!jogo_split(j)) {
                        snprintf(aviso, sizeof(aviso), "Split indisponivel nesta jogada.");
                        aviso_erro = true;
                    }
                    break;
                case 'Q':
                    rodando = false;
                    break;
                default:
                    snprintf(aviso, sizeof(aviso), "Comando desconhecido. Tente novamente.");
                    aviso_erro = true;
                    break;
            }
        } else if (estado == ESTADO_FIM_RODADA) {
            if (jogo_saldo(j) <= 0) {
                printf(COR_VERMELHO "Voce ficou sem saldo! Fim de jogo.\n" COR_RESET);
                break;
            }

            char op = '\0';
            if (!ler_opcao("Pressione [Enter] para nova rodada ou [Q] para sair: ", &op, &eof)) {
                if (!eof) {
                    snprintf(aviso, sizeof(aviso), "Entrada invalida.");
                    aviso_erro = true;
                }
                continue;
            }

            if (op == 'Q') {
                rodando = false;
            } else if (op == '\0' || op == 'N') {
                jogo_nova_rodada(j);
            } else {
                snprintf(aviso, sizeof(aviso),
                         "Pressione [Enter] para continuar ou [Q] para sair.");
                aviso_erro = true;
            }
        } else {
            break;
        }
    }

    printf("\n" COR_CIANO "Obrigado por jogar! Saldo final: $%d (%dV / %dD / %dE)\n" COR_RESET,
           jogo_saldo(j), jogo_vitorias(j), jogo_derrotas(j), jogo_empates(j));
}
