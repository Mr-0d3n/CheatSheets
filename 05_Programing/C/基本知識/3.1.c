#include <stdio.h>

void MatrixIncrement(int (*matrix)[3], int (*result)[3]);

int main()
{
    int matrixA[3][3] = {0};
    int result[3][3] = {0};
    int i = 0;
    int j = 0;

    /*** 標準入力から行列の値を取得 ***/
    printf("行列を入力してください\n");

    for (i = 0; i < 3; i++)
    {
        scanf("%d %d %d",
              &matrixA[i][0],
              &matrixA[i][1],
              &matrixA[i][2]);
    }

    /*** MatrixIncrement関数を呼び出す ***/
    MatrixIncrement(matrixA, result);

    /*** 結果を表示 ***/
    printf("答え\n");

    for (i = 0; i < 3; i++)
    {
        printf("[ ");

        for (j = 0; j < 3; j++)
        {
            printf("%4d", result[i][j]);
        }

        printf(" ]\n");
    }

    return 0;
}

/*** MatrixIncrement関数 ***/
void MatrixIncrement(int (*matrix)[3], int (*result)[3])
{
    int i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            *(*(result + i) + j) = *(*(matrix + i) + j) + 1;
        }
    }
}