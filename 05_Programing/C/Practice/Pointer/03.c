// 第3問：関数とポインタ
// 今回は関数を使う。

// 課題

// ChangeValue() 関数を作成し、ポインタ経由で num を500に変更せよ。
#include <stdio.h>

// ここにChangeValue()を作成
void ChangeValue(int *ptr) // アドレスを受け取る、戻り地がないのでvoidを明示する
{
    *ptr = 500; // アドレス先の値を変更
}

int main(void)
{
    int num = 100;

    // ここで関数を呼び出す
    ChangeValue(&num); // numのアドレスを渡す
    printf("num = %d\n", num);

    return 0;
}

// 期待する出力：
// num = 500

// ヒント：関数の引数は int * 型にする。