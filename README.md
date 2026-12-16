# AtCoder

AtCoder（主に ABC）で解いたコードの保管庫です。

## 構成

- `template.cpp` — コンテスト用の雛形
- `abcXXX/` — コンテストごとのフォルダ
  - `A.cpp`, `B.cpp`, ... — 問題ごとのコード
  - `README.md` — 結果と、解説を読んで学んだ点のメモ
- `daily-training/` — Daily Training の日付ログ（形式はフォルダ内の README 参照）

## 整理のルール

- コードは常に出題元コンテストのフォルダに置く（例：ABC 200 の D 問題は `abc200/D.cpp`）。
- AtCoder Problems で解いた過去問も同じフォルダに入れる。本番で解いたか練習で解いたかは、フォルダの `README.md` に1行メモする。
- Daily Training のコードも出題元のフォルダへ。`daily-training/` には日付ごとのログだけを置き、コードを二重に持たない。

## 使い方

1. コンテスト前に Sourcetree で **Pull**
2. 終了後にコードをフォルダへ置き、メモを書く
3. **Commit**（例: `ABC 487: 4 solves`）して **Push**

フォルダとファイルの作成には、作成用スクリプトが使えます。

Windows（PowerShell）ではこちらです。

```powershell
.\new_problem.bat abc487 a..e   # abc487\ フォルダと A.cpp〜E.cpp を作成
.\new_problem.bat abc487 f      # 不足分だけ追加（既存ファイルは上書きしません）
```

Git Bash / MSYS2 では `bash new_problem.sh abc487 a..e` でも同じことができます。

※ コードの公開はコンテスト終了後に行います。

## 結果

| Contest | Solved | Performance | Rating |
|---|---|---|---|
| ABC 485 | 5 (A–E) | 1372 | 990 → 1035 |
| ABC 486 | 4 (A–D) | 1041 | 1035 → 1035 |
| AWC 211 | 4 (A–D) | — | — |
| AWC 214 | 5 (A–E) | — | — |
| ABC 487（Unrated） | — | — | 1035 → 1035 |
| ABC 488 | 3 (A–C) | 984 | 1035 → 1030 |
