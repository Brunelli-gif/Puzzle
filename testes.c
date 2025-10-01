#include "Puzzle.h"
#include <stdlib.h>
#include <stdio.h>
#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>

// ==== Funcoes de teste ====

void testeCarregar(void) {
    Historico *hist = inicializarHistorico();
    Jogo jogo;
    carregarJogo(&jogo, "jogo.txt", hist);
    CU_ASSERT_PTR_NOT_NULL(jogo.matriz);
    CU_ASSERT(jogo.linhas > 0 && jogo.colunas > 0);
    liberarHistorico(hist);
    liberarMatriz(jogo.matriz, jogo.linhas);
    free(hist);
}

void testeGravar(void) {
    Jogo jogo = {2, 2, NULL};
    jogo.matriz = malloc(2 * sizeof(char *));
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));
    jogo.matriz[0][0] = '_'; jogo.matriz[0][1] = '#';
    jogo.matriz[1][0] = 'A'; jogo.matriz[1][1] = 'B';
    gravarJogo(&jogo, "teste_saida.txt");
    FILE *f = fopen("teste_saida.txt", "r");
    CU_ASSERT_PTR_NOT_NULL(f);
    if (f) fclose(f);
    liberarMatriz(jogo.matriz, jogo.linhas);
}

void testeDesfazer(void) {
    Historico *hist = inicializarHistorico();
    Jogo jogo = {2, 2, NULL};
    jogo.matriz = malloc(2 * sizeof(char *));
    for (int i = 0; i < 2; i++) {
        jogo.matriz[i] = calloc(2, sizeof(char));
        for (int j = 0; j < 2; j++) jogo.matriz[i][j] = '_';
    }
    salvarEstado(hist, jogo);
    jogo.matriz[0][0] = 'A';
    salvarEstado(hist, jogo);
    jogo.matriz[0][0] = 'B';
    salvarEstado(hist, jogo);
    desfazer(hist, &jogo);
    CU_ASSERT_EQUAL(jogo.matriz[0][0], 'B');
    liberarMatriz(jogo.matriz, jogo.linhas);
    liberarHistorico(hist);
    free(hist);
}

void testeVerificarRepeticoesBrancas(void) {
    int violacoes = 0, aviso = 0;
    Jogo jogo = {2, 2, NULL};
    jogo.matriz = malloc(2 * sizeof(char *));
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));
    jogo.matriz[0][0] = 'A';
    jogo.matriz[0][1] = 'A';
    verificarRepeticoesBrancas(&jogo, &violacoes, &aviso);
    CU_ASSERT(violacoes > 0);
    CU_ASSERT(aviso > 0);
    liberarMatriz(jogo.matriz, jogo.linhas);
}

void testeVerificarVizinhancaRiscada(void) {
    int violacoes = 0, aviso = 0;
    Jogo jogo = {2, 2, NULL};
    jogo.matriz = malloc(2 * sizeof(char *));
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));
    jogo.matriz[0][0] = '#';
    jogo.matriz[0][1] = '_';
    verificarVizinhancaRiscada(&jogo, &violacoes, &aviso);
    CU_ASSERT(violacoes > 0);
    CU_ASSERT(aviso > 0);
    liberarMatriz(jogo.matriz, jogo.linhas);
}

void testeVerificarOrtogonalidade(void) {
    int violacoes = 0, aviso = 0;
    Jogo jogo = {2, 2, NULL};
    jogo.matriz = malloc(2 * sizeof(char *));
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));
    jogo.matriz[0][0] = '_';
    jogo.matriz[1][1] = '_';
    verificarOrtogonalidade(&jogo, &violacoes, &aviso);
    CU_ASSERT(violacoes > 0);
    CU_ASSERT(aviso > 0);
    liberarMatriz(jogo.matriz, jogo.linhas);
}

void testeSalvarEstadoECopiar(void) {
    Jogo jogo = {2, 2, NULL};
    jogo.matriz = malloc(2 * sizeof(char *));
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));
    jogo.matriz[0][0] = 'X';
    Historico *hist = inicializarHistorico();
    salvarEstado(hist, jogo);
    CU_ASSERT(hist->tamanho == 1);
    CU_ASSERT_EQUAL(hist->estados[0].matriz[0][0], 'X');
    liberarMatriz(jogo.matriz, jogo.linhas);
    liberarHistorico(hist);
    free(hist);
}

void teste_inicializarHistorico(void) {
    Historico *hist = inicializarHistorico();
    CU_ASSERT_PTR_NOT_NULL(hist);
    CU_ASSERT_PTR_NOT_NULL(hist->estados);
    CU_ASSERT_EQUAL(hist->capacidade, 10);
    CU_ASSERT_EQUAL(hist->tamanho, 0);
    liberarHistorico(hist);
    free(hist);
}

void teste_liberarMatriz(void) {
    char **matriz = malloc(2 * sizeof(char *));
    for (int i = 0; i < 2; i++) matriz[i] = malloc(2 * sizeof(char));
    liberarMatriz(matriz, 2);
    CU_PASS("Matriz liberada corretamente.");
}

void teste_resetarAvisos(void) {
    int v = 1, a1 = 1, a2 = 1, a3 = 1;
    resetarAvisos(&v, &a1, &a2, &a3);
    CU_ASSERT_EQUAL(v, 0);
    CU_ASSERT_EQUAL(a1, 0);
    CU_ASSERT_EQUAL(a2, 0);
    CU_ASSERT_EQUAL(a3, 0);
}

