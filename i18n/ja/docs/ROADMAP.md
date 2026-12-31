# 開発ロードマップ

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/ROADMAP.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/ROADMAP.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/ROADMAP.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/ROADMAP.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/ROADMAP.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/ROADMAP.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/ROADMAP.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="ROADMAP.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#プロジェクト資料">🧩 プロジェクト資料</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher · ファイルとビルド手順</summary>

バージョン 0.0.2 では、[RecompLauncher](https://recomplauncher.com/sdk) の Developer tools → Add a build から展開済みの Reclassified フォルダーを追加します。ゲームのフォルダーを選び、必要に応じて同じ地域のアップデート 1.02 と PS Vita の公式システムソフトウェア 3.74 を指定します。ゲームのセットアップで RecompLauncher を選択して確定し、シェーダーを準備してからプレイを選択します。

プレイには公式システムソフトウェアが必要です。ここで指定しない場合は、ゲームの起動前に Reclassified で追加してください。

直接起動すると `Data` に、[RecompLauncher](https://recomplauncher.com/sdk) から起動すると `recompdata` にデータが保存されます。プロフィールは自動的に移行されません。

[RecompLauncher](https://recomplauncher.com/sdk) のカタログへの掲載は未確認です。

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🖥️ **<a href="../../../docs/guide/ja.md#02-互換性とパフォーマンス">02 互換性とパフォーマンス</a>** — <a href="../../../docs/guide/ja.md#対応環境と動作要件">対応環境と動作要件</a> · <a href="../../../docs/guide/ja.md#linux-試験計画"><picture><img src="../../../docs/linux-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Linux 試験計画</a> · <a href="../../../docs/guide/ja.md#macos-と-apple-silicon"><picture><img src="../../../docs/macos-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;macOS と Apple Silicon</a> · <a href="../../../docs/guide/ja.md#初代-nintendo-switch">初代 <picture><img src="../../../docs/nintendoswitch-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>
- ⚖️ **<a href="../../../docs/guide/ja.md#09-権利と条件">09 権利と条件</a>** — <a href="../../../docs/guide/ja.md#mod-と最適化">MOD と最適化</a>

</details>

2026年12月31日、<a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 向けの初版となる <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1 をリリースしました。このバージョンではオフラインでプレイできます。今後も性能、安定性、ランチャーの使いやすさを改善していきます。他のプラットフォームでのリリース時期は未定です。

[🗺️ プラットフォーム](#プラットフォーム別の開発順序) · [🌐 マルチプレイ](#マルチプレイ) · [テスト履歴](../CHANGELOG.md#テスト結果)

| 状況 | 意味 | タスクに移動 |
| --- | --- | --- |
| ✅ **検証済み** | 技術的な検証と開発者による実機テストの結果です。 | [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版パッケージ](#1-windows-x64-版のパッケージを検証する) · [エディション](#2-各-2-バージョン全-4-エディションを検証する) · [性能テスト](#3-作戦-1-のベンチマーク結果を比較する) <br>[振動](#5-実機のコントローラーで振動をテストする) · [各地域版の再プレイ検証](#6-地域版ごとに最後まで通してプレイする) |
| 🔎 **要検証** | 今後、テストまたはレビューが必要です。 | [8 GB RAM](#4-メモリ-8-gb-の-pc-で性能を測定する) · [リリース前の確認](#10-配布権とパッケージの内容を確認する) |
| 🗓️ **計画中** | 開発を予定しています。リリース日は未定です。 | [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](#7-linux-x86-64-での動作を評価する) · [<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android](#11-android-への移植を計画する) · [<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS](#8-apple-silicon-搭載機で-macos-版を評価する) · [<picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch](#9-初代-nintendo-switch-への移植の可能性を評価する) |

💭 **未定** · <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch 版の開発後に [<picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U への移植](#wii-u-への移植の可能性)を検討する可能性があります。現時点で作業予定はありません。

## マルチプレイ

🌐 マルチプレイは現在利用できません。<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux 版、<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android 版、Mod の開発中か、<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植中に提供を開始する可能性があります。開始日は未定です。現在の <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版ではローカルプレイが可能です。オンラインモードやマッチメイキングサービスへの対応は未確定です。

この計画は、オリジナル版のサーバー、<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation へのサインイン、トロフィー同期の復旧を約束するものではありません。[現行版のネットワークアクセス](TECHNOLOGY.md#ローカルデータとネットワークアクセス) · [オフライン練習](Profiles.md#オフライン練習とローカル記録)

## プラットフォーム別の開発順序

```mermaid
flowchart TD
    W["Windows x64 · 0.0.1"] --> P["Linux x86-64 + Android + Mod"]
    P --> M["macOS · Apple Silicon + Vita Sync"]
    M --> S["初代 Nintendo Switch"]
    S -.-> U["Wii U · 未定"]
    P -.-> MP["マルチプレイ提供の可能性 · 日程未定"]
    M -.-> MP
```

**各段階で**引き続きパフォーマンスと安定性を向上させ、ランチャーとそのインターフェースを改善します。

| 段階 | プラットフォーム別の作業 | 並行して進める作業 |
| --- | --- | --- |
| 1 | <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86-64 と <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android | [Mod](Profiles.md#mod-と最適化) を開発します。キャンペーンの新モードやカットシーンの改善などの案があります。採用する内容はまだ決まっていません。 |
| 2 | Apple Silicon 搭載機向け <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS 版 | Vita Sync を使った同期機能を追加する予定です。現行版では利用できません。 |
| 3 | 初代 <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch | 実機でメモリ使用量、グラフィック、操作を確認します。 |
| その後に移植を検討する可能性あり | <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U | 現時点で作業予定はありません。 |

点線は、[マルチプレイ](#マルチプレイ)の提供を開始する可能性がある 2 つの段階と、検討中の家庭用ゲーム機への移植を示します。リリース日を示すものではありません。

### 各段階で確認すること

<p><strong>第1段階。</strong><picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux ではシェーダーのコンパイル、サウンド、操作を確認し、同じミッションで <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows とのフレーム時間の差を調べます。<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android ではまず起動と長時間プレイ時の安定性を確認します。対応機種は未定です。</p>

<p><strong>第2段階。</strong><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS ではユニファイドメモリが 8 GB と 16 GB の環境で <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal の性能を比較します。<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync では、端末間で進行状況を引き継げるか、セーブデータが競合したときにどう動作するかを検証する予定です。</p>

<p><strong>第3段階。</strong>初代 <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch で携帯モードと TV モードを比較します。メモリ使用量、画質、操作への応答を確認します。<picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U 版に取り組むかどうかは、この段階が終わってから判断します。</p>

### Mod の案

<p><strong>キャンペーン。</strong>制限時間や使用できる武器の種類を設定してミッションに再挑戦する案があります。モードを決める前に、ミッションの目標、チェックポイント、プロフィールごとの結果の保存方法を確認する必要があります。</p>

<p><strong>カットシーン。</strong>映像を高画質化する場合も、台詞と字幕のタイミングを合わせ、シーンのスキップや元の映像への切り替えができるようにする必要があります。どちらの案も検討中です。</p>

<sub>[プラットフォーム別の動作要件](Installation.md#プラットフォーム) · [記録済みの結果](Performance.md) · [既知の制限](Feedback.md#既知の制限と未検証の項目)</sub>

[改善を提案](Feedback.md#改善を提案) · [検討中の提案](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [議論の多い提案](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## 現行版

**ポータブル版 0.0.1** · 書き込み可能なフォルダーにアーカイブをすべて展開し、<code>App</code> フォルダーと同じ階層にある <code>Reclassified.exe</code> を起動します。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> のソースコードの ZIP ファイルにはランチャーは含まれていません。

📦 [インストール手順](Installation.md) · 👤 [プロフィールの移行](Profiles.md) · 🛟 [起動時のトラブル対処](../SUPPORT.md)

### 1 Windows x64 版のパッケージを検証する

**検証済み** · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows

Windows のテスト機で、展開、ファイルの整合性、プロフィール作成、2 通りの初期設定、オフライン起動を確認しました。メモリ 8 GB のクリーンな環境での検証は今後行います。 · [最初の起動](Installation.md)

[根拠と背景](../CHANGELOG.md#テスト結果)

### 2 各 2 バージョン、全 4 エディションを検証する

**検証済み** · エディション

全 8 通りの組み合わせでパッケージの検証と[起動テスト](Editions.md#起動テスト)に合格しました。全編の通しプレイは別途記録しています。

[根拠と背景](../README.md#互換性)

### 3 作戦 1 のベンチマーク結果を比較する

**検証済み** · パフォーマンス

記録したフレーム時間は、最低動作要件や他のミッションの測定結果と区別して扱います。

[根拠と背景](Performance.md)

## PC での検証

### 4 メモリ 8 GB の PC で性能を測定する

**要検証** · パフォーマンス

シェーダーのウォームアップ後に同じ区間をもう一度プレイします。フレーム時間の 99 パーセンタイル値、1% low FPS、メモリ使用量を測定します。毎回[同じシーンとテスト条件](Comparison.md#2-回のテスト結果を比較する)で測定してください。

[根拠と背景](Performance.md) · [関連タスク 3](#3-作戦-1-のベンチマーク結果を比較する)

### 5 実機のコントローラーで振動をテストする

**検証済み** · 操作

開発者がテストしたコントローラーでは振動が正常に作動しました。 振動の動作はメーカー、機種、ハードウェアのリビジョン、ドライバー、接続方法によって異なります。

[根拠と背景](PLAYER.md#バージョン-001-の操作方法) · [関連タスク 1](#1-windows-x64-版のパッケージを検証する)

### 6 地域版ごとに最後まで通してプレイする

**検証済み** · エディション

開発者は全ミッションをクリアし、再プレイでも進行を妨げる問題がないことを確認しました。 開発者は全 4 エディションのバージョン 1.00 と 1.02 の両方でキャンペーンをクリアできることを確認しています。

[根拠と背景](Editions.md#結果の読み方) · [関連タスク 2](#2-各-2-バージョン全-4-エディションを検証する)

<a name="desktop-ports"></a>

## 他のプラットフォームへの移植計画

### 7 Linux x86-64 での動作を評価する

**計画中** · プラットフォーム

<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux への移植は <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android 版の開発や Mod への対応と並行して進める予定です。まず <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS で <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan、プロフィールの保存先、入力機器の動作を確認します。

[根拠と背景](Installation.md#プラットフォーム)

<a name="after-nintendo-switch"></a>

### 11 Android への移植を計画する

**計画中** · プラットフォーム

<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android への移植は <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux 版の開発や Mod への対応と並行して進める予定です。対応端末、動作要件、リリース日は未定です。

[プラットフォームの概要](Installation.md#プラットフォーム) · [並行して進めるタスク 7](#7-linux-x86-64-での動作を評価する)

### 8 Apple Silicon 搭載機で macOS 版を評価する

**計画中** · プラットフォーム

次の段階では Vita Sync との連携を計画し、M1 搭載の <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac で <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal を使って <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64 版をテストします。必要な <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS の最低バージョンは未定です。

[根拠と背景](Installation.md#プラットフォーム) · [第 1 段階 · タスク 7](#7-linux-x86-64-での動作を評価する) · [タスク 11](#11-android-への移植を計画する)

<a name="after-the-linux-and-macos-ports"></a>

## macOS への移植後

### 9 初代 Nintendo Switch への移植の可能性を評価する

**計画中** · プラットフォーム

<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS 版の開発後に家庭用ゲーム機への移植を計画しています。初代 <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch について、必要なメモリ容量、グラフィック、操作、配布条件を評価します。

[根拠と背景](Installation.md#プラットフォーム) · [前のタスク 8](#8-apple-silicon-搭載機で-macos-版を評価する)

<a name="after-android"></a>

## Wii U への移植の可能性

**未定** · <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U

<picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch 版の開発が完了した後に <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U への移植を検討する可能性があります。このバージョンの開発やリリースを約束するものではありません。

[前のタスク 9](#9-初代-nintendo-switch-への移植の可能性を評価する)

## リリースごとの確認事項

### 10 配布権とパッケージの内容を確認する

**要検証** · リリース

**Reclassified 0.0.1 · Windows x64** · [リリース](https://github.com/VasyanVC/Reclassified/releases)<br>ランチャーがお手持ちのゲームの地域とバージョンを判別し、対応するコンパイル済みの <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 用実行ファイルを自動で選択します。お使いの PC でゲームのコードをコンパイルする必要はありません。

各ファイルの出所、ライセンス、ソースコードの提供要件、プライバシーへの影響を確認します。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows を新規インストールした PC で、配布候補のパッケージとプレイヤー自身が用意したゲームとシステムソフトウェアだけを使用します。開発用フォルダーにアクセスできない状態で、初回起動、プロフィールの作成、ゲームの準備、「プレイ」による起動、ランチャーへの復帰を確認します。

[根拠と背景](Rights.md)

---

[はじめに](../README.md#はじめに) · [テスト結果](../CHANGELOG.md#テスト結果) · [テスト履歴](../CHANGELOG.md)

---

<sub>[↑ プロジェクト資料に戻る](README.md#プロジェクト資料) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
