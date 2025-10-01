#include "Puzzle.h"

int main(void) {
    Jogo jogo = {0}; //Inicia com jogo vazio
    Historico *hist = inicializarHistorico();
    interpretador(&jogo, hist);
    liberarHistorico(hist);
    free(hist);
    liberarMatriz(jogo.matriz, jogo.linhas);
    return 0;
}