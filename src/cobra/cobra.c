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
        cobra->cabeca = 0;
    }

    

void moverCobra(Cobra *cobra, int novaX, int novaY, int crescer) {

    if (cobra->inicio == NULL) {
        return;
    }

    if (crescer == 1) {

        No *novoNo = malloc(sizeof(No));

        if (novoNo == NULL) {
            printf("Falha ao alocar memoria\n");
            return;
        }

        novoNo->cord_x = novaX;
        novoNo->cord_y = novaY;
        novoNo->ant = NULL;
        novoNo->prox = NULL;

        if (cobra->cabeca == 0) {

            novoNo->prox = cobra->inicio;
            cobra->inicio->ant = novoNo;
            cobra->inicio = novoNo;

        } else {

            novoNo->ant = cobra->fim;
            cobra->fim->prox = novoNo;
            cobra->fim = novoNo;
        }

        return;
    }

    if (cobra->inicio == cobra->fim) {

        cobra->inicio->cord_x = novaX;
        cobra->inicio->cord_y = novaY;

        return;
    }

    if (cobra->cabeca == 0) {

        No *cauda = cobra->fim;

        cobra->fim = cauda->ant;
        cobra->fim->prox = NULL;

        cauda->ant = NULL;
        cauda->prox = cobra->inicio;
        cobra->inicio->ant = cauda;
        cobra->inicio = cauda;

        cauda->cord_x = novaX;
        cauda->cord_y = novaY;

    } else {

        No *cauda = cobra->inicio;

        cobra->inicio = cauda->prox;
        cobra->inicio->ant = NULL;

        cauda->prox = NULL;
        cauda->ant = cobra->fim;
        cobra->fim->prox = cauda;
        cobra->fim = cauda;

        cauda->cord_x = novaX;
        cauda->cord_y = novaY;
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

void inverterCabeca(Cobra *cobra) {
    // ALTERNA QUAL EXTREMIDADE DA COBRA REPRESENTA A CABECA
    cobra->cabeca = 1 - cobra->cabeca;
}

