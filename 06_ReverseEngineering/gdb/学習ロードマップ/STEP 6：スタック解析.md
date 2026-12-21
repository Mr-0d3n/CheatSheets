
STEP 6-1：スタックの現在位置を確認
まず、`main` の先頭で停止していることを確認する。

```gdb
break main
run
```

次に、スタック関連のレジスタを表示する。

```gdb
info registers rsp rbp rip
```

それぞれの役割：

| レジスタ | 役割 |
|---|---|
| RSP | スタックポインタ。現在のスタック位置を指す |
| RBP | フレームポインタ。現在のスタックフレームの基準 |
| RIP | 次に実行する命令のアドレス |

**今回の目的：** RSPとRBPの値を確認し、スタック解析の基準点を把握する。

```
(gdb) info registers rsp rbp rip
rsp            0x7fffffffd8e0      0x7fffffffd8e0
rbp            0x7fffffffd8f0      0x7fffffffd8f0
rip            0x555555555141      0x555555555141 <main+8>
```

確認できた。

| レジスタ | アドレス |
|---|---|
| RSP | `0x7fffffffd8e0` |
| RBP | `0x7fffffffd8f0` |
| RIP | `0x555555555141` (`main+8`) |

注目点は、**RSPとRBPの差が `0x10`（16バイト）あること**。

ただし、まだスタックフレームの構造を確認していないため、この段階では差の理由を断定しない。

## STEP 6-2：スタックの中身を確認

次のコマンドを実行。

```gdb
x/8gx $rsp
```

これはRSPを起点に、8バイト単位で8個のメモリ領域を表示する。

**目的：** スタック上に実際に何が格納されているか確認する。

```
(gdb) x/8gx $rsp
0x7fffffffd8e0: 0x0000000000000000      0x0000000000000000
0x7fffffffd8f0: 0x00007fffffffda18      0x00007ffff7dcefba
0x7fffffffd900: 0x00007fffffffd9d0      0x0000555555555139
0x7fffffffd910: 0x00000001f7fc6000      0x00007fffffffda18
```

いいね。スタックの構造が見えてきた。

今回の出力をRBP・RSPとの位置関係で整理する。

## STEP 6-2：スタックの中身を読む

現在のレジスタ：

- RSP = `0x7fffffffd8e0`
- RBP = `0x7fffffffd8f0`

メモリの配置：

| アドレス | RBPからの位置 | 格納値 |
|---|---:|---|
| `0x7fffffffd8e0` | RBP-0x10 | `0x0` |
| `0x7fffffffd8e8` | RBP-0x08 | `0x0` |
| `0x7fffffffd8f0` | RBP | `0x7fffffffda18` |
| `0x7fffffffd8f8` | RBP+0x08 | `0x7ffff7dcefba` |
| `0x7fffffffd900` | RBP+0x10 | `0x7fffffffd9d0` |
| `0x7fffffffd908` | RBP+0x18 | `0x555555555139` |

### 重要なポイント

一般的なx86-64の関数プロローグでは、次のような処理が行われる。

```asm
push rbp
mov rbp, rsp
sub rsp, 0x10
```

これによって、

- `[RBP]`：呼び出し元のRBP（保存されたRBP）
- `[RBP+8]`：戻りアドレス
- `[RBP-0x10]` 付近：ローカル変数などの領域

という構造になる。

## STEP 6-3：保存されたRBPと戻りアドレスを確認

次の2つを実行してほしい。

```gdb
x/gx $rbp
```

```gdb
x/gx $rbp+8
```

**目的：**

- `[RBP]` に保存された呼び出し元のRBP
- `[RBP+8]` に保存された戻りアドレス

を個別に確認する。

この2つは、後でBuffer Overflowやスタック破壊を理解する際の重要な基礎になる。

```
(gdb) x/gx $rbp
0x7fffffffd8f0: 0x00007fffffffda18
(gdb) x/gx $rbp+8
0x7fffffffd8f8: 0x00007ffff7dcefba
```

