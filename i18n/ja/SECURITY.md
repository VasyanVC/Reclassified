# セキュリティポリシー

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/SECURITY.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../SECURITY.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/SECURITY.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/SECURITY.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/SECURITY.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/SECURITY.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/SECURITY.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="SECURITY.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#はじめに"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;ガイド一覧</a> › <a href="docs/README.md#プロジェクト資料">🔒 セキュリティ</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

Reclassified のインストールフォルダーはデータを含めて丸ごと保管してください。直接起動では `Data`、[RecompLauncher](https://recomplauncher.com/sdk) 経由では `recompdata` にデータが保存されます。プロフィールは自動で移行されません。

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- ⚙️ **<a href="../../docs/guide/ja.md#08-技術とデータ">08 技術とデータ</a>** — <a href="../../docs/guide/ja.md#証明書デジタル署名ファイル検証">証明書、デジタル署名、ファイル検証</a> · <a href="../../docs/guide/ja.md#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a> · <a href="../../docs/guide/ja.md#更新ダウンロード外部サイト">更新、ダウンロード、外部サイト</a>
- ⚖️ **<a href="../../docs/guide/ja.md#09-権利と条件">09 権利と条件</a>** — <a href="../../docs/guide/ja.md#リリースソースコードおよびサードパーティのランチャー">リリース、ソースコードおよびサードパーティのランチャー</a>

</details>

<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1 · 2026年12月31日 · <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · [リリース](https://github.com/VasyanVC/Reclassified/releases)

リポジトリのアーカイブにはソースコードとドキュメントが含まれます。実行可能なランチャーは [Releases](https://github.com/VasyanVC/Reclassified/releases) からダウンロードしてください。

## 報告に含める情報

**ポータブル版 0.0.1** · ビルド番号、<a href="https://www.microsoft.com/windows/"><picture><img src="docs/../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> のバージョン、ゲームのエディション、最後に成功した手順を記載してください。<code>Data</code> フォルダーには個人のプロフィール、セーブデータ、ゲームファイルが含まれる場合があるため、添付しないでください。

📦 [インストール手順](docs/Installation.md) · 🛟 [起動時のトラブル対処](SUPPORT.md)

🔒 脆弱性を見つけた場合は、まず開発者に非公開の連絡方法を問い合わせてください。公開の Issue やディスカッションに機密情報を書き込まないでください。

> 脆弱性の悪用手順、キー、個人情報、ダンプ、ゲームファイル、ファームウェア、ログ全文は Issues や Discussions に投稿しないでください。

バージョン、該当する機能、想定される影響を記載してください。機密情報は非公開の連絡手段が確保できてから共有してください。通常の不具合は該当するサポートフォームから報告できます。

## 支払い時の注意

決済は<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boostyで行います。報告に領収書、パスワード、認証コードを添付しないでください。請求に関するお問い合わせは決済事業者にお願いします。

🔐 **一覧の更新権限** · 一覧は誰でも閲覧、ダウンロードできます。元のファイルを編集できるのは開発者アカウントの所有者だけです。 [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;公式の一覧 · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

ランチャーは開発者が指定したアドレスからのみ一覧を取得します。手元のコピーを編集しても、ほかのプレイヤーの表示には影響しません。

[支援者一覧](docs/Projects.md#支援者一覧) · [<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;月額支援 ↗](https://boosty.to/vasyanvc) · [₽ 1 回限りの寄付 ↗](https://boosty.to/vasyanvc/donate)

[一般的なサポート](SUPPORT.md)
