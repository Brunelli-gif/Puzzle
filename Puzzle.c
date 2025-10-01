#include "Puzzle.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

Historico* inicializarHistorico(void) { //Basicamente a funcao precisa ser do tipo histórico, pois vai criar um ponteiro para o main. Historico != Historico*, o segundo vai modificar o struct
    Historico *hist = malloc (sizeof(Historico)); //É inciado o ponteiro hist para termos o historico
    if (hist == NULL) {
        printf("erro, não tem mais memória!!1");
        exit(1);
    }
    hist->capacidade = 10;
    hist->tamanho = 0;
    hist->estados = malloc(hist->capacidade * sizeof(Jogo));
    if (hist->estados == NULL){
        printf("Erro, não tem mais memória!!11");
        exit(1);
    }
    return hist;
}

void ajuda(void) {
    printf("\n=== Comandos Disponíveis ===\n");
    printf("l <ficheiro>     - Ler jogo de um ficheiro\n");
    printf("g <ficheiro>     - Gravar estado do jogo em ficheiro\n");
    printf("b <coordenada>   - Pintar coordenada como branca (ex: b a2)\n");
    printf("r <coordenada>   - Pintar coordenada como riscada (ex: r b1)\n");
    printf("d                - Desfazer última jogada\n");
    printf("v                - Verificar restrições violadas\n");
    printf("a                - Aplicar inferência simples\n");
    printf("A                - Aplicar inferências até parar\n");
    printf("R                - Resolver automaticamente\n");
    printf("ajuda            - Mostrar esta ajuda\n");
    printf("s                - Sair do jogo\n");
    printf("============================\n");
}

void liberarMatriz(char **matriz, int linhas) {
    for (int i = 0; i < linhas; i++) {
        free(matriz[i]);
    }
    free(matriz);
}

char **copiarMatriz(char **orig, int linhas, int colunas) {
    char **nova = malloc(linhas * sizeof(char *));
    for (int i = 0; i < linhas; i++) {
        nova[i] = malloc(colunas * sizeof(char));
        memcpy(nova[i], orig[i], colunas);
    }
    return nova;
}

void salvarEstado(Historico *hist, Jogo jogo) {
    if (hist->tamanho == hist->capacidade) {
        hist->capacidade *= 2;
        hist->estados = realloc(hist->estados, hist->capacidade * sizeof(Jogo));
    }

    Jogo novo;
    novo.linhas = jogo.linhas;
    novo.colunas = jogo.colunas;
    novo.matriz = copiarMatriz(jogo.matriz, jogo.linhas, jogo.colunas);

    hist->estados[hist->tamanho++] = novo;
}

void desfazer(Historico *hist, Jogo *jogo) {
    if (hist->tamanho <= 1) {
        printf("Nada para desfazer!\n");
        return;
    }

    liberarMatriz(jogo->matriz, jogo->linhas);
    hist->tamanho--; //decrementamos o indice para voltar para o tabuleiro passado
    *jogo = hist->estados[hist->tamanho]; //voltamos para o tabuleiro passsado, (linhas, colunas, ponteiro da matriz)
    jogo->matriz = copiarMatriz(hist->estados[hist->tamanho].matriz, jogo->linhas, jogo->colunas);
    printf("Desfeito!\n");
}

void carregarJogo(Jogo *jogo, const char *ficheiro, Historico *hist) {
    FILE *f = fopen(ficheiro, "r");
    if (!f) {
        printf("Erro ao abrir ficheiro '%s'\n", ficheiro);
        return;
    }

    fscanf(f, "%d %d", &jogo->linhas, &jogo->colunas);
    jogo->matriz = malloc(jogo->linhas * sizeof(char *));
    for (int i = 0; i < jogo->linhas; i++) {
        jogo->matriz[i] = malloc(jogo->colunas * sizeof(char));
        for (int j = 0; j < jogo->colunas; j++) {
            fscanf(f, " %c", &jogo->matriz[i][j]);
        }
    }

    fclose(f);
    salvarEstado(hist, *jogo);
    printf("Jogo carregado com sucesso!\n");
}

