#ifndef COBRA_H
#define COBRA_H
#define CIMA 0
#define BAIXO 1
#define ESQUERDA 2
#define DIREITA 3

typedef struct No{
    int cord_x;
    int cord_y;

    struct No *ant;
    struct No *prox;

} No;

typedef struct {
    No *inicio;
    No *fim;
    int cabeca;
} Cobra;

void inicializarCobra(Cobra *cobra);
void inserirSegmento(Cobra *cobra, int cord_x, int cord_y);
void liberarCobra(Cobra *cobra);
void moverCobra(Cobra *cobra, int direcao);
void imprimirCobra(Cobra *cobra);
void crescerCobra(Cobra *cobra, int cord_x, int cord_y);
void inverterCabeca(Cobra *cobra);
#endif