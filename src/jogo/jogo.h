#ifndef JOGO_H
#define JOGO_H

#include "../cobra/cobra.h"

typedef struct {
    Cobra cobra;
    int direcaoAtual;

} Jogo;

void inverterDirecao(Jogo *jogo);
void comerFrutaEspecial(Jogo *jogo);

#endif