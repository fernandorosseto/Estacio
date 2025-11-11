#include <stdio.h>

#define BOARD_N 10
#define MASK_N  7
#define AGUA 0
#define NAVIO 3
#define HABILIDADE 5

#define C_RESET  "\x1b[0m"
#define C_BLUE   "\x1b[34m"
#define C_YELLOW "\x1b[33m"
#define C_RED    "\x1b[31m"

void print_colorido(int valor) {
    if (valor == HABILIDADE) printf(C_RED "%d " C_RESET, valor);
    else if (valor == NAVIO) printf(C_YELLOW "%d " C_RESET, valor);
    else printf(C_BLUE "%d " C_RESET, valor);
}

void imprimir_tabuleiro(int tabuleiro[BOARD_N][BOARD_N]) {
    printf("\nLegenda: ");
    printf(C_BLUE "0=água  " C_YELLOW "3=navio  " C_RED "5=habilidade\n\n" C_RESET);

    for (int i = 0; i < BOARD_N; i++) {
        for (int j = 0; j < BOARD_N; j++) {
            print_colorido(tabuleiro[i][j]);
        }
        printf("\n");
    }
}

void limpar_tabuleiro(int tabuleiro[BOARD_N][BOARD_N]) {
    for (int i = 0; i < BOARD_N; i++)
        for (int j = 0; j < BOARD_N; j++)
            tabuleiro[i][j] = AGUA;
}

void posicionar_navios(int tabuleiro[BOARD_N][BOARD_N]) {
    tabuleiro[2][2] = NAVIO; tabuleiro[2][3] = NAVIO; tabuleiro[2][4] = NAVIO;
    tabuleiro[5][7] = NAVIO; tabuleiro[6][7] = NAVIO;
    tabuleiro[8][1] = NAVIO; tabuleiro[8][2] = NAVIO; tabuleiro[8][3] = NAVIO;
}


void construir_cone(int mask[MASK_N][MASK_N]) {
    for (int i = 0; i < MASK_N; i++)
        for (int j = 0; j < MASK_N; j++)
            mask[i][j] = 0;

    int mid = MASK_N / 2;
    for (int r = 0; r <= 3; r++) {
        int ini = mid - r;
        int fim = mid + r;
        int k = ini;
        do {
            mask[r][k] = HABILIDADE;
            k++;
        } while (k <= fim);
    }
}

void construir_cruz(int mask[MASK_N][MASK_N]) {
    for (int i = 0; i < MASK_N; i++)
        for (int j = 0; j < MASK_N; j++)
            mask[i][j] = 0;

    int mid = MASK_N / 2;
    for (int i = 0; i < MASK_N; i++) {
        for (int j = 0; j < MASK_N; j++) {
            if (j == mid || (i == mid && j >= 1 && j <= 5))
                mask[i][j] = HABILIDADE;
        }
    }
}

void construir_losango(int mask[MASK_N][MASK_N]) {
    for (int i = 0; i < MASK_N; i++)
        for (int j = 0; j < MASK_N; j++)
            mask[i][j] = 0;

    int mid = MASK_N / 2;
    for (int i = 0; i < MASK_N; i++) {
        for (int j = 0; j < MASK_N; j++) {
            int di = (i > mid) ? (i - mid) : (mid - i);
            int dj = (j > mid) ? (j - mid) : (mid - j);
            if (di + dj <= 2) mask[i][j] = HABILIDADE;
        }
    }
}

void aplicar_habilidade(int tabuleiro[BOARD_N][BOARD_N], int mask[MASK_N][MASK_N], int origem_linha, int origem_coluna) {
    int mid = MASK_N / 2;
    int inicio_linha = origem_linha - mid;
    int inicio_coluna = origem_coluna - mid;

    for (int i = 0; i < MASK_N; i++) {
        for (int j = 0; j < MASK_N; j++) {
            if (mask[i][j] == HABILIDADE) {
                int r = inicio_linha + i;
                int c = inicio_coluna + j;
                if (r >= 0 && r < BOARD_N && c >= 0 && c < BOARD_N && tabuleiro[r][c] == AGUA)
                    tabuleiro[r][c] = HABILIDADE;
            }
        }
    }
}

int main() {
    int tabuleiro[BOARD_N][BOARD_N];
    int cone[MASK_N][MASK_N], cruz[MASK_N][MASK_N], losango[MASK_N][MASK_N];

    limpar_tabuleiro(tabuleiro);
    posicionar_navios(tabuleiro);

    construir_cone(cone);
    construir_cruz(cruz);
    construir_losango(losango);

    aplicar_habilidade(tabuleiro, cone, 2, 3);
    aplicar_habilidade(tabuleiro, cruz, 5, 5);
    aplicar_habilidade(tabuleiro, losango, 7, 2);

    imprimir_tabuleiro(tabuleiro);
    return 0;
}
