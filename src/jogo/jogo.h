#ifndef JOGO_H
#define JOGO_H
#define ALTURA 20
#define LARGURA 30

#include "../cobra/cobra.h"

typedef struct {
    Cobra cobra;
    int direcaoAtual;
    int gameOver;
    int pontuacao;

    char tabuleiro[ALTURA][LARGURA];
    char tabuleiroVisivel[ALTURA][LARGURA];

    int frutaX;
    int frutaY;

} Jogo;



void inverterDirecao(Jogo *jogo);
void comerFrutaEspecial(Jogo *jogo);
void atualizarTabuleiro(Jogo *jogo);
void desenharCobra(Jogo *jogo);
void imprimirTabuleiro(Jogo *jogo);
void inicializarTabuleiro(Jogo *jogo);
void gerarFruta(Jogo *jogo);
void desenharFruta(Jogo *jogo);
void renderizarJogo(Jogo *jogo);
int verificarFruta(Jogo *jogo, int novaX, int novaY);
void movimentarJogo(Jogo *jogo);
int verificarColisao(Jogo *jogo, int novaX, int novaY, int crescer);
void inicializarJogo(Jogo *jogo);
void atualizarDirecao(Jogo *jogo, char tecla);
void lerTeclado(Jogo *jogo);
void executarJogo(Jogo *jogo);
#endif