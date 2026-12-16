// 第2問：ポインタ経由で値を書き換える
//  課題

// 次のプログラムを完成させよ。
// 1. num は10で初期化する。
// 2. ptr は num のアドレスを保持する。
// 3. ptr を使って num の値を100に変更する。
// 4. 最後に num を表示する。
#include <stdio.h>

int main(void)
{
    int num = 10;
    int *ptr = &num;

    // ここを完成させる
    *ptr = 100;
    printf("num = %d\n", num);

    return 0;
}
