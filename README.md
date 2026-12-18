# Blackjack ED

Jogo de Blackjack para terminal, escrito em C11, feito para demonstrar duas
estruturas de dados lineares implementadas do zero (sem bibliotecas prontas):

| Estrutura | Arquivos | Papel no jogo |
|-----------|----------|---------------|
| Pilha (vetor dinamico, cresce por duplicacao) | `include/pilha.h`, `src/pilha.c` | Shoe (baralho de compra) e pilha de descarte |
| Lista (duplamente encadeada, circular, com no sentinela) | `include/lista.h`, `src/lista.c` | Mao do jogador, mao do split e mao do dealer |

## Integrantes

Preencher antes da entrega:

- Integrante 1 - nome - matricula
- Integrante 2 - nome - matricula
- Integrante 3 - nome - matricula
- Integrante 4 - nome - matricula
- Integrante 5 - nome - matricula

## Como as estruturas sao usadas

- **Pilha (shoe)**: as cartas de N baralhos sao empilhadas e embaralhadas
  (Fisher-Yates). Comprar uma carta e `pilha_desempilhar`. A capacidade inicial
  e `N * 52`, e a pilha ainda sabe crescer se necessario.
- **Pilha (descarte)**: ao fim de cada rodada as cartas das maos sao empilhadas
  no descarte. Quando o shoe acaba, ou passa do ponto de corte (25% do total),
  o descarte e desempilhado de volta no shoe, que e re-embaralhado.
- **Lista (maos)**: cada carta recebida entra com `lista_inserir_fim`. O
  iterador percorre a mao para somar pontos (As vale 11 ou 1), revelar a carta
  escondida do dealer (`iterador_alterar`) e, no split, retirar a segunda carta
  da mao (`iterador_remover_atual`), que e uma remocao em posicao intermediaria
  feita exclusivamente por iterador, como exige a especificacao.

## Regras implementadas

Aposta, Hit, Stand, Double, Split (uma vez), blackjack natural pagando 3:2,
dealer compra ate 17, empate devolve a aposta, saldo inicial de 1000 e 2
baralhos.

## Estrutura do repositorio

```
include/   interfaces (.h) - API publica de cada TAD
src/       implementacoes (.c) e main
tests/     testes unitarios com Check
docs/      Doxyfile (documentacao automatica)
Makefile   automacao de build, testes e documentacao
```

Camadas: `main` -> `ui_terminal` -> `jogo` -> `pilha` / `lista` -> `carta`.
Cada camada usa somente a API publica da camada abaixo; as structs de `Pilha`,
`Lista`, `IteradorLista` e `Jogo` sao opacas (definidas apenas nos `.c`).

## Compilacao e execucao

Requisitos: `gcc`, `make`. Opcionais: `check` (testes), `valgrind`, `doxygen`.

```
make          # compila build/blackjack
make run      # compila e executa
make test     # testes unitarios (Check)
make sanitize # testes com AddressSanitizer e UBSan
make valgrind # testes sob valgrind (verifica vazamentos)
make docs     # gera docs/html/index.html (Doxygen)
make clean
```

No Windows use MSYS2 (UCRT64/MinGW64) ou WSL com `gcc` e `make` instalados.

## Como jogar

1. Digite o valor da aposta (0 sai do jogo).
2. Na sua vez escolha: `H` (hit), `S` (stand), `D` (double, so com 2 cartas),
   `P` (split, so com 2 cartas de mesmo valor) ou `Q` (sair).
3. Ao fim da rodada siga as instrucoes na tela para uma nova rodada.

## Complexidade

| Operacao | Pilha | Lista |
|----------|-------|-------|
| inserir / remover nas extremidades | O(1) (empilhar: O(1) amortizado) | O(1) |
| consultar topo / tamanho / vazia | O(1) | O(1) |
| percorrer / destruir | - | O(n) |
| remover no meio via iterador | - | O(1) apos posicionar o iterador |

## Gerenciamento de memoria

- Toda estrutura tem `*_criar` e `*_destruir(T **)`; o destruidor zera o
  ponteiro do chamador, tornando a destruicao dupla segura.
- Falhas de `malloc`/`realloc` retornam `NULL` ou `false` sem corromper o estado
  (ex.: `pilha_empilhar` mantem o vetor antigo se `realloc` falhar).
- `jogo_criar` desfaz o que ja alocou se alguma etapa falhar.
