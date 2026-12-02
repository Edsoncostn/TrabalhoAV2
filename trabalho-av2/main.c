
#include <GL/freeglut.h>
#include "jogo.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "menu.h"

#define LARGURA 600.0f
#define ALTURA 600.0f
#define RAIO 15.0f

Jogo jogo;



void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    for (int i = 0; i < jogo.cobra.tamanho; i++) { // Desenha cada segmento da cobra

        if (i == 0) {
            glColor3f(0.0f, 0.6f, 0.0f);
        } else if (i%2 == 0){
            glColor3f(0.0f, 0.8f, 0.0f);
        } else {
            glColor3f(0.0f, 0.7f, 0.0f);
        }

        glBegin(GL_QUADS); // Desenha um quadrado para cada segmento da cobra

            glVertex2f(jogo.cobra.x[i] - RAIO, jogo.cobra.y[i] - RAIO);
            glVertex2f(jogo.cobra.x[i] + RAIO, jogo.cobra.y[i] - RAIO);
            glVertex2f(jogo.cobra.x[i] + RAIO, jogo.cobra.y[i] + RAIO);
            glVertex2f(jogo.cobra.x[i] - RAIO, jogo.cobra.y[i] + RAIO);

        glEnd();
    }

    if (jogo.macaBonus) {
        glColor3f(1.0f, 0.8f, 0.0f); // Dourado
    } else {
        glColor3f(1.0f, 0.0f, 0.0f); // Vermelho
    }

    glBegin(GL_QUADS); // Desenha a maçã

        glVertex2f(jogo.macaX - RAIO, jogo.macaY - RAIO);
        glVertex2f(jogo.macaX + RAIO, jogo.macaY - RAIO);
        glVertex2f(jogo.macaX + RAIO, jogo.macaY + RAIO);
        glVertex2f(jogo.macaX - RAIO, jogo.macaY + RAIO);

    glEnd();

    glutSwapBuffers();
}

void teclado(unsigned char tecla, int mouseX, int mouseY){ // Função para lidar com eventos de teclado
 
    

    if (tecla == 27){ // Verifica se a tecla pressionada é ESC
        
        exit(0);
    }

    if(jogo.jogoEncerrado){ // Se o jogo estiver encerrado, não faz nada
        return;

    }

    

    if((tecla == 'p' || tecla == 'P')&& jogo.jogoIniciado){  // Verifica se a tecla pressionada é P ou p e se o jogo foi iniciado
        jogo.jogoPausado = !jogo.jogoPausado;
      
        if(jogo.jogoPausado){
            snprintf(jogo.Texto, sizeof(jogo.Texto), "Jogo Pausado | Score: %02d | Pressione P para continuar", jogo.pontuacao);
            glutSetWindowTitle(jogo.Texto);
        } else{
            snprintf(jogo.Texto, sizeof(jogo.Texto), "Jogo da Cobra | Score: %02d | Pressione P para pausar e ESC para sair", jogo.pontuacao);
            glutSetWindowTitle(jogo.Texto);
        }
    }
}

void gerarMaca(){ // Função para gerar a posição da maçã de forma aleatória

    int ocupada;

    do{

        jogo.macaX = 15.0f + (rand() % 20) * 30.0f; // Gera uma posição aleatória para a maçã dentro da tela, garantindo que esteja alinhada com a grade
        jogo.macaY = 15.0f + (rand() % 20) * 30.0f;

        ocupada = 0; // Inicializa a variável ocupada como 0 (não ocupada)

        for(int i = 0; i < jogo.cobra.tamanho; i++){ // Verifica se a posição gerada para a maçã está ocupada por algum segmento da cobra
            if(jogo.cobra.x[i] == jogo.macaX && jogo.cobra.y[i] == jogo.macaY){
                ocupada = 1;
                break;
            }
        }
    } while(ocupada); // Garante que a maçã não seja gerada em uma posição ocupada pela cobra
}

