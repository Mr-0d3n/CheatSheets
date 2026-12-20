最終目標はOSEEなので、単にコマンドを暗記するのではなく、最終的には以下ができることを目指す。

- Cプログラムの実行状態を調べる
- レジスタの値を確認する
- メモリの内容を確認する
- スタックの構造を把握する
- アセンブリを1命令ずつ実行する
- 関数の呼び出しと戻りを追跡する
- 脆弱性の原因やエクスプロイトの動作を解析する

## **GDB学習ロードマップ**

1. **STEP 1：GDBの起動と基本操作**

   プログラムの起動、停止、終了、ヘルプ
2. **STEP 2：ブレークポイント**

   `break` / `info breakpoints` / `delete`
3. **STEP 3：ステップ実行**

   `run` / `next` / `step` / `continue`
4. **STEP 4：レジスタ解析**

   `info registers` / `print` / `display`
5. **STEP 5：メモリ解析**

   `x` / メモリのアドレス指定 / データ型
6. **STEP 6：スタック解析**

   `rsp` / `rbp` / `x/` / `backtrace`
7. **STEP 7：アセンブリ解析**

   `disassemble` / `layout asm` / `si` / `ni`
8. **STEP 8：関数と引数の追跡**

   calling convention / 引数 / 戻り値
9. **STEP 9：実践的な脆弱性解析**

   `Buffer Overflow` / `Format String` / `Pwn`
