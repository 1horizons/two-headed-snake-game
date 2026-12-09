#include "jogo.h"
#include <stdio.h>

void inverterDirecao(Jogo *jogo) {
    switch (jogo->direcaoAtual) {
        case CIMA:
            jogo->direcaoAtual = BAIXO;
            break;
        case BAIXO:
            jogo->direcaoAtual = CIMA;
            break;
        case ESQUERDA:
            jogo->direcaoAtual = DIREITA;
            break;
        case DIREITA:
            jogo->direcaoAtual = ESQUERDA;
            break;
        default:
            return;
    }
}

void comerFrutaEspecial(Jogo *jogo) {
    // AO COMER A FRUTA ESPECIAL, A COBRA INVERTE A CABEÇA
    inverterCabeca(&jogo->cobra);
    inverterDirecao(jogo);
}

void inicializarTabuleiro(Jogo *jogo) {
    // CRIA UM LOOP QUE INICIALIZA O TABULEIRO E AS PAREDES COM LOGICA CONDICIONAL
    for (int i = 0; i < ALTURA; i++) {
        for (int j = 0; j < LARGURA; j++) {
            if (i == 0 || i == ALTURA - 1 || j == 0 || j == LARGURA - 1) {
                jogo->tabuleiro[i][j] = '#';
            } else {
                jogo->tabuleiro[i][j] = ' ';
            }

            jogo->tabuleiroVisivel[i][j] = ' ';

        }
    }
}

void imprimirTabuleiro(Jogo *jogo) {
    for (int i = 0; i <ALTURA; i++) {
        for (int j = 0; j < LARGURA; j++) {
            printf("%c", jogo->tabuleiroVisivel[i][j]); 
        }
        printf("\n");
    }

}

void atualizarTabuleiro(Jogo *jogo) {
    for (int i = 0; i < ALTURA; i++) {
        for (int j = 0; j< LARGURA; j++) {
            jogo->tabuleiroVisivel[i][j] = jogo->tabuleiro[i][j];
        }
    }
    
}

void desenharCobra(Jogo *jogo) {
    No *atual = jogo->cobra.inicio;

    while (atual != NULL) {
        jogo->tabuleiroVisivel[atual->cord_y][atual->cord_x] = 'o';

        atual = atual->prox;
    }
}