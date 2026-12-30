#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

char transpose_submit_desc[] = "Transpose submission";

void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, k, l;

    /* 32 x 32 */
    if (M == 32 && N == 32) {
        int tmp, diag;

        for (i = 0; i < 32; i += 8) {
            for (j = 0; j < 32; j += 8) {
                for (k = i; k < i + 8; ++k) {
                    diag = 0;

                    for (l = j; l < j + 8; ++l) {
                        if (i == j && k == l) {
                            tmp = A[k][l];
                            diag = 1;
                        } else {
                            B[l][k] = A[k][l];
                        }
                    }

                    if (diag)
                        B[k][k] = tmp;
                }
            }
        }
        return;
    }

    /* 64 x 64 */
    if (M == 64 && N == 64) {
        int a0, a1, a2, a3;
        int a4, a5, a6, a7;

        for (i = 0; i < 64; i += 8) {
            for (j = 0; j < 64; j += 8) {
                for (k = 0; k < 4; ++k) {
                    a0 = A[i + k][j];
                    a1 = A[i + k][j + 1];
                    a2 = A[i + k][j + 2];
                    a3 = A[i + k][j + 3];
                    a4 = A[i + k][j + 4];
                    a5 = A[i + k][j + 5];
                    a6 = A[i + k][j + 6];
                    a7 = A[i + k][j + 7];

                    B[j][i + k] = a0;
                    B[j + 1][i + k] = a1;
                    B[j + 2][i + k] = a2;
                    B[j + 3][i + k] = a3;

                    B[j][i + k + 4] = a4;
                    B[j + 1][i + k + 4] = a5;
                    B[j + 2][i + k + 4] = a6;
                    B[j + 3][i + k + 4] = a7;
                }

                for (l = 0; l < 4; ++l) {
                    a0 = B[j + l][i + 4];
                    a1 = B[j + l][i + 5];
                    a2 = B[j + l][i + 6];
                    a3 = B[j + l][i + 7];

                    a4 = A[i + 4][j + l];
                    a5 = A[i + 5][j + l];
                    a6 = A[i + 6][j + l];
                    a7 = A[i + 7][j + l];

                    B[j + l][i + 4] = a4;
                    B[j + l][i + 5] = a5;
                    B[j + l][i + 6] = a6;
                    B[j + l][i + 7] = a7;

                    B[j + l + 4][i] = a0;
                    B[j + l + 4][i + 1] = a1;
                    B[j + l + 4][i + 2] = a2;
                    B[j + l + 4][i + 3] = a3;
                }

                for (k = 4; k < 8; ++k) {
                    a0 = A[i + k][j + 4];
                    a1 = A[i + k][j + 5];
                    a2 = A[i + k][j + 6];
                    a3 = A[i + k][j + 7];

                    B[j + 4][i + k] = a0;
                    B[j + 5][i + k] = a1;
                    B[j + 6][i + k] = a2;
                    B[j + 7][i + k] = a3;
                }
            }
        }
        return;
    }

    /* 61 x 67: 16 x 3 blocking */
    if (M == 61 && N == 67) {
        int row_block = 16;
        int col_block = 3;

        for (i = 0; i < N; i += row_block) {
            for (j = 0; j < M; j += col_block) {
                for (k = i; k < i + row_block && k < N; ++k) {
                    for (l = j; l < j + col_block && l < M; ++l) {
                        B[l][k] = A[k][l];
                    }
                }
            }
        }
        return;
    }

    /* Other dimensions */
    for (i = 0; i < N; i += 8) {
        for (j = 0; j < M; j += 8) {
            for (k = i; k < i + 8 && k < N; ++k) {
                for (l = j; l < j + 8 && l < M; ++l) {
                    B[l][k] = A[k][l];
                }
            }
        }
    }
}

char trans_desc[] = "Simple row-wise scan transpose";

void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; ++i) {
        for (j = 0; j < M; ++j) {
            B[j][i] = A[i][j];
        }
    }
}

void registerFunctions()
{
    registerTransFunction(transpose_submit, transpose_submit_desc);
    registerTransFunction(trans, trans_desc);
}

int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; ++i) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i])
                return 0;
        }
    }

    return 1;
}


