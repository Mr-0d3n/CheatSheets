---
title: File
---
# ファイルの中身の出力

## type

```cmd
type hoge.txt
```

## gc

```powershell
gc nsclient.ini
```

![[Pasted image 20261118163814.png]]

---
# ファイル探索

## PowerShell

ファイル名で検索

```powershell
Get-ChildItem -Path "C:\" -Filter "secret.txt" -File -Recurse
```

フルパスだけ表示

```powershell
Get-ChildItem -Path "C:\" -Filter "secret.txt" -File -Recurse | Select-Object -ExpandProperty FullName
```

ファイル内の文字列で検索

```powershell
Get-ChildItem -Path "C:\" -Filter "*.txt" -File -Recurse | Select-String -Pattern "秘密鍵"
```

## cmd

findstr
```c
C:\>tasklist | findstr CloudMe

# 除外
tasklist | findstr /V CloudMe
```

