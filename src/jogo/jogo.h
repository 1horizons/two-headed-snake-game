#ifndef JOGO_H
#define JOGO_H
#define ALTURA 20
#define LARGURA 30

#include "../cobra/cobra.h"

typedef struct {
    Cobra cobra;
    int direcaoAtual;

    char tabuleiro[ALTURA][LARGURA];
    char tabuleiroVisivel[ALTURA][LARGURA];
} Jogo;



void inverterDirecao(Jogo *jogo);
void comerFrutaEspecial(Jogo *jogo);
void atualizarTabuleiro(Jogo *jogo);
void desenharCobra(Jogo *jogo);
void imprimirTabuleiro(Jogo *jogo);
void inicializarTabuleiro(Jogo *jogo);
#endif