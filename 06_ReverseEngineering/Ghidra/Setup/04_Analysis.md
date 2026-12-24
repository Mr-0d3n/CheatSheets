
## **Step ：バイナリのインポート**

1. Ghidraの `SampleProject` を開く
2. メニューの **File → Import File**
3. 以下のファイルを指定する。

```plaintext
~/GhidraLab/sample
```

4. Import Fileウィンドウが表示される
5. 以下を確認する。

| 項目       | 期待値       |
| -------- | --------- |
| Format   | ELF       |
| Language | x86:LE:64 |
| Compiler | gcc系      |

6\. OKを押す

インポートが完了したら、Project Windowに `sample` が追加される。
![[Pasted image 20261224220824.png]]

![[Pasted image 20261224220943.png]]