void gravarJogo(Jogo *jogo, const char *ficheiro) {
    FILE *f = fopen(ficheiro, "w");
    if (!f) {
        printf("Erro ao gravar no ficheiro '%s'\n", ficheiro);
        return;
    }

    fprintf(f, "%d %d\n", jogo->linhas, jogo->colunas);
    for (int i = 0; i < jogo->linhas; i++) {
        for (int j = 0; j < jogo->colunas; j++) {
            fprintf(f, "%c ", jogo->matriz[i][j]);
        }
        fprintf(f, "\n");
    }

    fclose(f);
    printf("Jogo gravado com sucesso!\n");
}

void exibir(Jogo *jogo) {
    for (int i = 0; i < jogo->linhas; i++) {
        for (int j = 0; j < jogo->colunas; j++) {
            printf("%c ", jogo->matriz[i][j]);
        }
        printf("\n");
    }
}

int converterCoordenada(const char *coord, int *linha, int *coluna) {
    if (strlen(coord) < 2) return 0;
    *coluna = tolower(coord[0]) - 'a'; //pega o primeiro elemento da string e diminui pelo valor ASCII de 'a'
    *linha = atoi(coord + 1) - 1; //pega o segundo elemento da string (linha: coord+1), transforma em inteiro, e subtraimos por 1 pois começa em 0
    return 1;
}

void pintar(Jogo *jogo, const char *coord, char tipo, Historico *hist) { //parâmetros: um tabuleiro, coord da célula, tipo de pintura (riscado/branco), histórico de jogadas
    int linha, coluna;
    if (!converterCoordenada(coord, &linha, &coluna)) { //se não estiver na sintaxe do jogo.
        printf("Coordenada inválida!\n");
        return;
    }

    if (linha < 0 || linha >= jogo->linhas || coluna < 0 || coluna >= jogo->colunas) { //número errado de linhas ou colunas, fora do alcance
        printf("Fora dos limites!\n");
        return;
    }

    salvarEstado(hist, *jogo); //Salva o estado anterior para voltar as jogadas!!
    if (tipo == 'b') { //se for o comando b (pintar em branco)
        jogo->matriz[linha][coluna] = toupper(jogo->matriz[linha][coluna]); //Pintou de branco: Letra maiuscula

    } 
    else if (tipo == 'r') { //se não, risca ela
        jogo->matriz[linha][coluna] = '#'; //letra trocada por # (riscada)
    }
    printf("Célula %s atualizada para %s.\n", coord, tipo == 'b' ? "branca" : "riscada");
}

void verificarRepeticoesBrancas(Jogo *jogo, int *violacoes, int *avisoRB){
    *avisoRB = 0;
    int *cont = malloc(256 * sizeof(int)); //vetor que guarda quantas vezes cada caractere aparece: cont[65] -> 'A' aparece x vezes
        if (!cont) {
            printf("Erro de memória!\n");
            exit(1);
        }

    for (int i = 0; i < jogo->linhas; i++){ //verifica repetição nas lINHAS
        memset(cont, 0, 256 * sizeof(int)); //Inicializa tudo com zero
        for (int j = 0; j < jogo->colunas; j++){
            char c = jogo->matriz[i][j]; //valor arbitrário escolhido no momento
            if (isupper((unsigned char) c) && ++cont[(unsigned char)c] > 1){  //Ex: cont[66]:B vai ser 1, se aparecer outro B, vai para 2 e sobe o indice da violacao
            (*violacoes)++;
            (*avisoRB)++;
            }
        }
    }
    for (int j = 0; j < jogo->colunas; j++){ //verifica repetição nas COLUNAS
        memset(cont, 0, 256*sizeof(int)); //memset faz preencher uma regiao da memoria!! ptr para a memoria, valor, numero de bytes
        for (int i = 0; i < jogo->linhas; i++){
            char c = jogo->matriz[i][j];
            if (isupper((unsigned char) c) && ++cont[(unsigned char) c] > 1){
            (*violacoes)++;
            (*avisoRB)++;
            }
        }
    }
    free(cont);
}

