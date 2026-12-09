#include "jogo.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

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

        if ((jogo->cobra.cabeca == 0 && atual == jogo->cobra.inicio) ||
            (jogo->cobra.cabeca == 1 && atual == jogo->cobra.fim)) {

            jogo->tabuleiroVisivel[atual->cord_y][atual->cord_x] = 'O';

        } else {
            jogo->tabuleiroVisivel[atual->cord_y][atual->cord_x] = 'o';
        }

        atual = atual->prox;
    }
}

void gerarFruta(Jogo *jogo) {
    int ocupada;
    No *atual;

    do {
        ocupada = 0;

        jogo->frutaX = 1 + rand() % (LARGURA - 2);
        jogo->frutaY = 1 + rand() % (ALTURA - 2);

        atual = jogo->cobra.inicio;

        while (atual != NULL) {
            if (atual->cord_x == jogo->frutaX &&
                atual->cord_y == jogo->frutaY) {

                ocupada = 1;
                break;
            }

            atual = atual->prox;
        }

    } while (ocupada == 1);
}

void desenharFruta(Jogo *jogo){
    jogo->tabuleiroVisivel[jogo->frutaY][jogo->frutaX] = '@';
}

void renderizarJogo(Jogo *jogo) {

    atualizarTabuleiro(jogo);
    desenharCobra(jogo);
    desenharFruta(jogo);
    imprimirTabuleiro(jogo);

}

int verificarFruta(Jogo *jogo, int novaX, int novaY) {
    if (novaX == jogo->frutaX && novaY == jogo->frutaY) {
        return 1;
    }

    return 0;
}


void movimentarJogo(Jogo *jogo) {

    if (jogo->cobra.inicio == NULL) {
        return;
    }

    No *cabecaAtiva;

    if (jogo->cobra.cabeca == 0) {
        cabecaAtiva = jogo->cobra.inicio;
    } else {
        cabecaAtiva = jogo->cobra.fim;
    }

    int novaX = cabecaAtiva->cord_x;
    int novaY = cabecaAtiva->cord_y;

    switch (jogo->direcaoAtual) {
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
            return;
    }

    int crescer = verificarFruta(jogo, novaX, novaY);

    if (verificarColisao(jogo, novaX, novaY, crescer)) {
        jogo->gameOver = 1;
        return;
    }

    moverCobra(&jogo->cobra, novaX, novaY, crescer);

    if (crescer == 1) {
        jogo->pontuacao++;
        gerarFruta(jogo);
    }
}



int verificarColisao(Jogo *jogo, int novaX, int novaY, int crescer) {
    if (novaX <= 0 || novaX >= LARGURA - 1 ||
        novaY <= 0 || novaY >= ALTURA - 1) {
        return 1;
    }

    No *cauda;
    if (jogo->cobra.cabeca == 0) {
        cauda = jogo->cobra.fim;
    } else {
        cauda = jogo->cobra.inicio;
    }

    No *atual = jogo->cobra.inicio;

    while (atual != NULL) {
        if (atual->cord_x == novaX && atual->cord_y == novaY) {
            if (crescer == 1 || atual != cauda) {
                return 1;
            }
        }

        atual = atual->prox;
    }

    return 0;
}


void inicializarJogo(Jogo *jogo) {

    inicializarCobra(&jogo->cobra);

    inserirSegmento(&jogo->cobra, 15, 10);
    inserirSegmento(&jogo->cobra, 16, 10);
    inserirSegmento(&jogo->cobra, 17, 10);

    jogo->direcaoAtual = ESQUERDA;
    jogo->gameOver = 0;
    jogo->pontuacao = 0;

    inicializarTabuleiro(jogo);

    gerarFruta(jogo);
}

void atualizarDirecao(Jogo *jogo, char tecla) {

    switch (tecla) {

        case 'w':
        case 'W':
            if (jogo->direcaoAtual != BAIXO) {
                jogo->direcaoAtual = CIMA;
            }
            break;

        case 's':
        case 'S':
            if (jogo->direcaoAtual != CIMA) {
                jogo->direcaoAtual = BAIXO;
            }
            break;

        case 'a':
        case 'A':
            if (jogo->direcaoAtual != DIREITA) {
                jogo->direcaoAtual = ESQUERDA;
            }
            break;

        case 'd':
        case 'D':
            if (jogo->direcaoAtual != ESQUERDA) {
                jogo->direcaoAtual = DIREITA;
            }
            break;
    }
}

void lerTeclado(Jogo *jogo) {

    if (_kbhit()) {
        char tecla = _getch();

        atualizarDirecao(jogo, tecla);
    }
}



void executarJogo(Jogo *jogo) {

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo;

    if (GetConsoleMode(console, &modo)) {
    SetConsoleMode(console, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }

    printf("\033[2J");
    printf("\033[H");

    while (jogo->gameOver == 0) {

        lerTeclado(jogo);
        movimentarJogo(jogo);

        if (jogo->gameOver == 1) {
            break;
        }

        printf("\033[H");

        renderizarJogo(jogo);

        printf("\nPontuacao: %d\n", jogo->pontuacao);

        fflush(stdout);

        Sleep(150);
    }

    printf("\033[2J");
    printf("\033[H");

    printf("================================\n");
    printf("           GAME OVER            \n");
    printf("================================\n");
    printf("\n");
    printf("       Pontuacao: %d\n", jogo->pontuacao);
    printf("\n");
    printf("    Pressione ENTER para sair\n");

    int tecla;

    do {
        tecla = _getch();
    } while (tecla != 13);
}
