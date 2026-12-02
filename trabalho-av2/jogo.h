#ifndef JOGO_H
#define JOGO_H

#include "cobra.h"
#include "config.h"
#include "ranking.h"

typedef struct {
    Cobra cobra; // inclui a estrutura criada em cobra.h
    Config config; // inclui a estrutura de configuração
    Ranking ranking; // inclui a estrutura de ranking

    char nomeJogador[50]; // nome do jogador
    int dificuldade; // dificuldade do jogo

    float macaX; // coordenada X da maçã
    float macaY;  // coordenada Y da maçã

    int macaBonus; // indica se a maçã é bônus ou não

    int pontuacao;  // Pontuação do jogador
    int crescer; // define se deve ou não crescer
    int jogoIniciado; // Indica se o jogo foi iniciado
    int jogoEncerrado; // Indica se o jogo foi encerrado
    int jogoPausado;  // Indica se o jogo está pausado
    int direcaoAlterada;// Indica se a direção da cobra foi alterada na mesma atualização para evitar múltiplas alterações

    int intervalo; // Intervalo de tempo usado para controlar a velocidade progressiva do jogo
    int macasComidas; // Contador de maçãs comidas, usado para aumentar a velocidade do jogo a cada 5 maçãs comidas

    char Texto[100];
} Jogo;

#endif