---
title: gh
---
# gh

---

## Summary

GitHub の操作をコマンドラインから行うツール

---

## Delete Deploy log

1. auth login
2. script execute
3. check

### script

```zsh
for id in $(gh api repos/<USERNAME>/<RepoName>/deployments --jq '.[].id'); do
  echo "Processing deployment $id"

  gh api \
    repos/<USERNAME>/<RepoName>/deployments/$id/statuses \
    -f state=inactive

  gh api \
    -X DELETE \
    repos/<USERNAME>/<RepoName>/deployments/$id
done
```


### check command

```zsh
gh api repos/Dr-Hakas3/CheatSheets/deployments
```

## リモートリポジトリの削除

```zsh
gh repo delete JohnDoe/CheatSheets
```


## リモートリポジトリの作成

```zsh
gh repo create JohnDoe/CheatSheets --public
```