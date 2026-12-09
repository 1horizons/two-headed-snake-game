#include "jogo.h"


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