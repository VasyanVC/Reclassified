# エディションガイド

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Editions.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Editions.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Editions.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Editions.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Editions.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Editions.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Editions.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Editions.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#初回起動">🎮 初回起動</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 📦 **<a href="../../../docs/guide/ja.md#03-セットアップと起動">03 セットアップと起動</a>** — <a href="../../../docs/guide/ja.md#お手持ちのゲームとシステムソフトウェア">お手持ちのゲームとシステムソフトウェア</a> · <a href="../../../docs/guide/ja.md#ゲームの準備とバージョンの確認">ゲームの準備とバージョンの確認</a> · <a href="../../../docs/guide/ja.md#ランチャー言語ゲーム言語地域">ランチャー言語、ゲーム言語、地域</a>

</details>

ゲームカードまたはアプリのメタデータでタイトル ID を確認します。ご自身で正規に購入したゲーム本編 1.00 を用意してください。1.02 を使うには、同じタイトル ID のアップデートを追加します。[オフライン練習](Profiles.md#オフライン練習とローカル記録)にはこのアップデートが必要です。どちらのバージョンにも[未改変の <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 公式システムソフトウェア](Installation.md#4-システムソフトウェアを設定する)が必要です。対応目標は 3.74 以降ですが、現行版で使用できるのは 3.74 のみです。

> 💡 **すでに 1.02 をインストールしている場合**　`app0` を再度取り込んでも、同じタイトル ID のアップデートはそのまま残ります。1.00 を別に試すには、新しい空のフォルダーに ZIP を展開し、そちらで `app0` だけを取り込んでください。元のライブラリは変更する必要がありません。

> 📂 バージョン 0.0.2 ではゲームのセットアップで「フォルダー」を選び、1 つの地域版が入っている親フォルダーを指定します。ランチャーはサブフォルダー内の `sce_sys/param.sfo` を読み取り、本編、更新データ、地域、バージョンを判別します。1.00 では本編だけでプレイできます。

[PCSB00232](#pcsb00232) · [PCSE00097](#pcse00097) · [PCSB00213](#pcsb00213) · [PCSG00135](#pcsg00135)

[該当バージョンのチェックリストから始める](Setup.md) · [ランタイムが異なる理由](TECHNOLOGY.md#起動の流れ)

## ゲームの対応言語を調べる

言語を選び、手持ちのゲームのタイトル ID を確認して、該当バージョンのチェックリストを開きます。共通の言語を収録しているエディションでも、パッチは必ずゲーム本編と同じタイトル ID のものを使ってください。

| ゲームの言語 | タイトル ID | バージョン別のセットアップ |
| --- | --- | --- |
| <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;英語</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;フランス語</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ドイツ語</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;イタリア語</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;スペイン語</kbd> | [PCSB00213](#pcsb00213) | [1.00](Setup.md#pcsb00213-100) · [1.02](Setup.md#pcsb00213-102) |
| <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;英語</kbd> | [PCSE00097](#pcse00097) | [1.00](Setup.md#pcse00097-100) · [1.02](Setup.md#pcse00097-102) |
| <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本語</kbd> | [PCSG00135](#pcsg00135) | [1.00](Setup.md#pcsg00135-100) · [1.02](Setup.md#pcsg00135-102) |
| <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ポーランド語</kbd> <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ロシア語</kbd> | [PCSB00232](#pcsb00232) | [1.00](Setup.md#pcsb00232-100) · [1.02](Setup.md#pcsb00232-102) |

### どの言語設定を変更すればよいですか？

| 変更したいもの | 確認場所 | 変更後の動作 |
| --- | --- | --- |
| 🌐 ランチャーのメニューとメッセージ | プロフィールメニューの言語選択 | スキップの案内とローカルトロフィーの通知にはこの設定が反映されます。[音声プレビュー](PLAYER.md#サウンドと同期)は表示言語がロシア語のときはロシア語、それ以外では英語です。 |
| 🎮 ゲームのメニュー、セリフ、ムービー | **ゲームの準備** → エディションとゲーム言語 → 確認して適用 | 利用できる言語は手持ちのゲームに含まれるファイルによって決まります。ゲーム言語を適用すると、ランチャーとオーバーレイの言語も変わります。表示言語は後から変更できます。 |

<details><summary>🌐 手持ちのゲームには英語が収録されています。どのアップデートが必要ですか？</summary>

手持ちのゲームとタイトル ID が一致するアップデートを選んでください。[PCSE00097](#pcse00097) と [PCSB00213](#pcsb00213) はどちらも英語を収録していますが、アップデートを流用することはできません。エディションを切り替える前に[プロフィールをバックアップ](Profiles.md#移行元の-pc-での作業)してください。

*例* · 「ゲームの準備」で<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;米国版を選んで英語を適用し、ランチャーをドイツ語に切り替えると、メニューはドイツ語で表示されます。音声プレビューとミッションのセリフはどちらも英語です。セリフが聞こえないときは[音声設定を確認](../SUPPORT.md#音声とムービー)してください。

</details>

**ランチャーの対応言語** · 英語、ロシア語、ドイツ語、フランス語、スペイン語、イタリア語、ポーランド語、日本語

[言語に関する問題を報告する](Feedback.md#言語に関する問題を報告する) · [他の言語への対応を要望](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

## テスト記録を検索する

[Compatibility.csv](Compatibility.csv) を開きます。「英語」で検索すると英語を収録した 2 エディション、「1.02」では更新版、「作戦 1」ではミッションの到達記録を確認できます。ランタイムのグループはパッケージで使用する実行ファイルを示します。「共通アップデート」と表示されるエディションにも各地域に対応するパッチが必要です。 ランチャーはタイトル ID とゲームのバージョンから必要なビルドを特定します。

[エディション別チェックリスト](Setup.md#手持ちのエディションを選ぶ)でバージョンを選ぶと、手持ちのゲームに対応する報告へのリンクが表示されます。表の特定の行を参照するには、<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub で行番号を選んでアドレスをコピーします。行の位置が変わる場合があるため、タイトル ID とバージョンも記載してください。

## 結果の読み方

✅ **開発者は全 4 エディションのバージョン 1.00 と 1.02 の両方でキャンペーンをクリアできることを確認しています。** 開発者は全ミッションをクリアし、再プレイでも進行を妨げる問題がないことを確認しました。

この検証の対象は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のバージョン 0.0.1です。タイトル ID が示すのはゲームのエディションです。対応プラットフォームについては、[プラットフォーム別の状況を確認](Installation.md#プラットフォーム)してください。

[すべてのエディションとバージョンを比較する](Setup.md#手持ちのエディションを選ぶ) · [テスト段階別に報告を検索](Community.md#どのテスト段階を選べばよいですか)

| 記録の表示 | テスターが確認したこと |
| --- | --- |
| 📦 **パッケージ確認済み** | このタイトル ID とバージョンに対応する実行ファイルがパッケージに含まれていました。 |
| 🚀 **起動と復帰を確認済み** | ランチャーは対応するランタイムを起動し、セッションを記録して同じテスト用プロフィールに戻りました。 |
| 🎮 **作戦 1 まで確認済み** | 別のテストで、指定のエディションの最初の作戦をプレイできるところまで進みました。 |

### 起動テスト

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** · 2026年12月29日。ゲームの起動と同じプレイヤーのプロフィールへの復帰を全 30 セッションで確認しました。

- **18** 回は言語を指定し、1.00 と 1.02 の両方で一覧にある全言語を検証
- **8** 回は初期選択のまま、各エディションとバージョンの組み合わせにつき 1 回ずつ検証
- **4** 回は 1.02 のオフライン練習で、各エディションにつき 1 回ずつ検証

| タイトル ID | 1.00 と 1.02 で選択したゲーム言語 | 初期選択 | 1.02 での練習 | 起動回数 |
| --- | --- | --- | --- | ---: |
| PCSB00232 | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ロシア語</kbd> <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ポーランド語</kbd> | 両方のバージョン | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ロシア語</kbd> | 7 |
| PCSE00097 | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;英語（米国）</kbd> | 両方のバージョン | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;英語（米国）</kbd> | 5 |
| PCSB00213 | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;英語（英国）</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ドイツ語</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;フランス語</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;イタリア語</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;スペイン語</kbd> | 両方のバージョン | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;英語（英国）</kbd> | 13 |
| PCSG00135 | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本語</kbd> | 両方のバージョン | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本語</kbd> | 5 |

<details>
<summary>🔍 各回の起動を確認した方法</summary>

<sub>以前のビルドでの結果です。今回のビルドの起動テストは別途記録しています。</sub>

各テストでは一時的なプレイヤー、選択したエディションの準備済みコピー、<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 公式システムソフトウェア 3.74 を使用しました。ランチャーでタイトル ID を検出し、対応するトロフィー一覧を読み込み、シェーダーを準備した後、「プレイ」を選ぶ前にランチャーを再読み込みしました。想定したランタイムで正しいエディションをマウントし、489 フレーム目まで進み、新しいセッションが 1 件記録されることを確認しました。ランチャーはシェーダーの再準備を求めずに同じプロフィールに戻りました。

各回で別々の作業フォルダーを用意し、キーボードとマウスによる操作、音声ミュート、ゲームウィンドウ非表示の状態でテストしました。確認したのはランチャーで選択した言語とゲームの起動です。ゲーム内で実際に聞こえる言語、字幕の正確さ、画質、ミッションの進行、キャンペーンのクリアは未検証です。8 通りとも準備済みのファイルを使ったため、すべてのインポート形式を網羅しているわけではありません。

</details>

[ゲームプレイ結果の報告方法](Community.md#どのテスト段階を選べばよいですか)

[このエディションの別のビルドをテスト](Comparison.md) · [テスト履歴を見る](../CHANGELOG.md)

## PCSB00232

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ロシアと<picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ポーランド · ロシア語、ポーランド語

| ゲームのバージョン | 必要なゲームファイル | 検証範囲 |
| --- | --- | --- |
| 1.00 | PCSB00232 のゲーム本編 | パッケージ、起動、ランチャーへの復帰を確認済み |
| 1.02 | PCSB00232 のゲーム本編と PCSB00232 のアップデート | パッケージ、起動、ランチャーへの復帰を確認済み。作戦 1 への到達も確認済み |

ロシア語またはポーランド語でプレイするには、このエディションを使ってください。[作戦 1 の到達記録](../CHANGELOG.md#テスト結果)はバージョン 1.02 のものです。

[このエディションを準備](Installation.md) · [ストレージ使用量](Performance.md#ローカルストレージ) · [テスト結果を報告](Community.md#報告用テンプレート)

## PCSE00097

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;アメリカ合衆国 · 英語

| ゲームのバージョン | 必要なゲームファイル | 検証範囲 |
| --- | --- | --- |
| 1.00 | PCSE00097 のゲーム本編 | パッケージ、起動、ランチャーへの復帰を確認済み |
| 1.02 | PCSE00097 のゲーム本編と PCSE00097 のアップデート | パッケージ、起動、ランチャーへの復帰を確認済み |

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;米国版のアップデートには専用のランタイムがあります。欧州版のパッチでは代用できません。

[このエディションを準備](Installation.md) · [ストレージ使用量](Performance.md#ローカルストレージ) · [テスト結果を報告](Community.md#報告用テンプレート)

## PCSB00213

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ヨーロッパ · 英語、ドイツ語、フランス語、イタリア語、スペイン語

| ゲームのバージョン | 必要なゲームファイル | 検証範囲 |
| --- | --- | --- |
| 1.00 | PCSB00213 のゲーム本編 | パッケージ、起動、ランチャーへの復帰を確認済み |
| 1.02 | PCSB00213 のゲーム本編と PCSB00213 のアップデート | パッケージ、起動、ランチャーへの復帰を確認済み |

もう一つの欧州版 [PCSB00232](#pcsb00232) は言語ファイルが異なります。2 つのエディションは別々にインストールしてください。

[このエディションを準備](Installation.md) · [ストレージ使用量](Performance.md#ローカルストレージ) · [テスト結果を報告](Community.md#報告用テンプレート)

## PCSG00135

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本 · 日本語

| ゲームのバージョン | 必要なゲームファイル | 検証範囲 |
| --- | --- | --- |
| 1.00 | PCSG00135 のゲーム本編 | パッケージ、起動、ランチャーへの復帰を確認済み |
| 1.02 | PCSG00135 のゲーム本編と PCSG00135 のアップデート | パッケージ、起動、ランチャーへの復帰を確認済み |

ゲームは日本語のまま、ランチャーを英語で表示できます。表示言語を変えてもゲームのセリフやムービーは変わりません。

[このエディションを準備](Installation.md) · [ストレージ使用量](Performance.md#ローカルストレージ) · [テスト結果を報告](Community.md#報告用テンプレート)

## エディションの切り替え

> [!TIP]
> エディションの変更前に[使用中のプロフィールをバックアップ](Profiles.md#移行元の-pc-での作業)してください。収録言語が同じでもアップデートは流用できません。

切り替える前に使用中のプロフィールをバックアップします。新しいタイトル ID を選んでファイルを検証し、シェーダーの準備状況を確認します。セーブデータを分けるには別のプロフィールを使います。元のパッケージやプロフィールのバックアップは共有しないでください。

[はじめに](../README.md#はじめに) · [実行ファイルが 6 本ある理由](#表の見方)

## 表の見方

ランチャーがお手持ちのゲームの地域とバージョンを判別し、対応するコンパイル済みの <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 用実行ファイルを自動で選択します。お使いの PC でゲームのコードをコンパイルする必要はありません。

<strong>6 本の実行ファイルで 8 通りに対応できる理由。</strong>1.00 は各エディションに専用のビルドがあります。1.02 は<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;米国版専用の実行ファイルが 1 本あり、他の 3 エディションでは共通の実行ファイルとそれぞれの地域のファイルを使用します。どちらのバージョンも全 4 タイトル ID でパッケージの検証に合格しました。アップデートにはタイトル ID が完全に一致するものを使ってください。 GPU の交換やドライバーの更新後は、シェーダーの準備状況を確認してください。

[ランタイムの選択例を見る](TECHNOLOGY.md#自分の-pc-でコンパイルされるのは何ですか) · [互換性に戻る](../README.md#互換性)

---

<sub>[↑ 初回起動に戻る](README.md#初回起動) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
