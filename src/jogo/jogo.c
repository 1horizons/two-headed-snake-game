#include "jogo.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

// TROCA A DIREÇÃO ATUAL PELA DIREÇÃO OPOSTA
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
    // A FRUTA ESPECIAL TROCA A PONTA ATIVA E INVERTE O MOVIMENTO
    inverterCabeca(&jogo->cobra);
    inverterDirecao(jogo);
}

// CRIA O TABULEIRO VAZIO E MARCA SUAS BORDAS COMO PAREDES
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

        // A CABEÇA É MOSTRADA EM MAIÚSCULA PARA DIFERENCIÁ-LA DO CORPO
        if ((jogo->cobra.cabeca == 0 && atual == jogo->cobra.inicio) ||
            (jogo->cobra.cabeca == 1 && atual == jogo->cobra.fim)) {

            jogo->tabuleiroVisivel[atual->cord_y][atual->cord_x] = 'O';

        } else {
            jogo->tabuleiroVisivel[atual->cord_y][atual->cord_x] = 'o';
        }

        atual = atual->prox;
    }
}

// ESCOLHE UMA POSIÇÃO VAZIA PARA A FRUTA COMUM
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

        if (jogo->frutaEspecialAtiva == 1 &&
            jogo->frutaX == jogo->frutaEspecialX &&
            jogo->frutaY == jogo->frutaEspecialY) {
            ocupada = 1;
        }

    } while (ocupada == 1);
}

void desenharFruta(Jogo *jogo){
    jogo->tabuleiroVisivel[jogo->frutaY][jogo->frutaX] = '@';
}

void renderizarJogo(Jogo *jogo) {
    // REDESENHA A TELA A PARTIR DO TABULEIRO E DAS POSIÇÕES ATUAIS
    atualizarTabuleiro(jogo);
    desenharCobra(jogo);
    desenharFruta(jogo);
    desenharFrutaEspecial(jogo);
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

    // IDENTIFICA QUAL PONTA DA LISTA ESTÁ FUNCIONANDO COMO CABEÇA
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

    // VERIFICA O QUE HÁ NA PRÓXIMA POSIÇÃO ANTES DE MOVER A COBRA
    int crescer = verificarFruta(jogo, novaX, novaY);
    int especial = verificarFrutaEspecial(jogo, novaX, novaY);

    if (verificarColisao(jogo, novaX, novaY, crescer)) {
        jogo->gameOver = 1;
        return;
    }

    moverCobra(&jogo->cobra, novaX, novaY, crescer);

    // AO COMER A FRUTA COMUM, AUMENTA A PONTUAÇÃO E GERA OUTRA
    if (crescer == 1) {
        jogo->pontuacao++;
        gerarFruta(jogo);
    }

    if (especial == 1) {
        // A FRUTA ESPECIAL É CONSUMIDA E INVERTE A CABEÇA E A DIREÇÃO
        jogo->frutaEspecialAtiva = 0;
        comerFrutaEspecial(jogo);
    }
}




int verificarColisao(Jogo *jogo, int novaX, int novaY, int crescer) {
    // A BORDA DO TABULEIRO É TRATADA COMO UMA COLISÃO
    if (novaX <= 0 || novaX >= LARGURA - 1 ||
        novaY <= 0 || novaY >= ALTURA - 1) {
        return 1;
    }

    // A CAUDA PODE SER OCUPADA NO MESMO TURNO SE NÃO HOUVER CRESCIMENTO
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

    // MONTA A COBRA INICIAL E DEFINE OS VALORES INICIAIS DA PARTIDA
    inicializarCobra(&jogo->cobra);

    inserirSegmento(&jogo->cobra, 15, 10);
    inserirSegmento(&jogo->cobra, 16, 10);
    inserirSegmento(&jogo->cobra, 17, 10);

    jogo->direcaoAtual = ESQUERDA;
    jogo->gameOver = 0;
    jogo->pontuacao = 0;
    jogo->frutaEspecialAtiva = 0;

    inicializarTabuleiro(jogo);

    gerarFruta(jogo);
    gerarFrutaEspecial(jogo);
}

void atualizarDirecao(Jogo *jogo, char tecla) {

    // IGNORA MOVIMENTOS QUE FARIAM A COBRA VOLTAR DIRETAMENTE SOBRE SI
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

    // LÊ UMA TECLA SOMENTE QUANDO HÁ UMA ENTRADA DISPONÍVEL
    if (_kbhit()) {
        char tecla = _getch();

        atualizarDirecao(jogo, tecla);
    }
}



void executarJogo(Jogo *jogo) {

    // HABILITA O USO DE SEQUÊNCIAS ANSI PARA LIMPAR E POSICIONAR O CURSOR
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo;

    if (GetConsoleMode(console, &modo)) {
    SetConsoleMode(console, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }

    printf("\033[2J");
    printf("\033[H");

    // REPETE LEITURA, MOVIMENTO E DESENHO ATÉ A PARTIDA TERMINAR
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

    // MOSTRA O RESULTADO E ESPERA ENTER PARA ENCERRAR
    printf("\033[2J");
    printf("\033[H");

    printf("+--------------------------------------------------+\n");
    printf("|                     GAME OVER                    |\n");
    printf("|                                                  |\n");
    printf("|                  .------------.                  |\n");
    printf("|                  |  x      x  |                  |\n");
    printf("|                  |     ____   |                  |\n");
    printf("|                  '------------'                  |\n");
    printf("|                                                  |\n");
    printf("|                 PONTUACAO: %-3d                   |\n", jogo->pontuacao);
    printf("|                                                  |\n");
    printf("|             PRESSIONE ENTER PARA SAIR            |\n");
    printf("+--------------------------------------------------+\n");

    int tecla;

    do {
        tecla = _getch();
    } while (tecla != 13);
}

void gerarFrutaEspecial(Jogo *jogo) {
    // GERA A FRUTA ESPECIAL EM UMA POSIÇÃO LIVRE E DIFERENTE DA FRUTA COMUM
    int ocupada;
    No *atual;

    do {
        ocupada = 0;

        jogo->frutaEspecialX = 1 + rand() % (LARGURA - 2);
        jogo->frutaEspecialY = 1 + rand() % (ALTURA - 2);

        atual = jogo->cobra.inicio;

        while (atual != NULL) {
            if (atual->cord_x == jogo->frutaEspecialX &&
                atual->cord_y == jogo->frutaEspecialY) {
                ocupada = 1;
                break;
            }

            atual = atual->prox;
        }

        if (jogo->frutaEspecialX == jogo->frutaX &&
            jogo->frutaEspecialY == jogo->frutaY) {
            ocupada = 1;
        }

    } while (ocupada == 1);

    jogo->frutaEspecialAtiva = 1;
}

void desenharFrutaEspecial(Jogo *jogo) {
    if (jogo->frutaEspecialAtiva == 1) {
        jogo->tabuleiroVisivel[jogo->frutaEspecialY][jogo->frutaEspecialX] = '$';
    }
}

int verificarFrutaEspecial(Jogo *jogo, int novaX, int novaY) {
    if (jogo->frutaEspecialAtiva == 1 &&
        novaX == jogo->frutaEspecialX &&
        novaY == jogo->frutaEspecialY) {
        return 1;
    }

    return 0;
}