void verificarVizinhancaRiscada(Jogo *jogo, int *violacoes, int *avisoVR){
    *avisoVR = 0;
    for (int i = 0; i < jogo->linhas; i++){
        for (int j = 0; j < jogo->colunas; j++){
            if (jogo->matriz[i][j] == '#'){
                if (i > 0 && !isupper(jogo->matriz[i-1][j])){ //verifica a célula anterior (linha)
                    (*violacoes)++;
                    (*avisoVR)++;
                }
                if (i < jogo->linhas - 1 && !isupper(jogo->matriz[i+1][j])){ //verifica a célula posterior (linha)
                    (*violacoes)++;
                    (*avisoVR)++;
                }
                if (j > 0 && !isupper(jogo->matriz[i][j-1])){ //verifica a célula inferior
                    (*violacoes)++;
                    (*avisoVR)++;
                }
                if (j < jogo->colunas - 1 && !isupper(jogo->matriz[i][j+1])){ //verifica a célula superior
                    (*violacoes)++;
                    (*avisoVR)++;
                }
            }
        }
    }
}

void verRestricoes(Jogo *jogo, int *violacoes, int *avisoRB, int *avisoVR, int *avisoVO){

    if (*violacoes == 0){
        printf ("Nenhuma restrição violada\n");
        return;
    }
    if (*violacoes > 0 && *avisoRB)
        printf("Você tem 'letras brancas' adjacentes.\n");
    if (*violacoes > 0 && *avisoVR)
        printf ("Você tem 'letras riscadas' adjacentes a uma célula branca.\n");
    if (*violacoes > 0 && *avisoVO)
        printf ("Você tem um problema de célula branca isolada (problema de ortogonalização)\n");
    if (*violacoes > 0)
        printf ("Você tem %d violações! Desfaça a jogada!\n", *violacoes);
}

void busca(Jogo *jogo, int **visitado, int i, int j) { //recebe o tabuleiro atual, uma matriz para marcar quais casas foram visitdas, e qual a pos atual
    if (i < 0 || i >= jogo->linhas || j < 0 || j >= jogo->colunas) return; //para não sair do tabuleiro
    if (visitado[i][j]) return; //nao visitar a mesma celula duas vezes
    if (jogo->matriz[i][j] != '_') return; //se a celula nao for BRANCA, para

    visitado[i][j] = 1; //posicao atual foi marcada como visitada

    busca(jogo, visitado, i+1, j); //pos da linha seguinte
    busca(jogo, visitado, i-1, j); //pos da linha acima
    busca(jogo, visitado, i, j+1); //pos da coluna seguinte
    busca(jogo, visitado, i, j-1); //pos da coluna anterior
}

void verificarOrtogonalidade(Jogo *jogo, int *violacoes, int *avisoVO) {
    *avisoVO = 0;
    int **visitado = malloc(jogo->linhas * sizeof(int *)); //aloca o vetor de ponteiros, AKA matriz, que cada vetor vai apontar para as linhas
    for (int i = 0; i < jogo->linhas; i++){
        visitado[i] = calloc(jogo->colunas, sizeof(int));  //para cada linha crie um para coluna. Calloc garante que o valor vai estar "limpo", sem lixo na memória
    }
    int linha_inicio = -1, coluna_inicio = -1; //Aqui ele vai pesquisar as linhas e colunas brancas
    for (int i = 0; i < jogo->linhas; i++) {
        for (int j = 0; j < jogo->colunas; j++) {
            if (jogo->matriz[i][j] == '_') {
                linha_inicio = i;
                coluna_inicio = j;
                break;
            }
        }
        if (linha_inicio != -1) break;
    }

    if (linha_inicio == -1) { //tabuleiro válido
        return;
    }

    busca(jogo, visitado, linha_inicio, coluna_inicio);

    for (int i = 0; i < jogo->linhas; i++) {
        for (int j = 0; j < jogo->colunas; j++) {
            if (jogo->matriz[i][j] == '_' && !visitado[i][j]) {
                (*avisoVO)++;
                (*violacoes)++;
            }
        }
    }

    for (int i = 0; i < jogo->linhas; i++) free(visitado[i]);
    free(visitado);
}

