#include <stdio.h>
#include "cobra/cobra.h"
#include "jogo/jogo.h"

int main() {
    Jogo jogo;

    // Inicializa a cobra
    inicializarCobra(&jogo.cobra);

    // Cria os segmentos iniciais
    inserirSegmento(&jogo.cobra, 5, 5);
    inserirSegmento(&jogo.cobra, 6, 5);
    inserirSegmento(&jogo.cobra, 7, 5);

    // Inicializa e desenha o tabuleiro
    inicializarTabuleiro(&jogo);
    atualizarTabuleiro(&jogo);
    desenharCobra(&jogo);
    imprimirTabuleiro(&jogo);

    // Libera a memória alocada
    liberarCobra(&jogo.cobra);

    return 0;
}