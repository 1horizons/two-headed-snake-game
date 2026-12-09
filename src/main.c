#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jogo/jogo.h"

int main() {

    // INICIA O GERADOR ALEATÓRIO USADO PARA POSICIONAR AS FRUTAS
    srand(time(NULL));

    // CRIA E PREPARA O ESTADO INICIAL DO JOGO
    Jogo jogo;
    inicializarJogo(&jogo);

    printf("+--------------------------------------------------+\n");
    printf("|                 JOGO DA COBRINHA                 |\n");
    printf("|                                                  |\n");
    printf("|                    o-o-o->                       |\n");
    printf("|                                                  |\n");
    printf("| COMO JOGAR                                       |\n");
    printf("|  W - cima; A - esquerda; S - baixo; D - direita |\n");
    printf("|  @ - fruta comum vale 1 ponto                   |\n");
    printf("|  $ - fruta especial inverte cabeca e direcao    |\n");
 
    printf("|  Evite as paredes e o proprio corpo.             |\n");
    printf("|                                                  |\n");
    printf("|             PRESSIONE ENTER PARA JOGAR           |\n");
    printf("+--------------------------------------------------+\n");

    // ESPERA O JOGADOR ESTAR PRONTO ANTES DE COMEÇAR
    getchar();

    executarJogo(&jogo);

    // LIBERA OS NÓS DA LISTA QUE REPRESENTA A COBRA
    liberarCobra(&jogo.cobra);

    return 0;
}