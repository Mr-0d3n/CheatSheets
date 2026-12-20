


まずKali Linuxで作業する。

### **① テスト用プログラムを作成**

以下のコードを `gdb_test.c` として保存する。

```c
#include <stdio.h>

int main(void)
{
    int a = 10;
    int b = 20;
    int c = a + b;

    printf("Result: %d\n", c);

    return 0;
}
```

### **② コンパイル**

```
gcc -g -O0 -o gdb_test gdb_test.c
```

オプションの意味：

| オプション              | 意味         |
| ------------------ | ---------- |
| `-g`               | デバッグ情報を付与  |
| `-O0(大文字のオー、数字の0)` | 最適化を無効化    |
| `-o`               | 出力ファイル名を指定 |

今回は解析しやすいように最適化を無効化する。

### **③ GDBを起動**

```
gdb ./gdb_test
```

GDBが起動すると、プロンプトが表示される。

```
(gdb)
```

### **④ 基本コマンド**

| コマンド             | 動作       |
| ---------------- | -------- |
| `help`           | ヘルプ      |
| `run`            | プログラム実行  |
| `quit`           | GDB終了    |
| `list`           | ソースコード表示 |
| `info functions` | 関数一覧     |

### **⑤ 最初の実行**

GDB上で実行する。

```
(gdb) run
```

実行結果は以下になる。

```
Starting program: ./gdb_test
Result: 30
[Inferior 1 (process XXXX) exited normally]
```

これでGDBからプログラムを実行できた。

## **今回の課題**



1. `gcc` でコンパイル
2. `gdb ./gdb_test` で起動
3. `run` で実行

STEP 1 完了条件

GDBからプログラムを起動して、`Result: 30` が表示されること。

**次はブレークポイントを設定して、プログラムを途中で停止させる。**

ここからがGDBによる解析の本番。一つずつ進めよう。