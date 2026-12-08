
<summary>df,du</summary>
## HDDの使用状況
### df
```bash
df -h
```
## 特定のディレクトリの確認
### du

```bash
du -sh /home
```

### xargs

```zsh
sudo find / -type f -size +500M 2>/dev/null | xargs ls -lh
```

