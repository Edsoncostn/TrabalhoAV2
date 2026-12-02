#include "ranking.h"
#include <stdio.h>
#include <string.h>

void ranking_inserir(Ranking *ranking, const char *nome, int pontos) {

    if (pontos < 0 || nome == NULL || nome[0] == '\0') {
        return;
    }

    int posicao = 0;

    // Procura a posicao correta, da maior para a menor pontuacao.
    while (posicao < ranking->quantidade &&
           pontos <= ranking->jogadores[posicao].pontos) {
        posicao++;
    }

    // Se o ranking estiver cheio e o resultado for inferior, ignora.
    if (posicao >= MAX_RANKING) {
        return;
    }

    // Aumenta a quantidade ate o limite de cinco jogadores.
    if (ranking->quantidade < MAX_RANKING) {
        ranking->quantidade++;
    }

    // Desloca os resultados inferiores uma posicao para baixo.
    for (int i = ranking->quantidade - 1; i > posicao; i--) {
        ranking->jogadores[i] = ranking->jogadores[i - 1];
    }

    // Insere o novo resultado.
    snprintf(ranking->jogadores[posicao].nome, TAM_NOME,
             "%s", nome);

    ranking->jogadores[posicao].pontos = pontos;
}

void ranking_carregar(Ranking *ranking, const char *caminho) {

    ranking->quantidade = 0;

    FILE *arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        printf("Ranking nao encontrado. Iniciando vazio.\n");
        return;
    }

    char linha[256];
    char nome[TAM_NOME];
    int pontos;

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        if (sscanf(linha, "%d;%49[^\n]", &pontos, nome) == 2) {
            ranking_inserir(ranking, nome, pontos);
        }
    }

    fclose(arquivo);
}

void ranking_salvar(const Ranking *ranking, const char *caminho) {

    FILE *arquivo = fopen(caminho, "w");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de ranking.\n");
        return;
    }

    for (int i = 0; i < ranking->quantidade; i++) {

        fprintf(arquivo, "%d;%s\n",
                ranking->jogadores[i].pontos,
                ranking->jogadores[i].nome);
    }

    if (fclose(arquivo) != 0) {
        printf("Erro ao fechar o arquivo de ranking.\n");
    }
}

void ranking_exibir(const Ranking *ranking) {

    printf("\n===== TOP 5 JOGADORES =====\n");

    if (ranking->quantidade == 0) {
        printf("Nenhum resultado registrado.\n");
        return;
    }

    for (int i = 0; i < ranking->quantidade; i++) {

        printf("%d. %s - %d pontos\n",
               i + 1,
               ranking->jogadores[i].nome,
               ranking->jogadores[i].pontos);
    }
}

