# Trabalho AV2 — Jogo da Cobra (Snake)

## Identificação

- **Aluno:** Edson Costa das Neves
- **Matrícula:** 202503673004
- **Curso:** Engenharia de Computação
- **Linguagem:** C (C99)
- **Biblioteca gráfica:** FreeGLUT / OpenGL

## Personalização

- **A = 0, B = 0, C = 4**
- **Grade:** 20 × 20 células (400 posições)
- **Janela:** 600 × 600 pixels
- **Passo:** 30 pixels
- **Cobra:** verde, com 3 segmentos no início
- **Velocidade inicial:** 120 ms, ajustável em `config.txt`
- **Comida normal:** 10 pontos

## Funcionalidades

- Menu no console para informar nome do jogador e dificuldade, com validação.
- Três dificuldades: fácil (mais lenta), normal e difícil (mais rápida).
- Jogo com movimentação por setas, crescimento, pontuação e colisão com paredes/corpo.
- Pausa e reinício após a derrota.
- **Ranking Top 5**: carregamento, classificação, salvamento em `ranking.txt` e exibição ao final da partida.
- Leitura de configuração em `config.txt`, com valor padrão quando ausente ou inválido.
- **Extensão B**: aceleração progressiva a cada 5 comidas consumidas e comida bônus dourada de **25 pontos** após cada 3 comidas consumidas (a próxima comida gerada será bônus).

## Estrutura

```text
TrabalhoAV2/
├── README.md
└── trabalho-av2/
    ├── main.c         # Interface e ciclo do jogo
    ├── jogo.h         # Estado da partida
    ├── cobra.c/.h     # Segmentos e movimentação
    ├── menu.c/.h      # Entrada e validação
    ├── config.c/.h    # Configuração e leitura de arquivo
    ├── ranking.c/.h   # Ranking e persistência
    ├── config.txt     # Exemplo de configuração
    └── relatorio_tecnico.pdf  # Relatório da entrega
```

O arquivo `ranking.txt` é criado automaticamente ao terminar uma partida e não precisa existir previamente.

## Requisitos

- Windows com GCC instalado (por exemplo, MSYS2/UCRT64).
- FreeGLUT e bibliotecas OpenGL disponíveis para compilação e execução.

## Como compilar e executar

Abra o terminal na raiz deste repositório:

```powershell
cd trabalho-av2
gcc -std=c99 -Wall -Wextra main.c cobra.c config.c menu.c ranking.c -o Snake.exe -lfreeglut -lopengl32 -lglu32
.\Snake.exe
```

Execute **dentro da pasta `trabalho-av2`** para que os arquivos `config.txt` e `ranking.txt` sejam encontrados no local correto.

## Como jogar

1. No console, informe o nome e selecione dificuldade 1 (fácil), 2 (normal) ou 3 (difícil).
2. Quando a janela gráfica abrir, clique nela para garantir o foco do teclado.
3. Use as **setas** para mudar a direção. Não é permitido inverter imediatamente o sentido da cobra.
4. Coma as comidas para ganhar pontos e crescer. Evite paredes e o corpo da cobra.

**Controles:** `↑ ↓ ← →` mover; `P` pausar/retomar; `ESC` sair; **clique esquerdo** reiniciar após Game Over.

## Arquivos de dados

**`config.txt`** (exemplo):

```text
velocidade_inicial=120
```

**`ranking.txt`** (criado pelo programa; exemplo):

```text
150;Carlos
120;Ana
80;Pedro
```

Cada registro contém `pontos;nome`. São mantidos até cinco resultados, em ordem decrescente.

## Entrega

- Código-fonte e documentação no repositório.
- Relatório técnico em PDF na pasta `trabalho-av2`.
- Tag final do Git: `etapa-final`.

## Uso de IA

O ChatGPT (OpenAI) foi usado como apoio para explicações de C, organização em módulos, revisão de código e documentação. As implementações foram integradas e testadas pelo estudante.
