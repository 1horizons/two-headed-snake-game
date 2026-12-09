#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jogo/jogo.h"

int main() {

    srand(time(NULL));

    Jogo jogo;

    inicializarJogo(&jogo);

    printf("=== JOGO DA COBRINHA ===\n");
    printf("Pressione ENTER para iniciar.\n");

    getchar();

    executarJogo(&jogo);

    liberarCobra(&jogo.cobra);

    return 0;
}