確認できた。

今回の結果を整理する。

| アドレス | 格納値 | 意味 |
|---|---|---|
| `[RBP]` | `0x00007fffffffda18` | 保存されたRBP |
| `[RBP+8]` | `0x00007ffff7dcefba` | 戻りアドレス |

### 重要：戻りアドレスとは

関数が終了したとき、呼び出し元に戻るためのアドレス。

`call` 命令を実行すると、CPUは次の命令のアドレスをスタックに保存してから、呼び出し先へジャンプする。

関数の `ret` は、そのアドレスを取り出してRIPに設定する。

## STEP 6-4：戻りアドレスの正体を調べる

次のコマンドを実行。

```gdb
info symbol 0x00007ffff7dcefba
```

さらに、

```gdb
x/5i 0x00007ffff7dcefba
```

**目的：** 戻りアドレスが、どの共有ライブラリや関数のどの位置に対応するのかを確認する。

```
(gdb) info symbol 0x00007ffff7dcefba
No symbol matches 0x00007ffff7dcefba.
(gdb) x/5i 0x00007ffff7dcefba
   0x7ffff7dcefba:      mov    %eax,%edi
   0x7ffff7dcefbc:      call   0x7ffff7de7c10 <exit>
   0x7ffff7dcefc1:      call   0x7ffff7e37460
   0x7ffff7dcefc6:      lea    0x28(%rsp),%rdx
   0x7ffff7dcefcb:      mov    $0x8,%r10d
```

確認できた。これは重要な結果。

戻りアドレス `0x7ffff7dcefba` の逆アセンブル結果：

```asm
0x7ffff7dcefba: mov  %eax,%edi
0x7ffff7dcefbc: call 0x7ffff7de7c10 <exit>
```

### 何が分かったか

今回の戻りアドレスは、`main()` を呼び出した側の処理にある。

実行の流れは次のとおり。

```text
Cランタイム（起動処理）
       |
       | call main
       v
     main()
       |
       | return
       v
Cランタイム（戻り先）
       |
       v
     exit()
```

つまり、`main()` が終了すると、呼び出し元のCランタイムに戻る。

### `info symbol` が見つからなかった理由

```text
No symbol matches 0x7ffff7dcefba.
```

これは、そのアドレスに対応するシンボル情報をGDBが特定できなかったという意味。

ただし、逆アセンブルはできているため、命令自体は確認できている。

## STEP 6-4 完了

今回理解してほしいポイントは、**戻りアドレスは呼び出し元に戻るためのアドレスであり、必ずしも自分のプログラム内にあるわけではない**ということ。

次は、`call` 命令によって戻りアドレスがスタックに積まれる仕組みを実際に確認する。

## STEP 6-5：関数呼び出し時のスタック変化

今回は `call` 命令が戻りアドレスをスタックに積む動作を確認する。

### ① mainの逆アセンブル

```gdb
disassemble main
```

![[Pasted image 20261221095419.png]]

出力から `call` 命令を探す。

今回のプログラムでは、主に `printf` の呼び出しが対象になる。

### ② call命令の直前にブレークポイントを設定

`call printf@plt` のアドレスを確認し、そのアドレスにブレークポイントを設定する。

```gdb
break *アドレス
```

### ③ 実行

```gdb
continue
```

### ④ 実行前の状態を確認

```gdb
info registers rsp rip
x/4gx $rsp
```

### ⑤ call命令を1つ実行

```gdb
stepi
```

### ⑥ 実行後の状態を確認

```gdb
info registers rsp rip
x/4gx $rsp
```

![[Pasted image 20261221103304.png]]

### 確認ポイント

`call` の実行前後で次の変化を確認する。

- RSPが8バイト減少する
- 新しい `[RSP]` に戻りアドレスが格納される
- RIPが呼び出し先に移動する

**今回の目的：** `call` が戻りアドレスをスタックに保存する仕組みを、実際のメモリとレジスタの変化から理解する。

