#include <stdio.h>

#define TAM 10

/* 
  BATALHA NAVAL - NÍVEL MESTRE
  Habilidades especiais: Cone, Cruz e Octaedro.
  Tabuleiro 10x10 com navios (3) e habilidades (5).
  Cada habilidade é uma matriz 5x5 sobreposta no tabuleiro.
*/

int main() {
    int tab[TAM][TAM]; // tabuleiro principal
    int i, j;

    /* Inicializa o tabuleiro com água (0) */
    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            tab[i][j] = 0;
        }
    }

    /* Posiciona alguns navios apenas para visualização */
    tab[2][2] = 3;
    tab[2][3] = 3;
    tab[2][4] = 3;
    tab[6][7] = 3;
    tab[7][7] = 3;
    tab[8][7] = 3;

    /* MATRIZES DE HABILIDADE (5x5)
       1 = área afetada pela habilidade
       0 = área sem efeito
    */
    int cone[5][5];
    int cruz[5][5];
    int octaedro[5][5];

    /* ---------------------------
       Monta o CONE (aponta pra baixo)
       Exemplo visual:
          0 0 1 0 0
          0 1 1 1 0
          1 1 1 1 1
    --------------------------- */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (i >= j - 2 && i >= 2 - j) // parte do cone
                cone[i][j] = 1;
            else
                cone[i][j] = 0;
        }
    }

    /* ---------------------------
       Monta a CRUZ
       Exemplo visual:
          0 0 1 0 0
          1 1 1 1 1
          0 0 1 0 0
    --------------------------- */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (i == 2 || j == 2)
                cruz[i][j] = 1;
            else
                cruz[i][j] = 0;
        }
    }

    /* ---------------------------
       Monta o OCTAEDRO (losango)
       Exemplo visual:
          0 0 1 0 0
          0 1 1 1 0
          1 1 1 1 1
          0 1 1 1 0
          0 0 1 0 0
    --------------------------- */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (abs(2 - i) + abs(2 - j) <= 2)
                octaedro[i][j] = 1;
            else
                octaedro[i][j] = 0;
        }
    }

    /* Posições das habilidades no tabuleiro */
    int coneLinha = 0, coneCol = 2;     // cone no topo
    int cruzLinha = 4, cruzCol = 4;     // cruz no meio
    int octLinha = 6, octCol = 6;       // octaedro embaixo

    /* Sobrepõe as habilidades no tabuleiro */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            /* CONE */
            int r1 = coneLinha + i;
            int c1 = coneCol + j;
            if (r1 >= 0 && r1 < TAM && c1 >= 0 && c1 < TAM && cone[i][j] == 1) {
                if (tab[r1][c1] == 0) tab[r1][c1] = 5;
            }

            /* CRUZ */
            int r2 = cruzLinha + i;
            int c2 = cruzCol + j;
            if (r2 >= 0 && r2 < TAM && c2 >= 0 && c2 < TAM && cruz[i][j] == 1) {
                if (tab[r2][c2] == 0) tab[r2][c2] = 5;
            }

            /* OCTAEDRO */
            int r3 = octLinha + i;
            int c3 = octCol + j;
            if (r3 >= 0 && r3 < TAM && c3 >= 0 && c3 < TAM && octaedro[i][j] == 1) {
                if (tab[r3][c3] == 0) tab[r3][c3] = 5;
            }
        }
    }

    /* Exibe o tabuleiro final */
    printf("=== BATALHA NAVAL: TABULEIRO FINAL ===\n");
    printf("0 = agua | 3 = navio | 5 = habilidade\n\n");

    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            printf("%d ", tab[i][j]);
        }
        printf("\n");
    }

    return 0;
}
