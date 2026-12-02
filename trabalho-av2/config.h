#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int velocidadeInicial;
}Config;

Config carregarConfig(const char *caminho);

#endif