ここは重要な発見がある。操作は正しくできている。ただし、今回の `stepi` では、まだ `call` 命令そのものは実行していない。

## STEP 6-5：実行結果の確認

### ① call実行前の状態

`printf@plt` の呼び出し元にある命令は次のとおり。

```asm
0x55555555516e: call 0x555555555030 <printf@plt>
0x555555555173: mov eax,0x0
```

スタックには既に次の値がある。

```text
RSP = 0x7fffffffd8d8
[RSP] = 0x555555555173
```

これは `call` が実行された後の状態。

### ② なぜ既に戻りアドレスがあるのか

今回、設定したブレークポイントは、

```gdb
break *0x555555555030
```

つまり `printf@plt` の入口。

そこに到達した時点で、CPUは既に `call` を実行している。

そのため、

- 戻りアドレス `0x555555555173` がスタックに積まれている
- RIPは `printf@plt` の入口
- RSPは呼び出し前より8バイト減少している

という状態になっている。

### ③ 今回のstepiについて

実行した命令は `printf@plt` 内の命令。

```asm
0x555555555030: jmp ...
```

そのため、RSPは変化していない。

## STEP 6-5：次の確認

今度は `call` の直前で停止させる。

```gdb
break *0x55555555516e
run
```

停止したら次を実行。

```gdb
info registers rsp rip
x/gx $rsp
```

その結果を確認してから、

```gdb
stepi
```

もう一度、

```gdb
info registers rsp rip
x/gx $rsp
```

を実行する。

今度は `call` の実行前後を直接比較できる。

**期待する変化：**

| 項目 | call実行前 | call実行後 |
|---|---|---|
| RSP | 元の値 | -8 |
| `[RSP]` | 既存のデータ | 戻りアドレス |
| RIP | call命令 | printfの入口 |

ここを理解すると、スタック上の戻りアドレスがどのように作られるかが明確になる。

状況を整理しよう。GDBの操作自体はできているが、今回はプログラムを再起動できていなかったため、目的の `call` 命令とは別の場所を実行している。

## STEP 6-5：やり直し

まず現在のプログラムを終了する。

```gdb
kill
```

再起動する。

```gdb
run
```


以前のブレークポイントが残っていて、実行位置が分かりにくくなっていた可能性がある。

一度整理しよう。

### ① ブレークポイントをすべて削除

```gdb
delete breakpoints
```

確認：

```gdb
info breakpoints
```

ブレークポイントが残っていなければOK。

### ② mainの先頭に設定

```gdb
break main
```

### ③ プログラムを再起動

```gdb
run
```

### ④ mainの先頭で停止したことを確認

```gdb
info registers rsp rbp rip
```

ここまで実行して結果を見せてほしい。

今回はブレークポイントを整理してから、STEP 6-5を再開する。

OK。正常に `main` の先頭で停止できている。

現在の状態：

| レジスタ | 値                | 意味            |
| ---- | ---------------- | ------------- |
| RSP  | `0x7fffffffd8e0` | 現在のスタック先頭     |
| RBP  | `0x7fffffffd8f0` | 現在のスタックフレーム基準 |
| RIP  | `0x555555555141` | 次に実行する命令      |

次は `call`**&#x20;命令を実行する直前** で停止させる。

### **STEP 6-5：call直前の状態を確認**

まず、次のブレークポイントを設定。

```
break *0x55555555516e
```

続けて、

```
continue
```

`call printf@plt` の直前で停止するはず。

停止したら、次の3つを実行して結果を見せてほしい。

```
x/i $rip
info registers rsp rip
x/gx $rsp
```

ここではまだ `stepi` は実行しない。まず `call` の実行前の状態を確認する。

![[Pasted image 20261221104758.png]]

完璧。これが `call` 実行直前の状態。

### **実行前の状態**

- RIP：`0x55555555516e` → `call printf@plt`
- RSP：`0x7fffffffd8e0`
- `[RSP]`：`0x0000001e00000000`