int inferenciasSimples(Jogo *jogo, Historico *hist) {
    int mudou = 0;
    for (int i = 0; i < jogo->linhas; i++) {
        for (int j = 0; j < jogo->colunas; j++) {
            char caractere = jogo->matriz[i][j];

            if (islower((unsigned char)caractere)) {
                int violacoesBranco = 0, avisoRB1 = 0, avisoVR1 = 0, avisoVO1 = 0;
                int violacoesRiscada = 0, avisoRB2 = 0, avisoVR2 = 0, avisoVO2 = 0;

                jogo->matriz[i][j] = toupper(caractere); // testa pintando de branco
                verificarRepeticoesBrancas(jogo, &violacoesBranco, &avisoRB1);
                verificarVizinhancaRiscada(jogo, &violacoesRiscada, &avisoVR1);
                verificarOrtogonalidade(jogo, &violacoesBranco, &avisoVO1);

                jogo->matriz[i][j] = '#'; //testa riscando
                verificarRepeticoesBrancas(jogo, &violacoesBranco, &avisoRB2);
                verificarVizinhancaRiscada(jogo, &violacoesRiscada, &avisoVR2);
                verificarOrtogonalidade(jogo, &violacoesBranco, &avisoVO2);

                if (violacoesBranco == 0) {
                    jogo->matriz[i][j] = toupper(caractere);
                    salvarEstado(hist, *jogo);
                    mudou = 1;

                } else if (violacoesRiscada == 0) {
                    jogo->matriz[i][j] = '#';
                    salvarEstado(hist, *jogo);
                    mudou = 1;

                }
                else {
                    jogo->matriz[i][j] = caractere; // volta ao original
                }
            }
        }
    }
    return mudou;
}

void comando_R(Jogo *jogo, Historico *hist) {
    int mudou;

    char **matrizCopia = malloc(jogo->linhas * sizeof(char *));
    for (int i = 0; i < jogo->linhas; i++) {
        matrizCopia[i] = malloc(jogo->colunas * sizeof(char));
    }

    do {
        mudou = 0;

        for (int i = 0; i < jogo->linhas; i++) {
            memcpy(matrizCopia[i], jogo->matriz[i], jogo->colunas);
        }

        
        mudou = inferenciasSimples(jogo, hist); // Aplica inferência simples

        // Verifica se algo mudou comparado ao estado anterior
        if (!mudou) {
            for (int i = 0; i < jogo->linhas; i++) {
                for (int j = 0; j < jogo->colunas; j++) {
                    if (jogo->matriz[i][j] != matrizCopia[i][j]) {
                        mudou = 1;
                        break;
                    }
                }
                if (mudou) break;
            }
        }

        // Se nada mudou, aplica correção riscando as casas
        if (!mudou) {
            for (int i = 0; i < jogo->linhas; i++) {
                for (int j = 0; j < jogo->colunas; j++) {
                    if (islower((unsigned char)jogo->matriz[i][j])) {
                        salvarEstado(hist, *jogo);
                        jogo->matriz[i][j] = '#';
                        mudou = 1;
                    }
                }
            }
        }

    } while (mudou);

    for (int i = 0; i < jogo->linhas; i++) free(matrizCopia[i]);
    free(matrizCopia);

    printf("Comando_R finalizado\n");
}

