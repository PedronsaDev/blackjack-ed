/**
 * @file ui_terminal.h
 * @brief Interface de terminal. Depende apenas da API publica de jogo.h.
 */
#ifndef UI_TERMINAL_H
#define UI_TERMINAL_H

#include "jogo.h"

/** @brief Desenha a mesa (maos, apostas, saldo) no estado atual. */
void ui_terminal_desenhar_mesa(const Jogo *j);

/** @brief Loop principal: le comandos e aciona o jogo ate o usuario sair. */
void ui_terminal_executar(Jogo *j);

#endif // UI_TERMINAL_H
