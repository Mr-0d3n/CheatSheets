// 次の問題：ポインタを関数に渡す
// 問題9：動的配列の合計値を関数で計算せよ。

// 次の条件を満たすプログラムを作成してほしい。
// 1. 要素数 n を入力する。
// 2. malloc で整数配列を確保する。
// 3. 配列に 1, 2, 3, ... n を格納する。
// 4. SumArray という関数に配列の先頭アドレスと要素数を渡す。
// 5. 関数内で合計値を計算して返す。
// 6. main で合計値を表示する。
// 7. 最後にメモリを解放する。
// ヒント

// 関数の宣言は次の形になる。
// int SumArray(int *ptr, int n);

#include <stdio.h>
#include <stdlib.h>

int SumArray(int *ptr, int n)
{
    int total = 0;
    for (int i = 0; i < n; i++)
    {
        total += *ptr;
        ptr++;
    }
    return total;
}

int main()
{
    int n;

    printf("要素数を入力: ");
    scanf("%d", &n);
    int *ptr = malloc(sizeof(int) * n);
    int *start;
    if (ptr == NULL)
    {
        return 1;
    }
    start = ptr;

    for (int i = 0; i < n; i++)
    {
        *ptr = i + 1;
        // printf("%d", *p);
        ptr++;
    }
    ptr = start;

    int result = SumArray(ptr, n);
    printf("%d\n", result);

    free(ptr);
    ptr = NULL;
}

// 今回は、関数にポインタを渡すと、関数内でどうやって配列全体を扱えるのかがポイントだ。