void resetarAvisos(int *violacoes, int *avisoRB, int *avisoVR, int *avisoVO){
    *violacoes = 0;
    *avisoRB = 0;
    *avisoVR = 0;
    *avisoVO = 0;
}

void comando_a(Jogo *jogo){
    for (int i = 0; i < jogo->linhas; i++) {
        for (int j = 0; j < jogo->colunas; j++) {
            if (jogo->matriz[i][j] == '#') {
                //CIMA
                if (i > 0 && islower(jogo->matriz[i-1][j])) {
                    jogo->matriz[i-1][j] = toupper(jogo->matriz[i-1][j]);
                }
                //BAIXO
                if (i < jogo->linhas - 1 && islower(jogo->matriz[i+1][j])) {
                    jogo->matriz[i+1][j] = toupper(jogo->matriz[i+1][j]);
                }
                //ESQUERDA
                if (j > 0 && islower(jogo->matriz[i][j-1])) {
                    jogo->matriz[i][j-1] = toupper(jogo->matriz[i][j-1]);
                }
                //DIREITA
                if (j < jogo->colunas - 1 && islower(jogo->matriz[i][j+1])) {
                    jogo->matriz[i][j+1] = toupper(jogo->matriz[i][j+1]);
                }
            }
        }
    }
}


void interpretador(Jogo *jogo, Historico *hist) {
    int violacoes = 0;
    char linha[128];
    int avisoRB = 0, avisoVR = 0, avisoVO =0;
    ajuda();
    while (1) {
        printf("\n> ");
        if (!fgets(linha, sizeof(linha), stdin)) break;
        linha[strcspn(linha, "\n")] = 0; //remove o enter (\n) no final da linha lida!

        if (strncmp(linha, "l ", 2) == 0) { //Compara a string recebida e o caractere que é do comando
            carregarJogo(jogo, linha + 2, hist); //+2 pois pula os primeiros caracteres
        } else if (strncmp(linha, "g ", 2) == 0) {
            gravarJogo(jogo, linha + 2);
        } else if (strncmp(linha, "b ", 2) == 0) {
            pintar(jogo, linha + 2, 'b', hist);
        } else if (strncmp(linha, "r ", 2) == 0) {
            pintar(jogo, linha + 2, 'r', hist);
        } else if (strcmp(linha, "d") == 0) {
            desfazer(hist, jogo);
        } else if (strcmp(linha, "s") == 0) {
            printf("Saindo...\n");
            break;
        } else if (strcmp(linha, "ajuda") == 0) {
            ajuda();
        } else if (strcmp(linha, "v") == 0) {
            resetarAvisos(&violacoes, &avisoRB, &avisoVR, &avisoVO);

            verificarRepeticoesBrancas(jogo, &violacoes, &avisoRB);
            verificarVizinhancaRiscada(jogo, &violacoes, &avisoVR);
            verificarOrtogonalidade(jogo, &violacoes, &avisoVO);

            verRestricoes(jogo, &violacoes, &avisoRB, &avisoVR, &avisoVO);//Jogo *jogo, int *violacoes, int *avisoRB, int *avisoVR, int *avisoVO
        } else if(strcmp(linha, "R") == 0){
                comando_R(jogo, hist);
        } else if (strcmp(linha, "a") == 0) {
                salvarEstado(hist, *jogo);
                    comando_a(jogo);
        } else if (strcmp(linha, "A") == 0) {
            printf("Modo automático ainda será implementado (comando %s).\n", linha);
        } else {
            printf("Comando inválido. Digite 'ajuda'.\n");
        }
        exibir(jogo);
    }
}

void liberarHistorico(Historico *hist) {
    for (int i = 0; i < hist->tamanho; i++) {
        liberarMatriz(hist->estados[i].matriz, hist->estados[i].linhas);
    }
    free(hist->estados);
}