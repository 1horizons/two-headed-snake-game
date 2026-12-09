#ifndef JOGO_H
#define JOGO_H
// DIMENSÕES DO TABULEIRO, INCLUINDO AS BORDAS
#define ALTURA 20
#define LARGURA 30

#include "../cobra/cobra.h"

// REÚNE O ESTADO DO JOGO PARA SER COMPARTILHADO ENTRE SUAS FUNÇÕES
typedef struct {
    Cobra cobra;
    int direcaoAtual;
    int gameOver;
    int pontuacao;

    // TABULEIRO LÓGICO E CÓPIA USADA PARA DESENHAR A TELA
    char tabuleiro[ALTURA][LARGURA];
    char tabuleiroVisivel[ALTURA][LARGURA];

    // POSIÇÃO DA FRUTA COMUM
    int frutaX;
    int frutaY;

    // POSIÇÃO E ESTADO DA FRUTA ESPECIAL
    int frutaEspecialX;
    int frutaEspecialY;
    int frutaEspecialAtiva;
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
void gerarFrutaEspecial(Jogo *jogo);
void desenharFrutaEspecial(Jogo *jogo);
int verificarFrutaEspecial(Jogo *jogo, int novaX, int novaY);
#endif