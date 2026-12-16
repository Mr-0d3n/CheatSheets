// 第7問：mallocによる動的メモリ確保
// 次はヒープ領域に進もう。

// 課題：mallocで整数1個分のメモリを確保せよ。

// 条件：
// 1. malloc() で int 1個分のメモリを確保する。
// 2. 確保したアドレスをポインタ ptr に格納する。
// 3. 確保に失敗した場合は NULL を確認して終了する。
// 4. *ptr に12345を代入する。
// 5. *ptr の値を表示する。
// 6. free() でメモリを解放する。
// #include <stdio.h>
#include <stdlib.h>
#include <stdio.h>

int main(void)
{
    int *ptr;

    // ① mallocでメモリを確保
    ptr = malloc(sizeof(int));

    // ② NULLチェック
    if (ptr == NULL)
    {
        return 1;
    }

    // ③ ポインタ経由で12345を格納
    *ptr = 12345;

    // ④ 表示
    printf("%d", *ptr);
    // ⑤ メモリ解放
    free(ptr);
    ptr = NULL;
    return 0;
}

// 期待する出力：
// 12345

// 今回の重要ポイント： malloc() の戻り値は確保したメモリ領域の先頭アドレスである。