また、引数も正しくセットされている。

- RDI：`0x555555556004` → `"Result: %d\n"` のアドレス
- RSI：`0x1e` → 10進数の30

### **次の操作：callを1命令実行**

```
stepi
```

実行後、次の3つを確認してほしい。

```
info registers rsp rip
x/gx $rsp
```

ここで **RSPが8バイト減少し、スタック先頭に戻りアドレスが格納される** はず。

![[Pasted image 20261221105317.png]]

正解。これで `call` 命令の動作を実際のメモリとレジスタで確認できた。

### **実行前後の比較**

| 項目      | 実行前                  | 実行後                  |
| ------- | -------------------- | -------------------- |
| RIP     | `0x55555555516e`     | `0x555555555030`     |
| RSP     | `0x7fffffffd8e0`     | `0x7fffffffd8d8`     |
| `[RSP]` | `0x0000001e00000000` | `0x0000555555555173` |

### **何が起きたか**

`call` は次の2つを行う。

1. 戻り先アドレス `0x555555555173` をスタックに積む。
2. RIPを呼び出し先 `printf@plt` のアドレスに変更する。

つまり、

![[Pasted image 20261221105454.png]]

**重要：** x86-64の通常の `call` は、戻り先アドレス8バイト分だけRSPを減少させる。

### **次：STEP 6-6&#x20;**`ret`**&#x20;の動作**

今度は関数から戻るとき、スタックがどう変化するかを確認する。

まず、現在の `printf@plt` からプログラムを最後まで実行する。

```
continue
```

実行結果。
![[Pasted image 20261221105637.png]]

正常終了を確認。`printf` が実行され、`main` の処理が終了した。

ここまでで `call` の動作は確認できた。

次は **STEP 6-6：**`ret`**&#x20;の動作**。

`ret` はスタック先頭にある戻り先アドレスをRIPに取り出し、RSPを8バイト戻す命令。

今回の `main` の末尾は次の構造だった。

```
mov eax, 0
leave
ret
```

次は `ret` の直前で停止し、実際に戻り先アドレスがどこにあるか確認する。

まずプログラムを再実行する。

```
run
```

再実行の確認が出たら `y` を入力。停止したら結果を見せてほしい。

OK。`main` のブレークポイントで停止した状態だね。

今回は `ret` の直前まで進める。

次のコマンドを実行。

```
break *0x555555555179
continue
```

`0x555555555179` は `main` の `ret` 命令のアドレス。

停止したら、次の3つを実行して結果を見せてほしい。

```
x/i $rip
info registers rsp rip
x/gx $rsp
```

今回は `ret` 実行前の戻り先アドレスを確認する。

![[Pasted image 20261221110004.png]]

原因は、以前設定した **Breakpoint 2（call printf）** が残っているため。

今回の `continue` は、先にそちらで停止した。

現在の状態は `call printf` の直前。ここからもう一度進めよう。

```
continue
```

今度は `printf` が実行され、`ret` のブレークポイント（Breakpoint 3）で停止するはず。

停止したら、先ほどの3つの確認コマンドを実行する。

![[Pasted image 20261221110054.png]]

OK。これが `ret` 実行直前の状態。

### **現在の状態**

```
RIP = 0x555555555179
RSP = 0x7fffffffd8f8
[RSP] = 0x00007ffff7dcefba
```

`[RSP]` に格納されている `0x00007ffff7dcefba` が、`main` から戻る先のアドレス。

ここで重要なのは、先ほどの `call printf` の戻り先とは異なること。

- `call printf` の戻り先：`0x555555555173`
- `main` の戻り先：`0x00007ffff7dcefba`

### **次の操作：retを実行**

```
stepi
```

続けて、

```
info registers rsp rip
```

結果を見せてほしい。

`ret` によって、スタック上の戻り先アドレスがRIPに読み込まれ、RSPが8バイト増える動作を確認する。

