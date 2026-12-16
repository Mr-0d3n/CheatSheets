// 第8問：動的配列を作成せよ
// 今回は malloc() とポインタ演算を組み合わせる。

// 課題

// ユーザーが入力した要素数だけ整数配列を動的に確保する。

// 条件：
// 1. 要素数 n を入力する。
// 2. malloc() で n 個分のメモリを確保する。
// 3. NULLチェックをする。
// 4. ポインタを使って各要素に 1, 2, 3... と格納する。
// 5. arr[i] を使わずに全要素を表示する。
// 6. 最後に free() で解放する。

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;
    int *ptr;
    printf("要素数を入力: ");
    scanf("%d", &n);

    // ① メモリ確保
    ptr = malloc(sizeof(int) * n);

    // ② NULLチェック
    if (ptr == NULL)
    {
        return 1;
    }
    int *start = ptr;
    // ③ 値を格納
    for (int i = 0; i < n; i++)
    {
        *ptr = i + 1;
        ptr++;
    }
    ptr = start;

    // ④ 値を表示
    for (int i = 0; i < n; i++)
    {
        printf("%d\n", *ptr);
        ptr++;
    }
    ptr = start;
    // ⑤ メモリ解放
    free(ptr);
    ptr = NULL;
    return 0;
}

// 例えば 5 と入力した場合：
// 1
// 2
// 3
// 4
// 5

// 今回は ptr++ と *ptr を組み合わせて使う。ここまでの理解を実践してみよう。