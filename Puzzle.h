#ifndef PUZZLE_H
#define PUZZLE_H

#include <stdio.h>  
#include <stdlib.h> 
#include <string.h> 
#include <ctype.h> 

//Struct que representa o estado atual do tabuleiro
typedef struct {
    int linhas, colunas; 
    char **matriz; //Ponteiro de ponteiro, cria a matriz
} Jogo;

//Struct que guarda o histórico de jogadas
typedef struct {
    Jogo *estados; //Vetor de estados (tabuleiros passados)
    int tamanho;   //Quantidade de estados salvos até o momento ("tamanho do jogo"), também serve de índice para voltar para tabuleiros passados
    int capacidade;//Capacidade total atual (pode crescer com realloc)
} Historico;

//Inicializa um histórico novo (retorna ponteiro)
Historico* inicializarHistorico(void);

//Libera memória do histórico
void liberarHistorico(Historico *hist);

//Libera uma matriz de jogo
void liberarMatriz(char **matriz, int linhas);

//Copia uma matriz
char **copiarMatriz(char **orig, int linhas, int colunas);

//Salva o estado atual do jogo no histórico
void salvarEstado(Historico *hist, Jogo jogo);

//Desfaz a última jogada
void desfazer(Historico *hist, Jogo *jogo);

//Carrega o jogo a partir de um ficheiro
void carregarJogo(Jogo *jogo, const char *ficheiro, Historico *hist);

//Grava o jogo atual num ficheiro
void gravarJogo(Jogo *jogo, const char *ficheiro);

//Exibe o tabuleiro no terminal
void exibir(Jogo *jogo);

//Converte uma coordenada (ex: "a2") para linha e coluna
int converterCoordenada(const char *coord, int *linha, int *coluna);

//Pinta uma célula de branco ou riscada
void pintar(Jogo *jogo, const char *coord, char tipo, Historico *hist);

//Verifica restrições de unicidade nas linhas e colunas
void verificarRepeticoesBrancas(Jogo *jogo, int *violacoes, int *avisoRB);

//Verifica restrições de vizinhança riscada
void verificarVizinhancaRiscada(Jogo *jogo, int *violacoes, int *avisoVR);

//Funcao responsável pela mecânica de resolver jogo (Tentativa e erro)
int inferenciasSimples(Jogo *jogo, Historico *hist);

//Comando para resolver o jogo
void comando_R(Jogo *jogo, Historico *hist);

//Função geral que verifica todas restrições
void verRestricoes(Jogo *jogo, int *violacoes, int *avisoRB, int *avisoVR, int *avisoVO);

//Função principal de interpretação de comandos
void interpretador(Jogo *jogo, Historico *hist);

//Busca para verificar ortogonalidade de casas brancas
void busca(Jogo *jogo, int **visitado, int i, int j);

//Verifica se todas as casas brancas estão ortogonalmente conectadas
void verificarOrtogonalidade(Jogo *jogo, int *violacoes, int *avisoVO);

//Funcao responsável por resetar as variaveis de violacoes
void resetarAvisos(int *violacoes, int *avisoRB, int *avisoVR, int *avisoVO);

//Uma funcao responsável por pintar de branco todas aquelas que estiverem ortogonais (Comando a)
void comando_a(Jogo *jogo);

//Mostra ajuda (lista de comandos COMPLETA)
void ajuda(void);

#endif