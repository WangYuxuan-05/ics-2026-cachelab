#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

char mul_submit_desc[] = "Multiply submission";

void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int ii, jj, k;

    /*
     * 4 x 4 register blocking.
     * Each micro-kernel computes 16 output elements.
     */
    for (ii = 0; ii < N; ii += 4) {
        for (jj = 0; jj < N; jj += 4) {
            int c00 = 0, c01 = 0, c02 = 0, c03 = 0;
            int c10 = 0, c11 = 0, c12 = 0, c13 = 0;
            int c20 = 0, c21 = 0, c22 = 0, c23 = 0;
            int c30 = 0, c31 = 0, c32 = 0, c33 = 0;

            for (k = 0; k < M; ++k) {
                int a0 = 0, a1 = 0, a2 = 0, a3 = 0;
                int b0 = 0, b1 = 0, b2 = 0, b3 = 0;

                if (ii < N)     a0 = A[ii][k];
                if (ii + 1 < N) a1 = A[ii + 1][k];
                if (ii + 2 < N) a2 = A[ii + 2][k];
                if (ii + 3 < N) a3 = A[ii + 3][k];

                if (jj < N)     b0 = B[k][jj];
                if (jj + 1 < N) b1 = B[k][jj + 1];
                if (jj + 2 < N) b2 = B[k][jj + 2];
                if (jj + 3 < N) b3 = B[k][jj + 3];

                c00 += a0 * b0;
                c01 += a0 * b1;
                c02 += a0 * b2;
                c03 += a0 * b3;

                c10 += a1 * b0;
                c11 += a1 * b1;
                c12 += a1 * b2;
                c13 += a1 * b3;

                c20 += a2 * b0;
                c21 += a2 * b1;
                c22 += a2 * b2;
                c23 += a2 * b3;

                c30 += a3 * b0;
                c31 += a3 * b1;
                c32 += a3 * b2;
                c33 += a3 * b3;
            }

            if (ii < N && jj < N)         C[ii][jj] = c00;
            if (ii < N && jj + 1 < N)     C[ii][jj + 1] = c01;
            if (ii < N && jj + 2 < N)     C[ii][jj + 2] = c02;
            if (ii < N && jj + 3 < N)     C[ii][jj + 3] = c03;

            if (ii + 1 < N && jj < N)     C[ii + 1][jj] = c10;
            if (ii + 1 < N && jj + 1 < N) C[ii + 1][jj + 1] = c11;
            if (ii + 1 < N && jj + 2 < N) C[ii + 1][jj + 2] = c12;
            if (ii + 1 < N && jj + 3 < N) C[ii + 1][jj + 3] = c13;

            if (ii + 2 < N && jj < N)     C[ii + 2][jj] = c20;
            if (ii + 2 < N && jj + 1 < N) C[ii + 2][jj + 1] = c21;
            if (ii + 2 < N && jj + 2 < N) C[ii + 2][jj + 2] = c22;
            if (ii + 2 < N && jj + 3 < N) C[ii + 2][jj + 3] = c23;

            if (ii + 3 < N && jj < N)     C[ii + 3][jj] = c30;
            if (ii + 3 < N && jj + 1 < N) C[ii + 3][jj + 1] = c31;
            if (ii + 3 < N && jj + 2 < N) C[ii + 3][jj + 2] = c32;
            if (ii + 3 < N && jj + 3 < N) C[ii + 3][jj + 3] = c33;
        }
    }
}

char mul_desc[] = "Simple i-j-k multiply";

void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; ++i) {
        for (j = 0; j < N; ++j) {
            tmp = 0;

            for (k = 0; k < M; ++k)
                tmp += A[i][k] * B[k][j];

            C[i][j] = tmp;
        }
    }
}

void registerFunctions()
{
    registerMulFunction(mul_submit, mul_submit_desc);
    registerMulFunction(mul, mul_desc);
}

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; ++i) {
        for (j = 0; j < N; ++j) {
            num = 0;

            for (k = 0; k < M; ++k)
                num += A[i][k] * B[k][j];

            if (num != C[i][j])
                return 0;
        }
    }

    return 1;
}

