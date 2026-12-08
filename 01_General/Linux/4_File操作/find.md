

### find

```bash
find / -name ファイル名
```

```zsh
find /home/kevin /home/alice -name test -type f
```

```zsh
find ./ -type f -name '*.md' -print
```

見つかったファイルを削除
```zsh
find ./ -type f -name '*.md' -delete
```

```zsh
find ./ -type f -name 'metadata.json' -delete 2>/dev/null
```

