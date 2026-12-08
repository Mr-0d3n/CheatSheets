#include <iostream>

int main()
{
    int value = 1234;
    int *ptr = 0;
    ptr = &value;

    std::cout << *ptr << std::endl;

    return 0;
}

// int* ptr = &value; の行にブレークポイントを設定する。

// F5でデバッグを開始する。

// ブレークポイントで停止したら、変数 value と ptr の値を確認する。

// ptr が指すメモリアドレスを確認する。

// メモリビューでそのアドレスの内容を確認する。

// Visual Studioのように、メモリをアドレスと16進数の一覧で表示する機能は、
// VS Codeの標準デバッグ画面ではVisual Studioほど直接的ではないため、次のような使い分けがおすすめ。
// 確認したいもの	使用する機能
//
// 変数の値・ポインタ	Variables / Watch
// CPUレジスタ	Registers
// メモリの16進数表示	Memory Inspectorなどの拡張機能
// 機械語命令	Disassembly