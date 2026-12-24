解析用Cプログラムの作成

まず、作業ディレクトリを作る。

```bash
mkdir -p ~/GhidraLab
cd ~/GhidraLab
```

次に、`sample.c` を作成する。

```c
#include <stdio.h>

int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    int x = 10;
    int y = 20;

    int result = add(x, y);

    printf("Result: %d\n", result);

    return 0;
}
```

コンパイルする。

```bash
gcc -o sample sample.c
```

実行確認。

```bash
./sample
```

期待する出力：

```plaintext
Result: 30
```

今回はこの小さなプログラムをGhidraで解析し、**C言語のソースコードと逆アセンブル・疑似Cコードの対応関係**を確認する。

次はGhidraに解析対象を読み込ませる。
