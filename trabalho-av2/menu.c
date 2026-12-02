#include "menu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Le uma linha e impede entradas maiores que o vetor.
static int lerLinha(char *destino, int capacidade) {

    if (fgets(destino, capacidade, stdin) == NULL) {
        printf("Erro ao ler a entrada.\n");
        exit(EXIT_FAILURE);
    }

    int tamanho = (int)strlen(destino);

    if (tamanho > 0 && destino[tamanho - 1] == '\n') {
        destino[tamanho - 1] = '\0';
        return 1;
    }

    if (feof(stdin)) {
        return 1;
    }

    // Descarta os caracteres excedentes.
    int caractere;

    while ((caractere = getchar()) != '\n' &&
           caractere != EOF) {
    }

    return 0;
}

// Solicita e valida o nome do jogador.
void solicitarNome(char *nome, int capacidade) {

    char entrada[128];

    while (1) {

        printf("Digite seu nome: ");

        if (!lerLinha(entrada, sizeof(entrada))) {
            printf("Nome muito longo.\n");
            continue;
        }

        int tamanho = (int)strlen(entrada);
        int apenasEspacos = 1;

        for (int i = 0; i < tamanho; i++) {
            if (!isspace((unsigned char)entrada[i])) {
                apenasEspacos = 0;
                break;
            }
        }

        if (tamanho == 0 ||
            tamanho >= capacidade ||
            apenasEspacos) {

            printf("Nome invalido. Tente novamente.\n");
            continue;
        }

        strcpy(nome, entrada);
        break;
    }
}

// Solicita e valida a dificuldade.
int solicitarDificuldade(void) {

    char entrada[128];

    while (1) {

        printf("\n=== DIFICULDADE ===\n");
        printf("1 - Facil\n");
        printf("2 - Normal\n");
        printf("3 - Dificil\n");
        printf("Escolha: ");

        if (!lerLinha(entrada, sizeof(entrada))) {
            printf("Entrada muito longa.\n");
            continue;
        }

        char *fim;
        long escolha = strtol(entrada, &fim, 10);

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (fim == entrada ||
            *fim != '\0' ||
            escolha < 1 ||
            escolha > 3) {

            printf("Dificuldade invalida!\n");
            continue;
        }

        return (int)escolha;
    }
}