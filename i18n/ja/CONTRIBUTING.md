# Reclassified の開発に参加する

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CONTRIBUTING.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CONTRIBUTING.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CONTRIBUTING.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CONTRIBUTING.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CONTRIBUTING.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CONTRIBUTING.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CONTRIBUTING.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CONTRIBUTING.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#はじめに"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;ガイド一覧</a> › <a href="docs/README.md#プロジェクト資料">🛠️ 貢献する方法</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · ファイルとビルド手順

SDK の引数を使ったローカルテストで、全 4 地域の選択、不正な入力の処理、プロフィールの分離、更新データ 1.02 を適用した PCSB00232 の起動を確認しました。カタログからのインストールは未検証です。

変更内容、対象バージョン、問題の再現手順、テスト結果を記載してください。生成ファイル、プロフィール、認証情報、ゲームデータはパッチに含めないでください。

src にはランチャー、再コンパイラー、ランタイムのソースがあります。完全なビルドには別途依存関係とローカルファイルが必要です。ゲーム、システムソフトウェア、鍵は含まれません。

開発版 0.0.2 のビルドには、リソースとコンパイル済みの実行ファイルを含む Windows 版 0.0.1 のオリジナル ZIP も必要です。

[RecompLauncher](https://recomplauncher.com/sdk) で Reclassified 0.0.2 の **Easy Setup** を開き、ゲーム本編のフォルダーを選びます。同じ地域のアップデート 1.02 のフォルダーと、PS Vita の公式システムソフトウェア 3.74 も任意で指定できます。システムソフトウェアには、未変更の PUP ファイルか検証済みのシステムフォルダーを使います。

インポートの完了を確認してください。RecompLauncher は準備時に選択したファイルを一度だけ取り込みます。**Play** を選ぶと Reclassified が開きます。システムソフトウェアを省略した場合は、ここで追加します。シェーダーを準備してからゲームを開始します。

RecompLauncher をインストールしなくても Reclassified.exe を直接起動できます。直接起動した場合や **Skip Easy Setup** を選んだ場合は、ゲームのセットアップでファイルを手動で取り込みます。Reclassified で RecompLauncher のインストール先を指定する必要はありません。

インポートの完了を確認したら、ゲームはライブラリに保存されています。起動に元のコピーは不要です。インストール先の外にある元のゲームファイルやゲームイメージは削除できます。再インストール用のバックアップは保管してください。

Reclassified のインストールフォルダーはデータを含めて丸ごと保管してください。直接起動では `Data`、[RecompLauncher](https://recomplauncher.com/sdk) 経由では `recompdata` にデータが保存されます。プロフィールは自動で移行されません。

**ローカルビルドをテストする開発者向けの手順です。**RecompLauncher の Settings → Developers で Developer tools を有効にします。Add a build で Reclassified.exe と recomplauncher.json が入った出力フォルダーを選びます。

[RecompLauncher](https://recomplauncher.com/sdk) のカタログへの掲載は未確認です。

Reclassified 独自のコードとドキュメントの自動化ツールには [GPL-3.0-only](../../LICENSE) が適用されます。第三者のコンポーネントにはそれぞれのライセンスが適用されます。ゲーム、システムソフトウェア、画像、商標に関する権利は付与されません。

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🚀 **<a href="../../docs/guide/ja.md#01-概要と使い方">01 概要と使い方</a>** — <a href="../../docs/guide/ja.md#不具合の調査と報告">不具合の調査と報告</a>
- ⚖️ **<a href="../../docs/guide/ja.md#09-権利と条件">09 権利と条件</a>** — <a href="../../docs/guide/ja.md#費用をかけずに協力する方法と金銭的な支援">費用をかけずに協力する方法と金銭的な支援</a> · <a href="../../docs/guide/ja.md#報告動画追加コンテンツ">報告、動画、追加コンテンツ</a>

</details>

[概要](README.md) · [テスト履歴](CHANGELOG.md)

## 協力するには

📝 [ドキュメントへの意見](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · 🔒 [セキュリティポリシー](SECURITY.md) · 🗺️ [開発ロードマップ](docs/ROADMAP.md)

説明の不足、互換性一覧の誤り、リンク切れは Issues → New issue から英語で報告してください。まず既存の報告を検索してください。

> [!CAUTION]
> 🔒 脆弱性を見つけた場合は、まず開発者に非公開の連絡方法を問い合わせてください。公開の Issue やディスカッションに機密情報を書き込まないでください。 [支払い時の注意](SECURITY.md#支払い時の注意)

該当箇所へのリンクを添え、問題点と修正案を記載してください。互換性に関する質問では、タイトル ID とバージョンだけを記載してください。ゲームファイル、キー、ファームウェア、プロフィール、個人情報が写ったスクリーンショット、機密情報を除去していないログはアップロードしないでください。

ドキュメントのプルリクエストでは相対リンクを使い、概要とロードマップの内容を一致させ、スマートフォンと PC で README の表示を確認してください。確認済みの結果と今後の対応予定は区別してください。

## コードを書かずに不具合を確認する

**ポータブル版 0.0.1 · 2026年12月31日** · 新しいフォルダーで初めて起動したときと、同じプロフィールで再起動したときの動作を比較します。フォルダーの移動後に、言語設定、アバター、ゲームの進行状況が保持されているか確認してください。

📦 [インストール手順](docs/Installation.md) · 🛟 [起動時のトラブル対処](SUPPORT.md)

[未解決の不具合](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug)から確認します。ビルドの利用を許可されている場合は、元の報告でエディション、バージョン、シーンを正確に確認してください。データが失われるおそれのある手順は省き、元のスレッドに次のいずれかの結果を返信してください。

| 結果 | 追記する内容 |
| --- | --- |
| 再現した | ビルド、タイトル ID、ゲームのバージョン、試行回数、最初に確認できた違い |
| 再現しなかった | 上記の情報に加え、設定やハードウェアに違いがあればその内容 |
| テストできなかった | 報告内容を明確にできる場合に限り、テストできなかった理由を記載 |

1 回再現しなかっただけでは修正済みとは判断できません。ドキュメントの変更や今後のパッチに関するプルリクエストでは、該当する Issue 番号を明記してください。[報告ガイド](docs/Reports.md)をご覧ください。

## 報告と提案の分類と優先順位付け

想定外の動作には bug、新機能には enhancement、ガイドには documentation のラベルを使います。重複した報告をまとめる前に[すべての報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue)を確認してください。コメントが多い提案でも自動的に開発予定には入りません。修正が取り込まれたら、対象ビルドとテスト条件を[テスト履歴](CHANGELOG.md)に記録してください。

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub の自動生成リリースノートでは、マージ済みプルリクエストがそれぞれに付いたラベルごとに分類されます。Issue とプルリクエストの両方に該当するラベルを付けてください。複数の分類にまたがる変更では、ユーザーへの主な影響を基準に選びます。非公開テストの結果と一般公開版についての説明は区別してください。

## 報告の絞り込み条件を準備する

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub が付けられるのは既存のラベルだけです。メンテナーは既定のブランチで Actions → Prepare issue labels → Run workflow を開き、Preview を選択したまま実行できます。概要には既存のラベルと不足しているラベルが一覧表示されます。Preview の権限は読み取り専用です。

不足しているラベルを追加するには、手動で別途実行する際に Create missing を選びます。このモードには Issues への書き込み権限が必要です。既存のラベルの名前や色の変更、ラベルの削除、過去の Issue の変更は行いません。途中で停止した場合は、再試行の前にもう一度プレビューしてください。プレイヤーが報告を投稿してもワークフローは実行されません。

Actions を利用できない場合は、[ラベル一覧](../../.github/labels.py)を基に不足しているラベルを手動で作成してください。これらのラベルがなくても、プレイヤーは[タイトルや症状で報告を検索](docs/Reports.md#既存の報告を探す)できます。

## ドキュメントの変更を確認する

| <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub でのレビュー | 確認事項 |
| --- | --- |
| 📝 **Files changed** | 表現と変更範囲を確認します。自動生成されたチェックリストについては、出力と併せて[生成スクリプト](../../.github/setup_cards.py)も確認します。 |
| 👁️ **Markdown の表示結果** | 変更を提案しているブランチでファイルを開きます。編集したセクションを一つずつ展開し、表、リスト、コードブロックが意図した位置で終わっているか確認してください。 |
| 🔗 **読者の操作手順** | [ガイド一覧](docs/README.md)から編集したリンクをたどり、ページ上部のリンクで戻ってください。報告フォームでは、リンク先のガイドと選択肢の正確な名称を確認します。 |
| 🌐 **ランチャーの翻訳** | セクションと目的を基に[「情報」の該当トピック](docs/Information.md#セクション)を特定します。前提条件、注意事項、バージョン番号、手順が全 8 言語で一致することを確認してください。8 言語すべてのガイドを更新し、各言語の画面に表示されるメニュー名を使います。 |

特定の表示条件に関係する修正では、確認したページ、セクション、画面幅を記載してください。個人情報を含むスクリーンショットは添付しないでください。

プルリクエストの Checks タブを開き、Documentation checks を確認します。このジョブは相対パス、見出し、コンポーネントのライセンス表記へのリンクを検証します。記載されたファームウェア要件、報告フォームへのリンク、全 24 種類のオフラインセットアップキットと各 <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 マニフェストも対象です。メンテナーは既定のブランチで Actions から実行することもできます。合格しても、ゲームの動作、外部サイト、ライセンス条件までは確認できません。

## 検索用の表を管理する

[Compatibility.csv](docs/Compatibility.csv) は README と同じエディション順にし、各エディションの基本版を先に記載します。検証結果を変更するたびに[エディションガイド](docs/Editions.md)も更新します。「パッケージ」「ランチャーのテスト」「プレイ時の到達記録」の各列は独立して扱います。起動を記録する前に、選択された実行ファイル、ゲームセッション、同じプロフィールへの復帰を確認します。ミッションを記録するのは実際のプレイを確認した場合だけです。ドキュメントのワークフローでは 8 行をガイドと照合し、6 つのランタイムグループを検証します。

[Settings.csv](docs/Settings.csv) には 1 行につき 1 つの作業を記載し、プレイヤーが検索しそうな語句、メニュー、具体的な操作を 1 つ含めます。カンマを含むフィールドは引用符で囲んでください。キーの重複、不完全な行、表計算ソフトの数式として扱われる先頭文字があると、ワークフローでエラーになります。説明を変更する前にランチャーで実際の設定を確認してください。

## セットアップ手順の記載を統一する

[8 つのチェックリスト](docs/Setup.md)は互換性一覧と[チェックリスト生成スクリプト](../../.github/setup_cards.py)から作成されます。元のデータの変更を確認したら、リポジトリのルートで次のコマンドを実行し、更新したガイドを同じプルリクエストに含めてください。

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

ガイドが古いとドキュメント検証ジョブは失敗します。[手動実行ワークフロー](../../.github/workflows/setup.yml)にはタイトル ID、バージョン、インポート形式を指定します。アーカイブの場合は展開後のバイト数を任意で入力すると、概要とチェックリストに[必要な一時領域の目安](docs/Installation.md#アーカイブの展開に必要な空き容量を確認する)が追加されます。上限 8 GiB と予備容量 256 MiB はインポート機能の設定と一致させてください。生成物には 4 ファイルだけが含まれ、保持期間は 7 日として要求されます。<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 値の対象は ZIP 内の未編集ファイルです。どちらのジョブにもゲーム、ファームウェア、ユーザープロフィールは不要です。

## ディスカッションフォーム

[コミュニティガイド](docs/Community.md)から <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions の 3 つのカテゴリーに移動できます。フォームを有効にするには Discussions を有効にし、Q&A は質問と回答形式、Ideas と Show and tell は自由討論形式に設定してください。各カテゴリーの URL スラッグは既定のブランチのテンプレートファイル名と一致させます。テンプレート自体はカテゴリーを作成しません。

リポジトリ名やカテゴリーのスラッグが変わったら、リンクと報告フォームの選択画面を併せて更新してください。ドキュメントの検証ではローカルのリンク先を確認します。公開後に <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub で実際のフォームを確認してください。

## コミュニティ

[報告の書式](docs/Community.md) · [性能テストの方法](docs/Performance.md)

まず <a href="https://github.com/VasyanVC/Reclassified/issues"><picture><img src="../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues</a> で同様の報告を検索してください。新規の報告にはランチャーとゲームのバージョン、タイトル ID、再現手順、期待した結果、実際の結果を記載してください。セーブデータ、個人情報、キー、ゲームファイルは添付しないでください。

### Boostyでの支援

支援は任意です。[月額支援](https://boosty.to/vasyanvc)や[単発の寄付](https://boosty.to/vasyanvc/donate)の有無にかかわらず、利用できる機能、更新、ビルドは同じです。 一覧は一般に公開されます。公開してもよいニックネームを選んでください。領収書や決済情報は公開しないでください。最新の料金は<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boostyでご確認ください。

🔐 **一覧の更新権限** · 一覧は誰でも閲覧、ダウンロードできます。元のファイルを編集できるのは開発者アカウントの所有者だけです。 [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;公式の一覧 · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[支援者一覧](docs/Projects.md#支援者一覧) · [<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;月額支援 ↗](https://boosty.to/vasyanvc) · [₽ 1 回限りの寄付 ↗](https://boosty.to/vasyanvc/donate) · [支払い時の注意](SECURITY.md#支払い時の注意)

## 情報源と AI による支援

再利用した素材の出典を明記し、入手元と利用条件へのリンクを添えてください。AI を使った場合はツール名、対象ファイル、自分で確認した内容を記載します。未検証の手順も明記してください。非公開のプロンプト、認証情報、ゲームデータは含めないでください。[貢献の手引き](docs/AI.md#ai-を活用してプロジェクトに貢献する)をご覧ください。