void iniciarJogo(){
    


    cobra_iniciar(&jogo.cobra); // Inicializa a cobra

    jogo.jogoIniciado = 1; // Indica que o jogo foi iniciado

    jogo.cobra.direcaoX = 1.0f; // Define a direção inicial da cobra para a direita
    jogo.cobra.direcaoY = 0.0f;

    jogo.jogoEncerrado = 0; // Inicializa a variável jogoEncerrado como 0 (jogo não encerrado)
    jogo.jogoPausado = 0; // Inicializa a variável jogoPausado como 0 (jogo não pausado)

    jogo.pontuacao = 0;
    jogo.crescer = 0; // Inicializa a variável crescer como 0 (não crescer)
    jogo.direcaoAlterada = 0; // permite que a direção seja alterada na próxima atualização

    jogo.macaBonus = 0; // Inicializa a variável macaBonus como 0 (maçã não bônus)

    jogo.intervalo = jogo.config.velocidadeInicial; // Inicializa o intervalo de atualização do jogo com a velocidade inicial definida na configuração

    if(jogo.dificuldade == 1){

        jogo.intervalo += 40; // Dificuldade fácil: aumenta o intervalo de atualização do jogo, tornando-o mais lento


    }else if(jogo.dificuldade == 3){

        jogo.intervalo -= 40; // Dificuldade difícil: diminui o intervalo de atualização do jogo, tornando-o mais rápido

        if(jogo.intervalo < 50){ // Garante que o intervalo não seja menor que 50, para evitar que o jogo fique muito rápido
            jogo.intervalo = 50;
        }
    }

    jogo.macasComidas = 0; // Inicializa o contador de maçãs comidas como 0

}

void mouse(int botao, int estado, int mouseX, int mouseY){ // Função para lidar com eventos do mouse

    if(botao == GLUT_LEFT_BUTTON && estado == GLUT_DOWN && jogo.jogoEncerrado){ // Verifica se o botão pressionado é o esquerdo do mouse, se o estado é pressionado e se o jogo está encerrado

        iniciarJogo(); // Reinicia o jogo
        gerarMaca(); // Gera uma nova posição para a maçã

        snprintf(jogo.Texto, sizeof(jogo.Texto), "Jogo da Cobra | Score: %02d |ESC para sair e P para pausar", jogo.pontuacao);
        glutSetWindowTitle(jogo.Texto);

        glutPostRedisplay();
    }
}

void finalizarJogo(void) {

    if (jogo.jogoEncerrado) {
        return;
    }

    jogo.jogoEncerrado = 1;

    ranking_inserir(&jogo.ranking,
                   jogo.nomeJogador,
                   jogo.pontuacao);

    ranking_salvar(&jogo.ranking, "ranking.txt");

    ranking_exibir(&jogo.ranking);

    snprintf(jogo.Texto, sizeof(jogo.Texto),
             "FIM DE JOGO | Score: %02d | Clique esquerdo para reiniciar",
             jogo.pontuacao);

    glutSetWindowTitle(jogo.Texto);
}



void atualizar(int valor) { // Função para atualizar o jogo a cada intervalo de tempo

    if (jogo.jogoIniciado && !jogo.jogoEncerrado && !jogo.jogoPausado) { 

        cobra_mover(&jogo.cobra, jogo.crescer);
        jogo.crescer = 0;
        jogo.direcaoAlterada = 0; // Reseta a variável direcaoAlterada para permitir que a direção seja alterada novamente

        if (jogo.cobra.tamanho >= MAX_SEGMENTOS) {

            finalizarJogo();

            glutPostRedisplay();
            glutTimerFunc(jogo.intervalo, atualizar, 0);

        return;
    
        }

        for (int i = 1; i < jogo.cobra.tamanho; i++) { // Verifica se a cabeça da cobra colidiu com algum segmento do corpo
            if (jogo.cobra.x[0] == jogo.cobra.x[i] &&
                jogo.cobra.y[0] == jogo.cobra.y[i]) {

                finalizarJogo();
                break;
            }
        }


        if (!jogo.jogoEncerrado && (jogo.cobra.x[0] - RAIO < 0 || jogo.cobra.x[0] + RAIO > LARGURA ||
            jogo.cobra.y[0] - RAIO < 0 || jogo.cobra.y[0] + RAIO > ALTURA)) {

            finalizarJogo();
        }

         if (!jogo.jogoEncerrado && jogo.cobra.x[0] == jogo.macaX && jogo.cobra.y[0] == jogo.macaY){ // Verifica se a cabeça da cobra colidiu com a maçã
            
            
            jogo.crescer = 1;

            if (jogo.macaBonus) { // Verifica se a maçã é bônus e adiciona 25 pontos à pontuação do jogador
                jogo.pontuacao += 25;
            } else {
                jogo.pontuacao += 10;
            }

                jogo.macasComidas++;

            if(jogo.macasComidas % 5 == 0 && jogo.intervalo > 50){ // A cada 5 maçãs comidas, diminui o intervalo de atualização do jogo, tornando-o mais rápido
                jogo.intervalo -= 10;
                if (jogo.intervalo < 50) {
                    jogo.intervalo = 50;
                }
                printf("Intervalo: %d\n", jogo.intervalo);
            }

            gerarMaca(); // Gera uma nova posição para a maçã
            jogo.macaBonus = (jogo.macasComidas % 3 == 0); // A cada 3 maçãs comidas, a próxima maçã será bônus
            snprintf(jogo.Texto, sizeof(jogo.Texto), "Jogo da Cobra | Score: %02d | Pressione P para pausar e ESC para sair", jogo.pontuacao);
            glutSetWindowTitle(jogo.Texto);
        }

    }



    glutPostRedisplay();

    glutTimerFunc(jogo.intervalo, atualizar, 0);
}



