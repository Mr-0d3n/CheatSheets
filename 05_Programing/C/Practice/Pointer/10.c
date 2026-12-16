// ## **問題10：動的配列の最大値を求める関数**

// 今回は、前回の `SumArray` を少し応用する。

// **目的：ポインタを関数に渡し、配列の中から最大値を見つける。**

// ### **要件**

// 1. 要素数 `n` を入力する。
// 2. `malloc` で整数配列を確保する。
// 3. 配列に整数を入力して格納する。
// 4. `FindMax` 関数に配列の先頭アドレスと要素数を渡す。
// 5. 関数内で最大値を求め、戻り値として返す。
// 6. `main` で最大値を表示する。
// 7. 最後にメモリを解放する。

#include <stdio.h>
#include <stdlib.h>

// ### **関数の宣言**

// ```
int FindMax(int *ptr, int n)
{
    int max = *ptr;
    ptr++;
    for (int i = 0; i < n - 1; i++)
    {
        if (max < *ptr)
        {
            max = *ptr;
        }
        ptr++;
    }
    return max;
}
// ```

int main()
{
    int n, m;
    int *ptr;
    int *start;
    printf("要素数を入力: ");
    scanf("%d", &n);
    if (n < 1)
    {
        return 1;
    }
    ptr = malloc(sizeof(int) * n);
    if (ptr == NULL)
    {
        return 1;
    }

    start = ptr;

    for (int i = 0; i < n; i++)
    {
        printf("%d番目の要素:", i + 1);
        scanf("%d", &m);
        *ptr = m;
        ptr++;
    }

    ptr = start;
    int result = FindMax(ptr, n);
    printf("最大値:%d", result);
    free(ptr);
    return 0;
}
// ### **実行例**

// ```
// 要素数を入力: 5
// 1つ目の値: 15
// 2つ目の値: 82
// 3つ目の値: 34
// 4つ目の値: 7
// 5つ目の値: 56

// 最大値: 82
// ```

// **今回のポイント**

// - `ptr++` で配列を走査する。
// - 最大値を保持する変数を関数内に用意する。
// - 関数に渡すのは配列の先頭アドレス。
