---
level: Easy
OS: Windows
---
10.129.181.188

# Recon

```zsh
sudo nmap -Pn -p- -oN open-port_scan.txt --open 10.129.181.188 --min-rate=5000
```
![[Pasted image 20270101220026.png]]

## 80

devopsのvhostを探索
```zsh
for h in devops-portal devopsportal darkness-devops teamcity-darkness youtrack hub upsource space jetbrains buildserver ci-server; do
  printf "%-20s " "$h"
  curl -s -o /dev/null -w "%{http_code} %{size_download}\n" -H "Host: $h.darkness.htb" http://10.129.181.188/
done
```
![[Pasted image 20270101224051.png]]

```zsh
ffuf -u http://darkness.htb/ \
  -w /usr/share/wordlists/seclists/Discovery/DNS/n0kovo_subdomains.txt \
  -H "Host: FUZZ.darkness.htb" -mc all -ac
```
![[Pasted image 20270101234110.png]]
devops-portal

http://devops-portal.darkness.htb/login.html
![[Pasted image 20270101224529.png]]
