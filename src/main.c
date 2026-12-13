#include "jogo.h"
#include "ui_terminal.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BARALHOS_PADRAO 2
#define SALDO_INICIAL_PADRAO 1000

int main(void) {
    srand((unsigned int)time(NULL));

    Jogo *jogo = jogo_criar(NUM_BARALHOS_PADRAO, SALDO_INICIAL_PADRAO);
    if (jogo == NULL) {
        fprintf(stderr, "Erro: falha ao inicializar o jogo.\n");
        return EXIT_FAILURE;
    }

    ui_terminal_executar(jogo);
    jogo_destruir(&jogo);

    return EXIT_SUCCESS;
}
