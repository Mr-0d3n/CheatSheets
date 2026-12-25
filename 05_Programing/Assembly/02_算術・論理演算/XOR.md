`XOR RAX, RAX` は、**RAXレジスタを0にする命令**。

```asm
XOR RAX, RAX
```

XOR（排他的論理和）は、同じビット同士なら結果が0になる。

| RAX | RAX | 結果 |
| --- | --- | -- |
| 0   | 0   | 0  |
| 1   | 1   | 0  |

そのため、RAXの全ビットが0になる。

```plaintext
RAX = 0x0000000000000000
```

### **今回の関数では何を意味する？**

```asm
CALL GetSystemTimeAsFileTime
CALL GetCurrentProcessId
CALL GetTickCount64
XOR  RAX,RAX
RET
```

ここで注目したいのは、最後の2命令。

```asm
XOR RAX,RAX
RET
```

Windows x64では、整数型の戻り値は通常RAXで返す。

つまり、この関数は **戻り値として0を返している** と読める。

Decompilerでは、

```c
return 0;
```

と表示されていた。

これが、

```asm
XOR RAX,RAX
RET
```

に対応している。

