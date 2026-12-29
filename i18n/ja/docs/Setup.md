# エディション別の初回起動

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Setup.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Setup.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Setup.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Setup.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Setup.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Setup.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Setup.md) **[<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](Setup.md)**

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#はじめに) › [ガイド一覧](README.md) › [🎮 初回起動](README.md#初回起動)</sub>

**内部 <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows バージョン。**パブリックゲームの実行はできません。法的に購入されたゲームと変更されていない<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUPを使用してください。3.74以降をターゲットとする。本バージョンは3.74のみとなります。PCにすべてのファイルを保存します。

[📦 インポート方法](#インポート方法) · [📋 オフラインチェックリスト](#チェックリストを-1-つにまとめる) · [🛟 セットアップのヘルプ](../SUPPORT.md#セットアップに関する報告)

## 手持ちのエディションを選ぶ

1.00で通常のプレイ作品。オフライン練習では、マッチング1.02アップデートが必要です。タイトルのIDにマッチし、ゲーム版の下にセルを選択し、チェックリストを開きます。[ゲーム言語](Editions.md#ゲームの対応言語を調べる)とファイル要件のIDを選択します。

| タイトル ID | エディション | ベース1.00 | 1.02の更新 |
| --- | --- | --- | --- |
| [PCSB00232](Editions.md#pcsb00232) | ロシアとポーランド | [🚀 起動](#pcsb00232-100) | [🎮 ミッション](#pcsb00232-102) |
| [PCSE00097](Editions.md#pcse00097) | <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;アメリカ合衆国 | [🚀 起動](#pcse00097-100) | [🚀 起動](#pcse00097-102) |
| [PCSB00213](Editions.md#pcsb00213) | <picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ヨーロッパ | [🚀 起動](#pcsb00213-100) | [🚀 起動](#pcsb00213-102) |
| [PCSG00135](Editions.md#pcsg00135) | <picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本 | [🚀 起動](#pcsg00135-100) | [🚀 起動](#pcsg00135-102) |

🚀 **起動** · スタートし、ランチャーに戻りました。ミッションカバレッジは不明です。<br>
🎮 **ミッション** · テスターがゲームプレイまで進みました。最後まで通してプレイできるかは未確認です。

<sub>[テストレコードを見る](Compatibility.csv) · [証拠を読む](Editions.md#結果の読み方) · [結果を共有する](Community.md#互換性テストの結果を共有する)</sub>

## インポート方法

- **フォルダー** — `sce_sys` が直下にあるゲームフォルダーを選びます。フォルダー構成は変えず、更新データは別のフォルダーに保存してください。
- **PKG** — サポートされているPKGファイルをインポートするためのパッケージを選択します。ベースとマッチングの更新をどちらかの順番で選択できます。ランチャーは、更新前にベースをインストールします。ZIPではPKGをラップする必要はありません。
- **アーカイブ** — このビルドでは ZIP、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR の展開に <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip（`C:/Program Files/7-Zip/7z.exe`）を使用します。アーカイブはエディションごとに分けてください。上限は 1 アーカイブあたり 50,000 項目、展開後の合計サイズは 8 GiB です。ライブラリ用の空き容量とは別に、一時ドライブに展開後のサイズと追加の 256 MiB を確保してください。入れ子のアーカイブはインポート前に個別に展開します。展開処理の制限時間は 5 分です。

コンテンツマネージャのバックアップは回復のためにあります。スタンドアローンパッチは、ベースゲームを置き換えることができません。サポートされているレイアウトを確認します。 · [サポートされているレイアウトを確認する](Installation.md#2-個人用のコピーを作成する)

## チェックリストを 1 つにまとめる

書き込みアクセスで、セットアップチェックリストを用意し、デフォルトのブランチでワークフローを実行します。タイトルID、バージョン、インポート形式を選択します。以下のチェックリストは、アクションアクセスなしでも機能します。 · [セットアップチェックリストを用意する](https://github.com/VasyanVC/Reclassified/actions/workflows/setup.yml)

**アーカイブのみ** · 必要に応じて、非圧縮サイズをバイトに入力します。最大19桁、先頭ゼロなし、セパレータなしで正の整数を入力します。たとえば、`3221225472`を3 GiBに入力します。サイズが8 GiBを超える場合、要約とオフラインのチェックリストは、スペース見積りの代わりに警告を表示します。フォルダとPKGのフィールドブランクを残します。実行中の値が見えます。パスを入力するか、ファイルをアップロードしないでください。 · [バイトの非圧縮サイズ](Installation.md#アーカイブの展開に必要な空き容量を確認する)

**結果報告?**まずは検索してください。以下のリンクは、あなたのエディションとバージョンでタイトルを提案します。フォームで確認し、symptomやtestシーンを追加します。ファイルを保存し、個人をログに記録します。[報告方法](Reports.md)。

<details><summary>オフラインファイルのダウンロードと検証</summary>

実行が成功すると、リポジトリアクセスの署名入りリーダーはアクションを開くことができます → セットアップチェックリストを用意し、そのタイトルの実行を選択 ID, バージョンとフォーマット, そして、それが期限切れ前にアーティファクトの下でZIPをダウンロード.遺物名には3つの選択肢がすべて含まれています。再生可能なバージョンは含まれていません。

ZIPを抽出します。テキストエディタでChecklist.mdを開き、Settings.csvを検索して、自分のノートにBug-report.txtを保存します。ファイルを編集する前にチェックします。<picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShellでは、抽出されたディレクトリから、次のコマンドを実行します。

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\Checklist.md, .\Bug-report.txt, .\Settings.csv
```

実行サマリーで同じファイル名で各値を比較します。手紙のケースは問題ありません。ローカルSHA256SUMS.txtはコンビニエンスコピーです。マッチはファイルの完全性だけをチェックします。編集前の値が異なる場合は、実行を確認し、再度ダウンロードしてください。ゲームファイル、ファームウェア、ログ、またはプロファイルのアーカイブをこのワークフローにアップロードしないでください。

</details>

## PCSB00232 1.00

ロシアとポーランド · ロシア語、ポーランド語

**必要なゲームファイル** · PCSB00232 のゲーム本編

通常の再生は1.00で動作します。オフラインの練習では、マッチング1.02アップデートが必要です。

**根拠** · パッケージ検証。 起動し、検証を戻します。 この組み合わせのためのGameplayは、未確認のままです。

1. 内部の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーで、ローカルプロファイルを作成または選択し、Gameセットアップを開きます。
2. 法的に購入したPCSB00232 1.00ベースゲームをインポートします。 インポート方法を選択します。 · [インポート方法の選択](#インポート方法)
3. バージョン 1.00 を起動する場合は、アップデートを選択しないでください。
4. Sonyから<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUPをダウンロードまたは選択してください。PUP を含めると、ランチャーが最初にインストールされます。このプロジェクトは3.74以降を対象としていますが、このバージョンは3.74のみを受け入れます。
5. 検出されたPCSB00232 1.00を確認します。ゲーム言語を選択し、チェックと適用を選択します。初期設定時、次は変更を加えます。何も変更されていない場合は、[チェック] を選択します。プロンプトが表示され、再生の下の任意のステップを見直した場合、シェーダーを準備します。

報告を検索 · [このバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.00%22) · [すべてのバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.00+%E2%80%94+) · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.00+%E2%80%94+)

[エディションの詳細](Editions.md#pcsb00232) · [PUP を検証](Installation.md#4-システムソフトウェアを設定する) · [バージョン変更](#手持ちのエディションを選ぶ) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

<details><summary>このバージョンの不具合報告をコピー</summary>

```text
[Bug] PCSB00232 1.00 — 問題を簡潔に記入してください

ビルドまたはおおよその日付：
シーンまたはメニューと直前の操作：
期待した結果：
実際の結果：
発生頻度または試行回数：
Windows のバージョン、機器、ドライバー（関係がある場合）：
以前に正常に動作していたビルド（分かる場合）：

問題が 1 回発生しただけでも報告できます。セーブデータを失うおそれのある操作は絶対に繰り返さないでください。
アカウント名、個人情報を含むパス、プロフィール、ログ、ゲームファイル、ファームウェアは含めないでください。
メモを報告フォームに貼り付ける前に内容を確認してください。
```

</details>

## PCSB00232 1.02

ロシアとポーランド · ロシア語、ポーランド語

**必要なゲームファイル** · PCSB00232 のゲーム本編と PCSB00232 のアップデート

**オフライン練習**には、このエディションに対応するアップデート 1.02 が必要です。

**根拠** · パッケージ検証済み。 検証済みの起動とリターン。 テストは、作戦 1に達しました。 完全なキャンペーンを検証しませんでした。

1. 内部の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーで、ローカルプロファイルを作成または選択し、Gameセットアップを開きます。
2. 法的に購入したPCSB00232 1.00ベースゲームをインポートします。 インポート方法を選択します。 · [インポート方法の選択](#インポート方法)
3. 追加する PCSB00232 1.02 更新。 2つのエディションが実行可能を共有する場合でも、タイトルに一致する更新を使用してください。 ID .
4. Sonyから<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUPをダウンロードまたは選択してください。PUP を含めると、ランチャーが最初にインストールされます。このプロジェクトは3.74以降を対象としていますが、このバージョンは3.74のみを受け入れます。
5. 検出されたPCSB00232 1.02を確認します。ゲーム言語を選択し、チェックと適用を選択します。初期設定時、次は変更を加えます。何も変更されていない場合は、[チェック] を選択します。プロンプトが表示され、再生の下の任意のステップを見直した場合、シェーダーを準備します。

報告を検索 · [このバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.02%22) · [すべてのバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.02+%E2%80%94+) · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.02+%E2%80%94+)

[エディションの詳細](Editions.md#pcsb00232) · [PUP を検証](Installation.md#4-システムソフトウェアを設定する) · [バージョン変更](#手持ちのエディションを選ぶ) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

<details><summary>このバージョンの不具合報告をコピー</summary>

```text
[Bug] PCSB00232 1.02 — 問題を簡潔に記入してください

ビルドまたはおおよその日付：
シーンまたはメニューと直前の操作：
期待した結果：
実際の結果：
発生頻度または試行回数：
Windows のバージョン、機器、ドライバー（関係がある場合）：
以前に正常に動作していたビルド（分かる場合）：

問題が 1 回発生しただけでも報告できます。セーブデータを失うおそれのある操作は絶対に繰り返さないでください。
アカウント名、個人情報を含むパス、プロフィール、ログ、ゲームファイル、ファームウェアは含めないでください。
メモを報告フォームに貼り付ける前に内容を確認してください。
```

</details>

## PCSE00097 1.00

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;アメリカ合衆国 · 英語

**必要なゲームファイル** · PCSE00097 のゲーム本編

通常の再生は1.00で動作します。オフラインの練習では、マッチング1.02アップデートが必要です。

**根拠** · パッケージ検証。 起動し、検証を戻します。 この組み合わせのためのGameplayは、未確認のままです。

1. 内部の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーで、ローカルプロファイルを作成または選択し、Gameセットアップを開きます。
2. 法的に購入したPCSE00097 1.00ベースゲームをインポートします。 インポート方法を選択します。 · [インポート方法の選択](#インポート方法)
3. バージョン 1.00 を起動する場合は、アップデートを選択しないでください。
4. Sonyから<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUPをダウンロードまたは選択してください。PUP を含めると、ランチャーが最初にインストールされます。このプロジェクトは3.74以降を対象としていますが、このバージョンは3.74のみを受け入れます。
5. 検出されたPCSE00097 1.00を確認します。ゲーム言語を選択し、チェックと適用を選択します。初期設定時、次は変更を加えます。何も変更されていない場合は、[チェック] を選択します。プロンプトが表示され、再生の下の任意のステップを見直した場合、シェーダーを準備します。

報告を検索 · [このバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.00%22) · [すべてのバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.00+%E2%80%94+) · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.00+%E2%80%94+)

[エディションの詳細](Editions.md#pcse00097) · [PUP を検証](Installation.md#4-システムソフトウェアを設定する) · [バージョン変更](#手持ちのエディションを選ぶ) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

<details><summary>このバージョンの不具合報告をコピー</summary>

```text
[Bug] PCSE00097 1.00 — 問題を簡潔に記入してください

ビルドまたはおおよその日付：
シーンまたはメニューと直前の操作：
期待した結果：
実際の結果：
発生頻度または試行回数：
Windows のバージョン、機器、ドライバー（関係がある場合）：
以前に正常に動作していたビルド（分かる場合）：

問題が 1 回発生しただけでも報告できます。セーブデータを失うおそれのある操作は絶対に繰り返さないでください。
アカウント名、個人情報を含むパス、プロフィール、ログ、ゲームファイル、ファームウェアは含めないでください。
メモを報告フォームに貼り付ける前に内容を確認してください。
```

</details>

## PCSE00097 1.02

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;アメリカ合衆国 · 英語

**必要なゲームファイル** · PCSE00097 のゲーム本編と PCSE00097 のアップデート

**オフライン練習**には、このエディションに対応するアップデート 1.02 が必要です。

**根拠** · パッケージ検証。 起動し、検証を戻します。 この組み合わせのためのGameplayは、未確認のままです。

1. 内部の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーで、ローカルプロファイルを作成または選択し、Gameセットアップを開きます。
2. 法的に購入したPCSE00097 1.00ベースゲームをインポートします。 インポート方法を選択します。 · [インポート方法の選択](#インポート方法)
3. PCSE00097 1.02アップデートを追加します。 このエディションの<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USアップデートを使用してください。
4. Sonyから<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUPをダウンロードまたは選択してください。PUP を含めると、ランチャーが最初にインストールされます。このプロジェクトは3.74以降を対象としていますが、このバージョンは3.74のみを受け入れます。
5. 検出されたPCSE00097 1.02を確認します。ゲーム言語を選択し、チェックと適用を選択します。初期設定時、次は変更を加えます。何も変更されていない場合は、[チェック] を選択します。プロンプトが表示され、再生の下の任意のステップを見直した場合、シェーダーを準備します。

報告を検索 · [このバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.02%22) · [すべてのバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.02+%E2%80%94+) · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.02+%E2%80%94+)

[エディションの詳細](Editions.md#pcse00097) · [PUP を検証](Installation.md#4-システムソフトウェアを設定する) · [バージョン変更](#手持ちのエディションを選ぶ) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

<details><summary>このバージョンの不具合報告をコピー</summary>

```text
[Bug] PCSE00097 1.02 — 問題を簡潔に記入してください

ビルドまたはおおよその日付：
シーンまたはメニューと直前の操作：
期待した結果：
実際の結果：
発生頻度または試行回数：
Windows のバージョン、機器、ドライバー（関係がある場合）：
以前に正常に動作していたビルド（分かる場合）：

問題が 1 回発生しただけでも報告できます。セーブデータを失うおそれのある操作は絶対に繰り返さないでください。
アカウント名、個人情報を含むパス、プロフィール、ログ、ゲームファイル、ファームウェアは含めないでください。
メモを報告フォームに貼り付ける前に内容を確認してください。
```

</details>

## PCSB00213 1.00

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ヨーロッパ · 英語、ドイツ語、フランス語、イタリア語、スペイン語

**必要なゲームファイル** · PCSB00213 のゲーム本編

通常の再生は1.00で動作します。オフラインの練習では、マッチング1.02アップデートが必要です。

**根拠** · パッケージ検証。 起動し、検証を戻します。 この組み合わせのためのGameplayは、未確認のままです。

1. 内部の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーで、ローカルプロファイルを作成または選択し、Gameセットアップを開きます。
2. 法的に購入したPCSB00213 1.00ベースゲームをインポートします。 インポート方法を選択します。 · [インポート方法の選択](#インポート方法)
3. バージョン 1.00 を起動する場合は、アップデートを選択しないでください。
4. Sonyから<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUPをダウンロードまたは選択してください。PUP を含めると、ランチャーが最初にインストールされます。このプロジェクトは3.74以降を対象としていますが、このバージョンは3.74のみを受け入れます。
5. 検出されたPCSB00213 1.00を確認します。ゲーム言語を選択し、チェックと適用を選択します。初期設定時、次は変更を加えます。何も変更されていない場合は、[チェック] を選択します。プロンプトが表示され、再生の下の任意のステップを見直した場合、シェーダーを準備します。

報告を検索 · [このバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.00%22) · [すべてのバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.00+%E2%80%94+) · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.00+%E2%80%94+)

[エディションの詳細](Editions.md#pcsb00213) · [PUP を検証](Installation.md#4-システムソフトウェアを設定する) · [バージョン変更](#手持ちのエディションを選ぶ) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

<details><summary>このバージョンの不具合報告をコピー</summary>

```text
[Bug] PCSB00213 1.00 — 問題を簡潔に記入してください

ビルドまたはおおよその日付：
シーンまたはメニューと直前の操作：
期待した結果：
実際の結果：
発生頻度または試行回数：
Windows のバージョン、機器、ドライバー（関係がある場合）：
以前に正常に動作していたビルド（分かる場合）：

問題が 1 回発生しただけでも報告できます。セーブデータを失うおそれのある操作は絶対に繰り返さないでください。
アカウント名、個人情報を含むパス、プロフィール、ログ、ゲームファイル、ファームウェアは含めないでください。
メモを報告フォームに貼り付ける前に内容を確認してください。
```

</details>

## PCSB00213 1.02

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ヨーロッパ · 英語、ドイツ語、フランス語、イタリア語、スペイン語

**必要なゲームファイル** · PCSB00213 のゲーム本編と PCSB00213 のアップデート

**オフライン練習**には、このエディションに対応するアップデート 1.02 が必要です。

**根拠** · パッケージ検証。 起動し、検証を戻します。 この組み合わせのためのGameplayは、未確認のままです。

1. 内部の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーで、ローカルプロファイルを作成または選択し、Gameセットアップを開きます。
2. 法的に購入したPCSB00213 1.00ベースゲームをインポートします。 インポート方法を選択します。 · [インポート方法の選択](#インポート方法)
3. 追加する PCSB00213 1.02 更新。 2つのエディションが実行可能を共有する場合でも、タイトルに一致する更新を使用してください。 ID .
4. Sonyから<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUPをダウンロードまたは選択してください。PUP を含めると、ランチャーが最初にインストールされます。このプロジェクトは3.74以降を対象としていますが、このバージョンは3.74のみを受け入れます。
5. 検出されたPCSB00213 1.02を確認します。ゲーム言語を選択し、チェックと適用を選択します。初期設定時、次は変更を加えます。何も変更されていない場合は、[チェック] を選択します。プロンプトが表示され、再生の下の任意のステップを見直した場合、シェーダーを準備します。

報告を検索 · [このバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.02%22) · [すべてのバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.02+%E2%80%94+) · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.02+%E2%80%94+)

[エディションの詳細](Editions.md#pcsb00213) · [PUP を検証](Installation.md#4-システムソフトウェアを設定する) · [バージョン変更](#手持ちのエディションを選ぶ) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

<details><summary>このバージョンの不具合報告をコピー</summary>

```text
[Bug] PCSB00213 1.02 — 問題を簡潔に記入してください

ビルドまたはおおよその日付：
シーンまたはメニューと直前の操作：
期待した結果：
実際の結果：
発生頻度または試行回数：
Windows のバージョン、機器、ドライバー（関係がある場合）：
以前に正常に動作していたビルド（分かる場合）：

問題が 1 回発生しただけでも報告できます。セーブデータを失うおそれのある操作は絶対に繰り返さないでください。
アカウント名、個人情報を含むパス、プロフィール、ログ、ゲームファイル、ファームウェアは含めないでください。
メモを報告フォームに貼り付ける前に内容を確認してください。
```

</details>

## PCSG00135 1.00

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本 · 日本語

**必要なゲームファイル** · PCSG00135 のゲーム本編

通常の再生は1.00で動作します。オフラインの練習では、マッチング1.02アップデートが必要です。

**根拠** · パッケージ検証。 起動し、検証を戻します。 この組み合わせのためのGameplayは、未確認のままです。

1. 内部の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーで、ローカルプロファイルを作成または選択し、Gameセットアップを開きます。
2. 法的に購入したPCSG00135 1.00ベースゲームをインポートします。 インポート方法を選択します。 · [インポート方法の選択](#インポート方法)
3. バージョン 1.00 を起動する場合は、アップデートを選択しないでください。
4. Sonyから<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUPをダウンロードまたは選択してください。PUP を含めると、ランチャーが最初にインストールされます。このプロジェクトは3.74以降を対象としていますが、このバージョンは3.74のみを受け入れます。
5. 検出されたPCSG00135 1.00を確認します。ゲーム言語を選択し、チェックと適用を選択します。初期設定時、次は変更を加えます。何も変更されていない場合は、[チェック] を選択します。プロンプトが表示され、再生の下の任意のステップを見直した場合、シェーダーを準備します。

報告を検索 · [このバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.00%22) · [すべてのバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.00+%E2%80%94+) · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.00+%E2%80%94+)

[エディションの詳細](Editions.md#pcsg00135) · [PUP を検証](Installation.md#4-システムソフトウェアを設定する) · [バージョン変更](#手持ちのエディションを選ぶ) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

<details><summary>このバージョンの不具合報告をコピー</summary>

```text
[Bug] PCSG00135 1.00 — 問題を簡潔に記入してください

ビルドまたはおおよその日付：
シーンまたはメニューと直前の操作：
期待した結果：
実際の結果：
発生頻度または試行回数：
Windows のバージョン、機器、ドライバー（関係がある場合）：
以前に正常に動作していたビルド（分かる場合）：

問題が 1 回発生しただけでも報告できます。セーブデータを失うおそれのある操作は絶対に繰り返さないでください。
アカウント名、個人情報を含むパス、プロフィール、ログ、ゲームファイル、ファームウェアは含めないでください。
メモを報告フォームに貼り付ける前に内容を確認してください。
```

</details>

## PCSG00135 1.02

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本 · 日本語

**必要なゲームファイル** · PCSG00135 のゲーム本編と PCSG00135 のアップデート

**オフライン練習**には、このエディションに対応するアップデート 1.02 が必要です。

**根拠** · パッケージ検証。 起動し、検証を戻します。 この組み合わせのためのGameplayは、未確認のままです。

1. 内部の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーで、ローカルプロファイルを作成または選択し、Gameセットアップを開きます。
2. 法的に購入したPCSG00135 1.00ベースゲームをインポートします。 インポート方法を選択します。 · [インポート方法の選択](#インポート方法)
3. 追加する PCSG00135 1.02 更新。 2つのエディションが実行可能を共有する場合でも、タイトルに一致する更新を使用してください。 ID .
4. Sonyから<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUPをダウンロードまたは選択してください。PUP を含めると、ランチャーが最初にインストールされます。このプロジェクトは3.74以降を対象としていますが、このバージョンは3.74のみを受け入れます。
5. 検出されたPCSG00135 1.02を確認します。ゲーム言語を選択し、チェックと適用を選択します。初期設定時、次は変更を加えます。何も変更されていない場合は、[チェック] を選択します。プロンプトが表示され、再生の下の任意のステップを見直した場合、シェーダーを準備します。

報告を検索 · [このバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.02%22) · [すべてのバージョン](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.02+%E2%80%94+) · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.02+%E2%80%94+)

[エディションの詳細](Editions.md#pcsg00135) · [PUP を検証](Installation.md#4-システムソフトウェアを設定する) · [バージョン変更](#手持ちのエディションを選ぶ) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

<details><summary>このバージョンの不具合報告をコピー</summary>

```text
[Bug] PCSG00135 1.02 — 問題を簡潔に記入してください

ビルドまたはおおよその日付：
シーンまたはメニューと直前の操作：
期待した結果：
実際の結果：
発生頻度または試行回数：
Windows のバージョン、機器、ドライバー（関係がある場合）：
以前に正常に動作していたビルド（分かる場合）：

問題が 1 回発生しただけでも報告できます。セーブデータを失うおそれのある操作は絶対に繰り返さないでください。
アカウント名、個人情報を含むパス、プロフィール、ログ、ゲームファイル、ファームウェアは含めないでください。
メモを報告フォームに貼り付ける前に内容を確認してください。
```

</details>

<sub>[↑ エディションに戻る](#手持ちのエディションを選ぶ) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