完璧。`ret` の動作を確認できた。

### **実行前後の比較**

| 項目      | 実行前              | 実行後              |
| ------- | ---------------- | ---------------- |
| RIP     | `0x555555555179` | `0x7ffff7dcefba` |
| RSP     | `0x7fffffffd8f8` | `0x7fffffffd900` |
| `[RSP]` | `0x7ffff7dcefba` | 次のスタックデータ        |

### **実際に起きたこと**

`ret` は内部的に次の処理を行う。

1. `[RSP]` の値をRIPに読み込む。
2. RSPを8バイト増やす。

今回の結果：

```
RIP = 0x7ffff7dcefba
RSP = 0x7fffffffd900
```

つまり、`main` から呼び出し元のCランタイムへ戻った。

### **call と ret の対比**
![[Pasted image 20261221110336.png]]

**STEP 6-6 完了。**

これでスタック上の戻り先アドレスが、`call` と `ret` によってどう扱われるか理解できた。

次は STEP 6-7「関数呼び出し前後のスタック変化」に進める。

## **STEP 6-7：関数呼び出し前後のスタック変化**

ここでは、`call` と `ret` の間でスタックがどう変化するかを追う。

前の実習で確認した内容：

- `call`：戻りアドレスをスタックに積み、RSPを8減らす
- `ret`：スタック先頭の戻りアドレスをRIPに戻し、RSPを8増やす

今回は **printf呼び出しの前後で、RSPとスタックの中身を比較** する。

### **① ブレークポイントを整理**

まず、GDBで次を実行。

```
info breakpoints
```

出力を貼ってほしい。残っているブレークポイントを整理してから進める。
```
(gdb) info breakpoints 
Num     Type           Disp Enb Address            What
1       breakpoint     keep y   0x0000555555555141 in main at gdb_test.c:4
        breakpoint already hit 1 time
2       breakpoint     keep y   0x000055555555516e in main at gdb_test.c:8
        breakpoint already hit 1 time
3       breakpoint     keep y   0x0000555555555179 in main at gdb_test.c:11
        breakpoint already hit 1 time
```

ブレークポイントは3つ残っている。今回は一度すべて削除して、必要な場所だけ設定し直す。

### **② ブレークポイントを全削除**

```
delete breakpoints
```

確認：

```
info breakpoints
```

`No breakpoints or watchpoints.` と表示されればOK。

```
(gdb) info breakpoints 
No breakpoints, watchpoints, tracepoints, or catchpoints.
```

次に `main` の先頭から再開する。

```
(gdb) info registers rsp rbp rip
rsp            0x7fffffffd8e0      0x7fffffffd8e0
rbp            0x7fffffffd8f0      0x7fffffffd8f0
rip            0x555555555141      0x555555555141 <main+8>
(gdb) x/4gx $rsp
0x7fffffffd8e0: 0x0000000000000000      0x0000000000000000
0x7fffffffd8f0: 0x00007fffffffda18      0x00007ffff7dcefba
```

これが `main` 実行中、`printf` 呼び出し前のスタック状態。

| 項目        | 値                    |
| --------- | -------------------- |
| RSP       | `0x7fffffffd8e0`     |
| RBP       | `0x7fffffffd8f0`     |
| RIP       | `0x555555555141`     |
| `[RBP]`   | `0x00007fffffffda18` |
| `[RBP+8]` | `0x00007ffff7dcefba` |

### **④ printf呼び出し直前まで進める**

`printf` の `call` 命令にブレークポイントを設定する。

```
break *0x55555555516e
continue
```

停止したら、次を実行。

```
info registers rsp rbp rip
x/4gx $rsp
```

ここではまだ `call` は実行されていない。

**③の状態と④の状態を比較して、関数呼び出し直前までにスタックがどう変化したか**を確認する。

