/* 전동훈 */
/* 
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */ 
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/* 
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded. 
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
  int r, c, blockRow, blockCol;
  int tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    if (M == 32 && N == 32) {
        for (blockCol = 0; blockCol < M; blockCol += 8) {
            for (blockRow = 0; blockRow < N; blockRow += 8) {
                for (r = blockRow; r < blockRow + 8; ++r) {
                    for (c = blockCol; c < blockCol + 8; ++c) {
                        if (r != c)
                            B[c][r] = A[r][c];
                        else {
                            tmp0 = A[r][c];
                            tmp1 = r;
                        }
                    }
                    if (blockRow == blockCol)
                        B[tmp1][tmp1] = tmp0;
                }
            }
        }

    } else if (M == 64 && N == 64) {
 for (blockRow = 0; blockRow < 64; blockRow += 8) {
        for (blockCol = 0; blockCol < 64; blockCol += 8) {

            // A 상단 4줄 복사
            for (r = 0; r < 4; ++r) {
                tmp0 = A[blockRow + r][blockCol + 0];
                tmp1 = A[blockRow + r][blockCol + 1];
                tmp2 = A[blockRow + r][blockCol + 2];
                tmp3 = A[blockRow + r][blockCol + 3];
                tmp4 = A[blockRow + r][blockCol + 4];
                tmp5 = A[blockRow + r][blockCol + 5];
                tmp6 = A[blockRow + r][blockCol + 6];
                tmp7 = A[blockRow + r][blockCol + 7];

                // 좌측 4열은 바로 B로
                B[blockCol + 0][blockRow + r] = tmp0;
                B[blockCol + 1][blockRow + r] = tmp1;
                B[blockCol + 2][blockRow + r] = tmp2;
                B[blockCol + 3][blockRow + r] = tmp3;

                // 우측 4열은 B의 오른쪽 상단에 임시 저장
                B[blockCol + 0][blockRow + r + 4] = tmp4;
                B[blockCol + 1][blockRow + r + 4] = tmp5;
                B[blockCol + 2][blockRow + r + 4] = tmp6;
                B[blockCol + 3][blockRow + r + 4] = tmp7;
            }

            // A 하단 4줄 왼쪽 4열을 B 오른쪽 상단으로 이동
            for (c = 0; c < 4; ++c) {
                tmp0 = A[blockRow + 4][blockCol + c];
                tmp1 = A[blockRow + 5][blockCol + c];
                tmp2 = A[blockRow + 6][blockCol + c];
                tmp3 = A[blockRow + 7][blockCol + c];

                tmp4 = B[blockCol + c][blockRow + 4];
                tmp5 = B[blockCol + c][blockRow + 5];
                tmp6 = B[blockCol + c][blockRow + 6];
                tmp7 = B[blockCol + c][blockRow + 7];

                // 교환
                B[blockCol + c + 4][blockRow + 0] = tmp4;
                B[blockCol + c + 4][blockRow + 1] = tmp5;
                B[blockCol + c + 4][blockRow + 2] = tmp6;
                B[blockCol + c + 4][blockRow + 3] = tmp7;

                B[blockCol + c][blockRow + 4] = tmp0;
                B[blockCol + c][blockRow + 5] = tmp1;
                B[blockCol + c][blockRow + 6] = tmp2;
                B[blockCol + c][blockRow + 7] = tmp3;
            }

            // A 하단 오른쪽 4×4 복사
            for (r = 4; r < 8; ++r) {
                tmp0 = A[blockRow + r][blockCol + 4];
                tmp1 = A[blockRow + r][blockCol + 5];
                tmp2 = A[blockRow + r][blockCol + 6];
                tmp3 = A[blockRow + r][blockCol + 7];

                B[blockCol + 4][blockRow + r] = tmp0;
                B[blockCol + 5][blockRow + r] = tmp1;
                B[blockCol + 6][blockRow + r] = tmp2;
                B[blockCol + 7][blockRow + r] = tmp3;
            }
        }
    }
    } else {
        //61×67
        for (blockCol = 0; blockCol < M; blockCol += 16) {
            for (blockRow = 0; blockRow < N; blockRow += 16) {
                for (r = blockRow; r < blockRow + 16 && r < N; ++r) {
                    for (c = blockCol; c < blockCol + 16 && c < M; ++c) {
                        B[c][r] = A[r][c];
                    }
                }
            }
        }
    }
}

/* 
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started. 
 */ 

/* 
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }    

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc); 

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc); 

}

/* 
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

