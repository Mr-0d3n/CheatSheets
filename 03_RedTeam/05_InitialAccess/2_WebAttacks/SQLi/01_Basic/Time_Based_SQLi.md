---
tags: [RedTeam, WebSecurity, SQLInjection, BlindSQLi]
aliases: [Time-Based Blind SQLi, Time-Based SQL Injection]
---
# Time-Based Blind SQL Injection

## 1. 概要

Time-Based Blind SQL Injectionは、条件に応じてデータベース側の処理時間を変化させ、その遅延を観測して条件の真偽や情報を推測する手法である。

通常のHTTP応答にSQLの実行結果が表示されない場合でも、応答時間の差から情報を推測できる。

## 2. 攻撃原理

SQL文に条件付きの遅延処理を組み込む。条件が真の場合だけ待機し、偽の場合は待機しないようにする。

```text
条件がTRUE  → 遅延処理を実行 → 応答が遅くなる
条件がFALSE → 遅延処理を実行しない → 通常時間で応答
```

観測するのはSQLの結果そのものではなく、処理時間の差である。

## 3. 成立条件

- SQL Injectionが成立し、注入したSQLが実行される
- 対象DBMSで遅延処理を実行できる
- 条件式と遅延処理を組み合わせられる注入位置である
- 応答時間の差がネットワーク遅延やサーバー負荷の揺らぎより十分大きい
- タイムアウトや非同期処理によって遅延が観測不能にならない

## 4. 検証手順

1. 通常リクエストを複数回送信し、基準応答時間を測定する
2. 対象DBMSに対応する遅延処理を使い、TRUE/FALSE条件をそれぞれ検証する
3. 各条件の応答時間を複数回測定する
4. 中央値や分布を比較し、差が再現するか確認する
5. 必要最小限のリクエストに留め、負荷やタイムアウトを監視する

## 5. ペイロード例

以下は、**文字列リテラル内に値が埋め込まれる注入位置**を想定した、隔離された検証環境向けの例である。

想定する元のSQL：

```sql
SELECT id, username
FROM users
WHERE username = '入力値'
```

### 5.1 MySQL

TRUE条件で5秒待機する例：

```sql
' AND IF(1=1, SLEEP(5), 0) -- -
```

FALSE条件では待機しない例：

```sql
' AND IF(1=2, SLEEP(5), 0) -- -
```

- `IF(condition, true_value, false_value)`：条件に応じて値を返す
- `SLEEP(5)`：5秒待機する
- `-- -`：元のSQL文の残りをコメントアウトする

### 5.2 Microsoft SQL Server

TRUE条件で5秒待機する例：

```sql
'; IF (1=1) WAITFOR DELAY '00:00:05' -- 
```

FALSE条件では待機しない例：

```sql
'; IF (1=2) WAITFOR DELAY '00:00:05' -- 
```

- `WAITFOR DELAY`：指定した時間だけ処理を待機させる
- `;`：元の文字列を閉じた後、別のSQL文を続ける
- `--`：元のSQL文の残りをコメントアウトする

この形式は、複数文の実行が許可されていることが前提となる。

### 5.3 PostgreSQL

TRUE条件で5秒待機する例：

```sql
' AND CASE WHEN (1=1) THEN (SELECT 1 FROM pg_sleep(5))=1 ELSE TRUE END -- 
```

FALSE条件では待機しない例：

```sql
' AND CASE WHEN (1=2) THEN (SELECT 1 FROM pg_sleep(5))=1 ELSE TRUE END -- 
```

- `pg_sleep(5)`：5秒待機する
- `CASE WHEN`：条件に応じて式を評価する
- `--`：元のSQL文の残りをコメントアウトする

注入位置や元のSQL構造によっては、括弧やコメントの位置などを調整する必要がある。

## 6. 実行結果の読み方

| 観測結果 | 解釈 |
|---|---|
| TRUE条件でのみ安定して遅延する | Time-Based SQLiが成立している可能性が高い |
| すべてのリクエストが遅い | サーバー負荷やネットワーク遅延の可能性 |
| 遅延が不安定 | ノイズ、タイムアウト、並列処理などの可能性 |
| 応答時間に差がない | 注入不成立、関数制限、遅延処理の遮断などの可能性 |

単発の遅延だけで脆弱性を断定しない。通常時の応答時間を測定し、TRUE/FALSEの差が繰り返し再現するか確認する。

## 7. 情報の推測

条件式を変えることで、データの内容を段階的に推測できる。例えば、文字列の長さや特定位置の文字が条件に一致するかを判定する。

この方法は、1回のリクエストで得られる情報が少ない。大量の条件判定が必要になる場合があるため、検証ではリクエスト数と遅延時間を必要最小限にする。

## 8. DBMS・環境による違い

| DBMS | 遅延処理の例 |
|---|---|
| MySQL | `SLEEP()` |
| Microsoft SQL Server | `WAITFOR DELAY` |
| PostgreSQL | `pg_sleep()` |
| Oracle | 利用可能なパッケージ、権限、バージョンに依存 |

遅延処理の構文だけでなく、注入位置、複数文実行の可否、型、権限、アプリケーションのタイムアウトもDBMS・環境ごとに異なる。

## 9. 検知と防御

- パラメータ化クエリを使用する
- 不自然な遅延関数や条件付き待機処理をDB監査ログで監視する
- クエリ実行時間の異常値を監視する
- DBユーザーの権限を最小化する
- アプリケーション側に適切なタイムアウトとレート制限を設定する

## 10. 失敗時の確認

- 通常時の応答時間の分布
- ネットワーク遅延やサーバー負荷
- DB接続プールや非同期処理
- WAFやDB側の関数制限
- リクエストがDBまで到達しているか
- 注入位置が文字列・数値・括弧内のどこか
- 複数文実行が必要なペイロードの場合、その実行が許可されているか

## 11. 関連ページ

- [[Boolean_Based_SQLi|Boolean-Based SQLi]]
- [[Out_of_Band_SQLi|Out-of-Band SQLi]]
- [[03_RedTeam/05_InitialAccess/2_WebAttacks/SQLi/02_DBMS/MySQL|MySQL]]
- [[03_RedTeam/05_InitialAccess/2_WebAttacks/SQLi/02_DBMS/MSSQL|Microsoft SQL Server]]
- [[../02_DBMS/PostgreSQL|PostgreSQL]]
- [[03_RedTeam/05_InitialAccess/2_WebAttacks/SQLi/index|SQL Injection]]

## 12. 参考資料

- https://portswigger.net/web-security/sql-injection/blind
- https://dev.mysql.com/doc/refman/8.4/en/miscellaneous-functions.html
- https://www.postgresql.org/docs/current/functions-datetime.html
- https://learn.microsoft.com/en-us/sql/t-sql/language-elements/waitfor-transact-sql
