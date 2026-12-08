


#### 標準入力からバックスラッシュを削除
```bash
echo "User\\Name" | sed 's/User\\//g'
```
このコマンドを実行すると、「UserName」が出力されます。

#### ファイル内の「User」からバックスラッシュを削除

```bash

sed 's/User\\//g' inputfile.txt > outputfile.txt
```
#### awkとの組み合わせ

```bash
 awk '{print $3}' users.txt| sed 's/User\\//g'  > username.txt
```

# wordlist + !!!

```zsh
sed 's/$/!!!/' rockyou.txt > mask_word.txt
```

![[assets/images/Pasted image 20260502140113.png]]
# ABC123 + wordlist

```zsh
sed 's/^/ABC123/' rockyou.txt > word_mask.txt
```

![[assets/images/Pasted image 20260502140333.png]]

# ABC123 + wordlist + !!!

```zsh
sed 's/^/ABC123/' rockyou.txt | sed 's/$/!!!/' > rockyou_hybrid.txt
```

![[assets/images/Pasted image 20260502140450.png]]
