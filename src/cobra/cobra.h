#ifndef COBRA_H
#define COBRA_H
// VALORES USADOS PARA REPRESENTAR AS DIREÇÕES DO MOVIMENTO
#define CIMA 0
#define BAIXO 1
#define ESQUERDA 2
#define DIREITA 3

// CADA NÓ ARMAZENA A POSIÇÃO DE UM SEGMENTO E SEUS VIZINHOS NA LISTA
typedef struct No{
    int cord_x;
    int cord_y;

    struct No *ant;
    struct No *prox;

} No;

// A COBRA GUARDA AS DUAS PONTAS DA LISTA E QUAL DELAS É A CABEÇA ATIVA
typedef struct {
    No *inicio;
    No *fim;
    // 0 INDICA O INÍCIO; 1 INDICA O FIM
    int cabeca;
} Cobra;

void inicializarCobra(Cobra *cobra);
void inserirSegmento(Cobra *cobra, int cord_x, int cord_y);
void liberarCobra(Cobra *cobra);
void moverCobra(Cobra *cobra, int novaX, int novaY, int crescer);
void imprimirCobra(Cobra *cobra);
void inverterCabeca(Cobra *cobra);
#endif