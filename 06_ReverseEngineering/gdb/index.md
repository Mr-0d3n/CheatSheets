
# GDBの基本的なコマンド


## 起動

```bash
gdb ./program
```

### 実行中プロセスへ接続

```bash
gdb -p PID
```

## 実行

### プログラム開始

```gdb
run
```

### 引数付き実行

```gdb
run arg1 arg2
```

### 再実行

```gdb
run
```

## ブレークポイント

### mainで停止

```gdb
break main
```

### 関数で停止

```gdb
break function_name
```

### 行番号で停止

```gdb
break 123
```

### ブレークポイント一覧

```gdb
info breakpoints
```

### ブレークポイント削除

```gdb
delete 1
```

### 全削除

```gdb
delete
```

### ステップ実行
### 関数内部に入る

```gdb
step
```

または

```gdb
s
```

### 関数内部に入らない

```gdb
next
```

または

```gdb
n
```

### 関数終了まで実行

```gdb
finish
```

### 次のブレークポイントまで実行

```gdb
continue
```

または

```gdb
c
```

### 命令単位で実行（REで重要）

```gdb
stepi
```

または

```gdb
si
```

### 命令単位で実行（関数に入らない）

```gdb
nexti
```

または

```gdb
ni
```

## 変数確認
### 変数表示

```gdb
print variable
```

### 例

```gdb
print count
```

### 16進表示

```gdb
p/x variable
```

### アドレス表示

```gdb
p &variable
```
---
## レジスタ確認
### 全レジスタ表示

```gdb
info registers
```

### RIP

```gdb
p/x $rip
```

### RSP

```gdb
p/x $rsp
```

### RAX

```gdb
p/x $rax
```

## メモリ確認
### アドレス内容表示

```gdb
x ADDRESS
```

### 例

```gdb
x 0x404000
```

### 16バイトを16進表示

```gdb
x/16xb 0x404000
```

### 8個の整数表示

```gdb
x/8dw 0x404000
```

### 文字列表示

```gdb
x/s 0x404000
```

### RIP周辺の命令表示

```gdb
x/20i $rip
```

### スタック確認

```gdb
x/64xb $rsp
```

---
## スタック解析
### コールスタック表示

```gdb
backtrace
```

または

```gdb
bt
```

### フレーム移動

```gdb
frame 1
```

### ローカル変数表示

```gdb
info locals
```

### 引数表示

```gdb
info args
```
---
## アセンブリ解析
### 現在の関数を逆アセンブル

```gdb
disassemble
```

### main関数を逆アセンブル

```gdb
disassemble main
```

### Intel記法へ変更

```gdb
set disassembly-flavor intel
```

### 関数一覧

```gdb
info functions
```

### 現在実行位置確認

```gdb
x/10i $rip
```
---
## 値の変更
### 変数変更

```gdb
set variable count=100
```

### レジスタ変更

```gdb
set $rax=0
```

### メモリ書き換え

```gdb
set *(int*)0x404000=1
```

## TUIモード
### ソース表示

```gdb
layout src
```

### アセンブリ表示

```gdb
layout asm
```

### 分割表示

```gdb
layout split
```

### レジスタ表示

```gdb
layout regs
```

### TUI終了

```gdb
Ctrl + X → A
```


## CTF・リバースエンジニアリングでよく使う流れ

```bash
gdb ./chall

set disassembly-flavor intel

break main
run

info functions
disassemble main

info registers
x/20i $rip

x/64xb $rsp
x/s $rdi

ni
ni
si

bt
```

## 最重要コマンド（まず覚える）

| コマンド | 用途 |
|----------|------|
| `run` | 実行 |
| `break` | ブレークポイント |
| `continue` | 続行 |
| `ni` | 命令単位実行 |
| `si` | 命令単位実行（関数に入る） |
| `x` | メモリ表示 |
| `info registers` | レジスタ確認 |
| `disassemble` | 逆アセンブル |
| `bt` | コールスタック確認 |