```
(gdb) break *0x55555555516e
Breakpoint 5 at 0x55555555516e: file gdb_test.c, line 8.
(gdb) continue
Continuing.

Breakpoint 5, 0x000055555555516e in main () at gdb_test.c:8
8               printf("Result: %d\n", c);
(gdb) info registers rsp rbp rip
rsp            0x7fffffffd8e0      0x7fffffffd8e0
rbp            0x7fffffffd8f0      0x7fffffffd8f0
rip            0x55555555516e      0x55555555516e <main+53>
(gdb) x/4gx $rsp
0x7fffffffd8e0: 0x0000001e00000000      0x0000000a00000014
0x7fffffffd8f0: 0x00007fffffffda18      0x00007ffff7dcefba
```

ここまで正常。③と④を比較すると、**RSP・RBPは変化していない**。

ただし、スタック領域の中身は変わっている。

### **③と④の比較**

| 項目          | ③ main開始時   | ④ printf直前  |
| ----------- | ----------- | ----------- |
| RSP         | `0x...d8e0` | `0x...d8e0` |
| RBP         | `0x...d8f0` | `0x...d8f0` |
| RIP         | `0x...5141` | `0x...516e` |
| `[RBP-4]`   | 未確認         | 10          |
| `[RBP-8]`   | 未確認         | 20          |
| `[RBP-0xc]` | 未確認         | 30          |

`x/4gx` は8バイト単位で表示するため、次のように見える。

```
0x...d8e0: 0x0000001e00000000
0x...d8e8: 0x0000000a00000014
```

これはリトルエンディアンで格納された `c=30`、`b=20`、`a=10` の値。

### **⑤ call実行後の変化を確認**

いよいよ関数呼び出しを実行する。

```
stepi
```

続けて、

```
info registers rsp rbp rip
x/4gx $rsp
```

出力を貼ってほしい。

**注目点：RSPが8減少し、新しいスタックトップに戻りアドレスが格納されるはず。**

```
(gdb) stepi
0x0000555555555030 in printf@plt ()
(gdb) info registers rsp rbp rip
rsp            0x7fffffffd8d8      0x7fffffffd8d8
rbp            0x7fffffffd8f0      0x7fffffffd8f0
rip            0x555555555030      0x555555555030 <printf@plt>
(gdb) x/4gx $rsp
0x7fffffffd8d8: 0x0000555555555173      0x0000001e00000000
0x7fffffffd8e8: 0x0000000a00000014      0x00007fffffffda18
```

完璧。`call` によるスタックの変化を確認できた。

### **⑥ call前後の比較**

CALL実行前

```
RSP = 0x7fffffffd8e0
[RSP] = 0x0000001e00000000
```

CALL実行後

```
RSP = 0x7fffffffd8d8
[RSP] = 0x0000555555555173
```

確認できた変化

- RSP：`0x...d8e0` → `0x...d8d8`（8バイト減少）
- RIP：`main+53` → `printf@plt`
- `[RSP]`：戻りアドレス `0x555555555173`

`0x555555555173` は `call` の次の命令のアドレス。

### **スタックのイメージ**

```
        高位アドレス
  ┌─────────────────────┐
  │ saved RBP           │
  ├─────────────────────┤
  │ a = 10              │
  ├─────────────────────┤
  │ b = 20              │
  ├─────────────────────┤
  │ c = 30              │
  ├─────────────────────┤
  │ 戻りアドレス        │ ← RSP
  │ 0x555555555173      │
  └─────────────────────┘
        低位アドレス
```

※概念図。実際の配置はアドレス順に対応させている。

### **⑦ 次の確認**

`printf` の処理を完了させる。

```
continue
```

`Result: 30` が表示され、プログラムが終了したことを確認してほしい。

これで関数呼び出しから復帰までの一連の流れを締めくくる。

```
(gdb) continue
Continuing.
Result: 30
[Inferior 1 (process 1195654) exited normally]
```

関数呼び出し前後のスタック変化を確認できた。

今回の実習で確認した流れを整理する。

![[Pasted image 20261221120644.png]]
