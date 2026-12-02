#include "config.h"
#include <stdio.h>

Config carregarConfig(const char *caminho){

    Config config = {120}; // Define a velocidade inicial padrão como 120

    FILE *arquivo = fopen(caminho, "r"); // Abre o arquivo de configuração para leitura

    if(arquivo == NULL){ // Verifica se o arquivo foi aberto com sucesso
        printf("Configuração padrão será utilizada.\n");
        return config; // Retorna a configuração padrão caso o arquivo não possa ser aberto
    }


int velocidade;
char extra;

if (fscanf(arquivo, "velocidade_inicial=%d %c", &velocidade, &extra) == 1 && velocidade >= 50 && velocidade <= 500){

    config.velocidadeInicial = velocidade; // Atualiza a velocidade inicial com o valor lido do arquivo
} else {
    printf("Configuração inválida no arquivo. Configuração padrão será utilizada.\n");

} 

fclose(arquivo); // Fecha o arquivo de configuração

return config; // Retorna a configuração carregada

}