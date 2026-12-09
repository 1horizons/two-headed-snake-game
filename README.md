# 🐍 Jogo da Cobrinha — Estruturas de Dados

Projeto academico desenvolvido em **linguagem C** para a disciplina de Estrutura de Dados

O objetivo é implementar um jogo da cobrinha utilizando uma **lista duplamente encadeada** para representar o corpo da cobra.

## 📌 Sobre o projeto

O jogo possui duas extremidades que podem assumir o papel de cabeça ativa. A inversão da cabeça da cobra ocorre por meio da coleta de uma fruta especial.

- [x] Estrutura da cobra com lista duplamente encadeada.
- [x] Inserção e liberação dinâmica de segmentos.
- [x] Movimentação da cobra pelas duas extremidades.
- [x] Crescimento da cobra.
- [x] Inversão da cabeça ativa e da direção.
- [ ] Construção e renderização do tabuleiro.
- [ ] Sistema de geração e coleta de frutas.
- [ ] Detecção de colisões.
- [ ] Implementação do loop principal do jogo.

## 🛠️ Ferramentas e linguagem.

- **Linguagem:** C
- **Compilador:** GCC (MinGW)
- **Editor:** Visual Studio Code
- **Versionamento:** Git e GitHub

## 🧠 Estruturas de dados

A principal estrutura utilizada é uma lista duplamente encadeada.

Cada nó representa um segmento da cobra e possui:

- Coordenadas `x` e `y`.
- Ponteiro para o nó anterior (`ant`).
- Ponteiro para o próximo nó (`prox`).

A estrutura `Cobra` mantém ponteiros para o início e o fim da lista, além de uma variável que identifica qual extremidade representa a cabeça ativa reconhecendo por `1` ou `0`