void tecladoEspecial(int tecla, int mouseX, int mouseY) { // Função para lidar com eventos de teclado especial

    if(!jogo.jogoIniciado || jogo.jogoEncerrado || jogo.jogoPausado || jogo.direcaoAlterada){ // verifica se o jogo não foi iniciado, se o jogo está encerrado, se o jogo está pausado ou se a direção já foi alterada na mesma atualização
        return;

    }

    else if (tecla == GLUT_KEY_RIGHT && jogo.cobra.direcaoX != -1.0f) { // Verifica se a tecla pressionada é a seta para a direita e se a cobra não está indo para a esquerda
        jogo.cobra.direcaoX = 1.0f; 
        jogo.cobra.direcaoY = 0.0f;
        jogo.direcaoAlterada = 1; // Indica que a direção foi alterada para evitar múltiplas alterações na mesma atualização
    }

    else if (tecla == GLUT_KEY_LEFT && jogo.cobra.direcaoX != 1.0f) { // Verifica se a tecla pressionada é a seta para a esquerda e se a cobra não está indo para a direita
        jogo.cobra.direcaoX = -1.0f;
        jogo.cobra.direcaoY = 0.0f;
        jogo.direcaoAlterada = 1;
    }

    else if (tecla == GLUT_KEY_UP && jogo.cobra.direcaoY != -1.0f) { // Verifica se a tecla pressionada é a seta para cima e se a cobra não está indo para baixo
        jogo.cobra.direcaoX = 0.0f; 
        jogo.cobra.direcaoY = 1.0f;
        jogo.direcaoAlterada = 1;
    }

    else if (tecla == GLUT_KEY_DOWN && jogo.cobra.direcaoY != 1.0f) { // Verifica se a tecla pressionada é a seta para baixo e se a cobra não está indo para cima
        jogo.cobra.direcaoX = 0.0f;
        jogo.cobra.direcaoY = -1.0f;
        jogo.direcaoAlterada = 1;
    }



    glutPostRedisplay();
}


void reshape(int novaLargura, int novaAltura) { // Função para lidar com eventos de redimensionamento da janela

    int lado = (novaLargura < novaAltura) ? novaLargura : novaAltura; // Define o lado do viewport como o menor valor entre a largura e a altura da janela

    int posX = (novaLargura - lado) / 2; 
    int posY = (novaAltura - lado) / 2;

    glViewport(posX, posY, lado, lado); // Define o viewport para ser um quadrado centralizado na janela

    glMatrixMode(GL_PROJECTION); 
    glLoadIdentity();

    glOrtho(0, 600, 0, 600, -1, 1);

    glMatrixMode(GL_MODELVIEW);
}




int main(int argc, char **argv) { // Função principal

    jogo.config = carregarConfig("config.txt"); // Carrega a configuração do arquivo config.txt

    printf("Bem-vindo ao Jogo da Cobra!\n");

    solicitarNome(jogo.nomeJogador, sizeof(jogo.nomeJogador)); // Solicita o nome do jogador

    jogo.dificuldade = solicitarDificuldade(); // Solicita a dificuldade do jogo

    ranking_carregar(&jogo.ranking, "ranking.txt"); // Carrega o ranking do arquivo ranking.txt

    iniciarJogo(); // Inicializa o jogo

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); // Define o modo de exibição para usar buffer duplo e cores RGB

    glutInitWindowSize((int)LARGURA, (int)ALTURA); // Define o tamanho inicial da janela

    glutInitWindowPosition(100, 100); // Define a posição inicial da janela

    glutCreateWindow("Jogo da Cobra");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Define a cor de fundo da janela como preto

    // chamada das funções
    glutDisplayFunc(display);
    glutSpecialFunc(tecladoEspecial);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(teclado);
    glutMouseFunc(mouse);

    glutTimerFunc(jogo.intervalo, atualizar, 0); // Define a função de atualização para ser chamada

    srand((unsigned int)time(NULL)); // Inicializa a semente para a geração de números aleatórios

    gerarMaca(); // Gera a posição inicial da maçã

    glutMainLoop(); // Inicia o loop principal do GLUT, que aguarda eventos e chama as funções de callback apropriadas

    return 0;
}