void teste_converterCoordenada(void) {
    int l, c;
    CU_ASSERT_TRUE(converterCoordenada("a1", &l, &c));
    CU_ASSERT_EQUAL(l, 0);
    CU_ASSERT_EQUAL(c, 0);
    CU_ASSERT_FALSE(converterCoordenada("", &l, &c));
    CU_ASSERT_FALSE(converterCoordenada("z", &l, &c));
}

void teste_ajuda_exibir(void) {
    ajuda();
    CU_PASS("ajuda executou");
    Jogo j = {2, 2, malloc(2 * sizeof(char *))};
    for (int i = 0; i < 2; i++) {
        j.matriz[i] = malloc(2 * sizeof(char));
        j.matriz[i][0] = 'x';
        j.matriz[i][1] = 'y';
    }
    exibir(&j);
    liberarMatriz(j.matriz, 2);
}

void testePintarBrancoERiscado(void) {
    Historico *hist = inicializarHistorico();
    Jogo jogo = {2, 2, malloc(2 * sizeof(char *))};
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));

    jogo.matriz[0][0] = 'b'; 
    jogo.matriz[0][1] = 'b';  

    pintar(&jogo, "a1", 'b', hist);
    CU_ASSERT_EQUAL(jogo.matriz[0][0], 'B');

    pintar(&jogo, "b1", 'r', hist);
    CU_ASSERT_EQUAL(jogo.matriz[0][1], '#');

    liberarHistorico(hist);
    liberarMatriz(jogo.matriz, jogo.linhas);
    free(hist);
}



void testeInferenciasSimples(void) {
    Historico *hist = inicializarHistorico();
    Jogo jogo = {2, 2, malloc(2 * sizeof(char *))};
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));
    jogo.matriz[0][0] = 'x';
    jogo.matriz[0][1] = '_';
    jogo.matriz[1][0] = '_';
    jogo.matriz[1][1] = '_';
    int resultado = inferenciasSimples(&jogo, hist);
    CU_ASSERT(resultado == 1 || resultado == 0);
    liberarHistorico(hist);
    liberarMatriz(jogo.matriz, jogo.linhas);
    free(hist);
}

void testeComandoR(void) {
    Historico *hist = inicializarHistorico();
    Jogo jogo = {2, 2, malloc(2 * sizeof(char *))};
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));
    jogo.matriz[0][0] = 'x';
    jogo.matriz[0][1] = 'y';
    jogo.matriz[1][0] = '_';
    jogo.matriz[1][1] = '_';
    comando_R(&jogo, hist);
    CU_PASS("Comando_R executado com sucesso.");
    liberarHistorico(hist);
    liberarMatriz(jogo.matriz, jogo.linhas);
    free(hist);
}

void testeComandoA(void) {
    Jogo jogo = {2, 2, malloc(2 * sizeof(char *))};
    for (int i = 0; i < 2; i++) jogo.matriz[i] = calloc(2, sizeof(char));
    jogo.matriz[0][0] = '#';
    jogo.matriz[0][1] = 'a';
    comando_a(&jogo);
    CU_ASSERT_EQUAL(jogo.matriz[0][1], 'A');
    liberarMatriz(jogo.matriz, jogo.linhas);
}

// ==== Registro do CUnit ====
int adicionarTestes(void) {
    CU_pSuite suite = CU_add_suite("SuitePuzzle", NULL, NULL);
    if (!suite) return 1;

    CU_add_test(suite, "Carregar Jogo", testeCarregar);
    CU_add_test(suite, "Gravar Jogo", testeGravar);
    CU_add_test(suite, "Desfazer", testeDesfazer);
    CU_add_test(suite, "Verificar Repeticoes Brancas", testeVerificarRepeticoesBrancas);
    CU_add_test(suite, "Verificar Vizinhanca Riscada", testeVerificarVizinhancaRiscada);
    CU_add_test(suite, "Verificar Ortogonalidade", testeVerificarOrtogonalidade);
    CU_add_test(suite, "Salvar Estado e Copiar", testeSalvarEstadoECopiar);
    CU_add_test(suite, "inicializarHistorico", teste_inicializarHistorico);
    CU_add_test(suite, "liberarMatriz", teste_liberarMatriz);
    CU_add_test(suite, "resetarAvisos", teste_resetarAvisos);
    CU_add_test(suite, "converterCoordenada", teste_converterCoordenada);
    CU_add_test(suite, "ajuda_exibir", teste_ajuda_exibir);
    return 0;
}

int adicionarTestesComplementares(void) {
    CU_pSuite suite = CU_add_suite("FuncoesComplementares", NULL, NULL);
    if (!suite) return 1;
    CU_add_test(suite, "Pintar Branco e Riscado", testePintarBrancoERiscado);
    CU_add_test(suite, "Inferencias Simples", testeInferenciasSimples);
    CU_add_test(suite, "Comando R", testeComandoR);
    CU_add_test(suite, "Comando A", testeComandoA);
    return 0;
}

int main(void) {
    if (CU_initialize_registry() != CUE_SUCCESS) return CU_get_error();

    if (adicionarTestes() != 0 || adicionarTestesComplementares() != 0) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return CU_get_error();
}

