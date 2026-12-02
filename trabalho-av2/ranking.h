#ifndef RANKING_H
#define RANKING_H

#define MAX_RANKING 5
#define TAM_NOME 50

typedef struct {
    char nome[TAM_NOME];
    int pontos;
} Resultado;

typedef struct {
    Resultado jogadores[MAX_RANKING];
    int quantidade;
} Ranking;

void ranking_carregar(Ranking *ranking, const char *caminho);

void ranking_inserir(Ranking *ranking, const char *nome, int pontos);

void ranking_salvar(const Ranking *ranking, const char *caminho);

void ranking_exibir(const Ranking *ranking);

#endif