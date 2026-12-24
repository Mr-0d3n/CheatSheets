ここから実際のリバースエンジニアリングに入る。


GhidraのCodeBrowserで以下を確認する。

1. 左側の **Symbol Tree** を探す
2. `Functions` を展開
3. `main` を探す
4. `main` をダブルクリック

![[Pasted image 20261224221257.png]]
- Symbol Tree：関数やシンボルの一覧

中央のListing画面にアセンブリが表示されるはず。
![[Pasted image 20261224221542.png]]
- Listing：機械語をアセンブリ形式で表示

次に、右側または下側の **Decompiler** ウィンドウを確認する。
![[Pasted image 20261224221531.png]]
- Decompiler：アセンブリから疑似Cコードを生成

