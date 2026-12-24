

GhidraのListingで `main` の先頭を表示する。

今回のプログラム

```c
int main(void)
{
    int x = 10;
    int y = 20;
    int result = add(x, y);

    printf("Result: %d\n", result);
    return 0;
}
```
![[Pasted image 20261224224901.png]]
### **① 関数プロローグ**

Listingで次のような命令を探す。

```asm
PUSH RBP
MOV  RBP, RSP
```

実行の流れはこうなる。

```
PUSH RBP
```
- RSPを8バイト減らす
- 旧RBPをスタックに保存する

```
MOV RBP, RSP
```
- RSPの値をRBPにコピー
- 新しいスタックフレームの基準を設定する
## ②スタック領域の確保

```asm
SUB RSP, 0x10
```

**RSPから0x10（16バイト）を減算する命令**。

### **レジスタの変化**

直前の状態を引き継ぐ。

| レジスタ | 実行前     | 実行後        |
| ---- | ------- | ---------- |
| RBP  | 基準アドレス  | 変化なし       |
| RSP  | RBPと同じ値 | RBP - 0x10 |

### **スタックのイメージ**

![[Pasted image 20261224225009.png]]

16バイトはローカル変数などに使うための領域。
