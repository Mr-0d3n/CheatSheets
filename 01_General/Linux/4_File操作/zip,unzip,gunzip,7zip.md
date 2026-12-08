
<summary>zip,unzip,gunzip,7zip</summary>
# 圧縮・解凍

#### .zip

##### 圧縮

```bash
zip archive.zip file.txt
```

##### 解凍

```bash
unzip test.zip
```



#### .gz

##### 圧縮

```bash
# .gzの圧縮コマンドがありませんでしたので、必要であれば追記してください。
```

##### 解凍

```bash
gzip -d file.gz
```

#### 7zip
# 7-Zip コマンドチートシート

## 圧縮

### 単一ファイル

```bash
7z a archive.7z file.txt
```

### 複数ファイル

```bash
7z a archive.7z file1.txt file2.txt
```

### ディレクトリごと圧縮

```bash
7z a archive.7z mydir/
```

---

## 展開

### 現在のディレクトリへ展開

```bash
7z x archive.7z
```

### 別ディレクトリへ展開

```bash
7z x archive.7z -ooutput
```

> `-o` とディレクトリ名の間にスペースを入れない

---

## アーカイブ内容確認

```bash
7z l archive.7z
```

---

## 整合性チェック

```bash
7z t archive.7z
```

---

## パスワード付き圧縮

### パスワード設定

```bash
7z a archive.7z mydir -pMyPassword
```

### ファイル名も暗号化

```bash
7z a archive.7z mydir -pMyPassword -mhe=on
```

---

## ZIP形式で圧縮

```bash
7z a -tzip archive.zip mydir/
```

---

## 圧縮率指定

### 最大圧縮

```bash
7z a archive.7z mydir/ -mx=9
```

| オプション | 説明 |
|------------|------|
| `-mx=0` | 無圧縮 |
| `-mx=1` | 最速 |
| `-mx=5` | 標準 |
| `-mx=9` | 最大圧縮 |

---

## 分割圧縮

### 2GBごとに分割

```bash
7z a backup.7z bigdir/ -v2g
```

生成例:

```text
backup.7z.001
backup.7z.002
backup.7z.003
...
```

---

## Linuxでよく使う例

### ログをまとめる

```bash
7z a logs.7z *.log
```

### 日付付きバックアップ

```bash
7z a backup_$(date +%F).7z /home/kali/Documents/
```

---

## インストール確認

```bash
which 7z
```

インストールされていない場合:

```bash
sudo apt install p7zip-full
```

---

## よく使うオプション一覧

| オプション | 説明 |
|------------|------|
| `a` | 圧縮（Add） |
| `x` | 展開（フォルダ構造維持） |
| `e` | 展開（フォルダ構造無視） |
| `l` | 一覧表示 |
| `t` | テスト |
| `-oDIR` | 展開先指定 |
| `-pPASS` | パスワード指定 |
| `-mhe=on` | ファイル名暗号化 |
| `-mx=9` | 最大圧縮 |
| `-v2g` | 2GBごとに分割 |
| `-tzip` | ZIP形式で作成 |

## 覚えておくと便利な3つ

```bash
# 圧縮
7z a archive.7z dir/

# 展開
7z x archive.7z

# 中身確認
7z l archive.7z
```



### tar
#### 圧縮
```bash
tar -zvf archive_name.tar /path/to/directory_or_files
```
#### 解凍
```bash
tar -xvf archive_name.tar.gz /path/to/directory_or_files
```
#### .tar.gz

##### 圧縮

```bash
tar -zcvf xxxx.tar.gz directory
```

##### 解凍

```bash
tar -xzvf filename.tar.gz
```

#### .tar.bz2
##### 圧縮
```bash
tar -jcvf xxxx.tar.bz2 directory
```
##### 解凍
```bash
tar -jxvf xxxx.tar.bz2
```



```zsh
sudo find / -type f -size +500M 2>/dev/null | xargs ls -lh
```