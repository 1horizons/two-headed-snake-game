    #include "cobra.h"
    #include <stdio.h>
    #include <stdlib.h>

    void inicializarCobra(Cobra *cobra) {
        cobra->inicio = NULL;
        cobra->fim = NULL;
        cobra->cabeca = 0;
    }

    void inserirSegmento(Cobra *cobra, int cord_x, int cord_y) {
        No *novoNo = malloc(sizeof(No));

        // FAZ A VERIFICAÇAO SE O NOVO NÓ FOI ALOCADO COM SUCESSO
        if (novoNo == NULL) {
            printf("Erro ao alocar memoria,\n");
            return;
        }

        // INICIALIZA OS VALORES DO NOVO NÓ
        novoNo->cord_x = cord_x;
        novoNo->cord_y = cord_y;
        novoNo->ant = NULL;
        novoNo->prox = NULL;

        // VERIFICA SE A COBRA ESTÁ VAZIA
        if (cobra->inicio == NULL) {
            cobra->inicio = novoNo;
            cobra->fim = novoNo;
        }
        // SE A COBRA NÃO ESTÁ VAZIA, INSERE O NOVO NÓ NO FINAL DA LISTA
        else {
            novoNo->ant = cobra->fim;
            cobra->fim->prox = novoNo;
            cobra->fim = novoNo;
        }
    }

    void liberarCobra(Cobra *cobra) {
        // LIBERA A MEMÓRIA ALOCADA PARA CADA NÓ DA COBRA
        
        No *atual = cobra->inicio;
        while (atual != NULL) {
            // ARMAZENA O PRÓXIMO NÓ ANTES DE LIBERAR O ATUAL
            No *proximo = atual->prox;
            free(atual);
            atual = proximo;
        }
        // REINICIALIZA OS PONTEIROS DA COBRA PARA NULL
        cobra->inicio = NULL;
        cobra->fim = NULL;
    }

    void moverCobra(Cobra *cobra, int direcao) {
        // VERIFICA SE A COBRA POSSUI SEGMENTOS PARA MOVER
        
        if (cobra->inicio == NULL) {
            printf("A cobra nao possui segmentos para mover\n");
            return;
        }

        // DETERMINA QUAL É A CABEÇA ATIVA DA COBRA (INÍCIO OU FIM) COM BASE NO VALOR DE CABEÇA
        No *cabecaAtiva;

        if (cobra->cabeca == 0) {
            cabecaAtiva = cobra->inicio;
        } else {
            cabecaAtiva = cobra->fim;
        }

        // CALCULA AS NOVAS COORDENADAS DA CABEÇA COM BASE NA DIREÇÃO
        int novaX = cabecaAtiva->cord_x;
        int novaY = cabecaAtiva->cord_y;

        switch (direcao) {
            case CIMA:
                novaY--;
                break;
            case BAIXO:
                novaY++;
                break;
            case ESQUERDA:
                novaX--;
                break;
            case DIREITA:
                novaX++;
                break;    
            default:
                printf("Direcao invalida\n");
                return;
        }

        
        if (cobra->inicio == cobra->fim) {
            // SE A COBRA POSSUI APENAS UM SEGMENTO, ATUALIZA AS COORDENADAS DA CABEÇA
            cabecaAtiva->cord_x = novaX;
            cabecaAtiva->cord_y = novaY;
            return;
        }

        No *ultimoSegmento = cobra->fim;

        if (cobra->cabeca == 0) {
            // SE A CABEÇA ATIVA É O INÍCIO, REMOVE O ÚLTIMO SEGMENTO E INSERE UM NOVO SEGMENTO NA CABEÇA
            ultimoSegmento->ant->prox = NULL;
            cobra->fim = ultimoSegmento->ant;

            // ATUALIZA AS COORDENADAS DO NOVO SEGMENTO DA CABEÇA
            ultimoSegmento->prox = cobra->inicio;
            cobra->inicio->ant = ultimoSegmento;
            ultimoSegmento->ant = NULL;
            cobra->inicio = ultimoSegmento;
            
            ultimoSegmento->cord_x = novaX;
            ultimoSegmento->cord_y = novaY;
        } else {
            // SE FOR 1, REMOVE O PRIMERIO SEGMENTO E INSERE UM NOVO SEGMENTO NO FIM
            No *primeiroSegmento = cobra->inicio;
            cobra->inicio = primeiroSegmento->prox;

            //INSERE O PRIMEIRO SEGMENTO NO FIM DA COBRA
            primeiroSegmento->ant = cobra->fim;
            cobra->inicio->ant = NULL;
            cobra->fim->prox = primeiroSegmento;
            primeiroSegmento->prox = NULL;
            cobra->fim = primeiroSegmento;

            // ATUALIZA AS COORDENADAS DO NOVO SEGMENTO

            primeiroSegmento->cord_x = novaX;
            primeiroSegmento->cord_y = novaY;
        }
    
    }

// FUNCAO DE TESTE    
void imprimirCobra(Cobra *cobra) {
    No *atual = cobra->inicio;

    while (atual != NULL) {
        printf("Posição: (%d, %d)\n", atual->cord_x, atual->cord_y);

        atual = atual->prox;
    }
}

void crescerCobra(Cobra *cobra, int cord_x, int cord_y) {
    // INSERE UM NOVO SEGMENTO NA CABEÇA DA COBRA COM AS COORDENADAS ESPECIFICADAS
    No *novoNo = malloc(sizeof(No));

    if (novoNo == NULL) {
        printf("Erro ao alocar memoria\n");
        return;
    }

    // INICIALIZA OS VALORES DO NOVO NÓ
    novoNo->prox = NULL;
    novoNo->ant = NULL;
    novoNo->cord_x = cord_x;
    novoNo->cord_y = cord_y;



    if (cobra->inicio == NULL) {
        // SE A COBRA ESTÁ VAZIA, O NOVO NÓ SERÁ O INÍCIO E O FIM
        cobra->inicio = novoNo;
        cobra->fim = novoNo;
    } else if (cobra->cabeca == 0) {
        // SE A COBRA NÃO ESTÁ VAZIA, INSERE O NOVO NÓ NO INÍCIO DA LISTA
        novoNo->prox = cobra->inicio;
        cobra->inicio->ant = novoNo;
        cobra->inicio = novoNo;
    } else {
        // SE A COBRA NÃO ESTÁ VAZIA, INSERE O NOVO NÓ NO FIM DA LISTA
        novoNo->ant = cobra->fim;
        cobra->fim->prox = novoNo;
        cobra->fim = novoNo;
    }

}

void inverterCabeca(Cobra *cobra) {
    // ALTERNA QUAL EXTREMIDADE DA COBRA REPRESENTA A CABECA
    cobra->cabeca = 1 - cobra->cabeca;
}

