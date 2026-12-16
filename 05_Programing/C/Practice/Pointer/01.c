// ### **第1問：ポインタの基本**

// 次のプログラムを完成させよ。

// **課題**

// 1. `num` のアドレスをポインタ `ptr` に格納する。
// 2. ポインタを使って `num` の値を表示する。

#include <stdio.h>

int main(void)
{
    int num = 100;
    int *ptr;

    // ここを完成させる
    ptr = &num;

    printf("値: %d\n", *ptr);

    return 0;
}
