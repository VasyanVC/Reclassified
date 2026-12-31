# 手持ちの PS Vita 版の準備から初回起動まで

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Installation.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Installation.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Installation.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Installation.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Installation.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Installation.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Installation.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Installation.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#初回起動">🎮 初回起動</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [ソースコードとビルド手順](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · ファイルとビルド手順</summary>

src にはランチャー、再コンパイラー、ランタイムのソースがあります。完全なビルドには別途依存関係とローカルファイルが必要です。ゲーム、システムソフトウェア、鍵は含まれません。

開発版 0.0.2 のビルドには、リソースとコンパイル済みの実行ファイルを含む Windows 版 0.0.1 のオリジナル ZIP も必要です。

[RecompLauncher](https://recomplauncher.com/sdk) で Reclassified 0.0.2 の **Easy Setup** を開き、ゲーム本編のフォルダーを選びます。同じ地域のアップデート 1.02 のフォルダーと、PS Vita の公式システムソフトウェア 3.74 も任意で指定できます。システムソフトウェアには、未変更の PUP ファイルか検証済みのシステムフォルダーを使います。

インポートの完了を確認してください。RecompLauncher は準備時に選択したファイルを一度だけ取り込みます。**Play** を選ぶと Reclassified が開きます。システムソフトウェアを省略した場合は、ここで追加します。シェーダーを準備してからゲームを開始します。

RecompLauncher をインストールしなくても Reclassified.exe を直接起動できます。直接起動した場合や **Skip Easy Setup** を選んだ場合は、ゲームのセットアップでファイルを手動で取り込みます。Reclassified で RecompLauncher のインストール先を指定する必要はありません。

**Play を選んだときにゲームがすでに起動していると表示された場合**は、もう一方の Reclassified ウィンドウを閉じてから、もう一度お試しください。新しいライブラリにゲーム本編だけを取り込むと、バージョンは 1.00 になります。同じ地域向けの更新データ 1.02 がすでにインストールされている場合は、本編だけを取り込み直しても更新データは残ります。

Reclassified のインストールフォルダーはデータを含めて丸ごと保管してください。直接起動では `Data`、[RecompLauncher](https://recomplauncher.com/sdk) 経由では `recompdata` にデータが保存されます。プロフィールは自動で移行されません。

[RecompLauncher](https://recomplauncher.com/sdk) のカタログへの掲載は未確認です。

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🚀 **<a href="../../../docs/guide/ja.md#01-概要と使い方">01 概要と使い方</a>** — <a href="../../../docs/guide/ja.md#起動前の確認">起動前の確認</a>
- 📦 **<a href="../../../docs/guide/ja.md#03-セットアップと起動">03 セットアップと起動</a>** — <a href="../../../docs/guide/ja.md#初回設定とカスタマイズ">初回設定とカスタマイズ</a> · <a href="../../../docs/guide/ja.md#お手持ちのゲームとシステムソフトウェア">お手持ちのゲームとシステムソフトウェア</a> · <a href="../../../docs/guide/ja.md#システムソフトウェアのダウンロードとインストール">システムソフトウェアのダウンロードとインストール</a> · <a href="../../../docs/guide/ja.md#シェーダーキャッシュ起動準備">シェーダー、キャッシュ、起動準備</a>

</details>

> [!IMPORTANT]
> このガイドでは、 <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版ランチャーの使い方を説明します。ドキュメントの ZIP にインストーラーは含まれません。ご自身で正規に購入した <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 版のゲーム本編と、[公式システムソフトウェア](#4-システムソフトウェアを設定する)が必要です。更新データを使う場合は、本編とタイトル ID が一致するものを選んでください。<br>[リリース](https://github.com/VasyanVC/Reclassified/releases) · **Reclassified 0.0.1 · Windows x64**

[お持ちの版に合ったチェックリストを入手](Setup.md) · [インポート方法を選択](Setup.md#インポート方法) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

[動作環境](#動作環境) · [初回起動](#初回起動) · [インポート](#3-ゲームをインポートする) · [システムソフトウェア](#4-システムソフトウェアを設定する) · [次回の起動](#2-回目のセッションを開始する) · [更新](#更新)

[オフライン用チェックリストとファイルの検証](Setup.md#チェックリストを-1-つにまとめる)

## 動作環境

開発者は構成の異なる複数の PC でゲームの動作を確認しました。 <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows での性能測定にはメモリ 16 GB の PC を使用しました。

🔎 **[8 GB RAM](ROADMAP.md#4-メモリ-8-gb-の-pc-で性能を測定する)** · システムメモリが 8 GB の PC ではまだテストしていません。ビデオメモリは別に扱います。

| 項目 | 現在の開発環境 |
| --- | --- |
| システム | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64。ランチャーのガイドでは、最新の状態に更新した <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 を推奨しています。 |
| ランチャー | **同梱** · <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> · <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> · <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip |
| グラフィック | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU 経由で <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan を使用します。必要な GPU の最低性能と VRAM 容量は検証中です。 |
| ゲーム | ご自身で所有する対応版の <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 用ゲーム本編（1.00）が必要です。通常のプレイには本編だけで十分です。[オフライン練習](Profiles.md#オフライン練習とローカル記録)には、タイトル ID が本編と一致する公式の更新データ 1.02 が必要です。 |
| システムソフトウェア | <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita の公式システムソフトウェア。3.74 以降への対応を目指していますが、現在のビルドで使えるのは 3.74 のみです。 |
| インポート | ゲームフォルダーまたは単体の PKG ファイル。ポータブル版には ZIP、7z、RAR の展開用に <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> が含まれています。 |

### お使いの PC とテスト環境を比較する

テスト用ノート PC は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro、<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS、メモリ 16 GB、2 基の GPU を搭載しています。フレームレートを比較する前に、ゲームが使用した GPU を確認してください。

| お使いの環境 | 最も近いテスト条件 | 確認項目 |
| --- | --- | --- |
| 🔋 内蔵 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon、バッテリー駆動 | [全 10 ミッションの開始直後](Performance.md#radeon-でのキャンペーンテスト) | 同じミッションで電源モードをそろえて比較してください。 |
| 🔌 内蔵 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon、AC 電源接続時 | [ミッション 1 と 7](Performance.md#ac-電源接続時の再テスト) | 同じ行のテスト結果を比較してください。バッテリー駆動時のテストでは比較の基準が異なります。 |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [作戦 1](Performance.md#作戦-1) | この過去のテストでは、ビルドと計測区間が異なります。 |
| 🔎 システムメモリ 8 GB | [実機テストは未実施](ROADMAP.md#4-メモリ-8-gb-の-pc-で性能を測定する) | 4 コア 8 スレッドの CPU と VRAM 4 GB の GPU でテストする予定です。FPS の目安はまだ示せません。 |

<sub>構成が異なる場合は、ミッション、設定、電源モードをそろえ、[自分の PC で 2 回のテスト結果を比較](Comparison.md#2-回のテスト結果を比較する)してください。</sub>

### プラットフォーム

[🗺️ 開発段階](ROADMAP.md#プラットフォーム別の開発順序) · [📊 <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows でのテスト結果](Performance.md) · [🛟 セットアップのヘルプ](../SUPPORT.md#セットアップに関する報告)

| プラットフォーム | 対応状況 |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | 0.0.1 ·<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 を推奨します。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 22H2 への対応も目指しています。 |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android 版や Mod と並行して開発する予定です。最初のテストでは <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS と <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan を使用する予定です。<picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine と <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton での動作は未確認です。 |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux 版や Mod と並行して開発する予定](ROADMAP.md#11-android-への移植を計画する)です。対応機種と最低動作環境は未定です。 |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | 次の段階では、<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植と Vita Sync との連携を進める予定です。最初の対象は <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal を使用する M1 <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac です。<picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel Mac への対応は現時点では予定していません。 |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植後、初代機への移植を計画しています。PC で任天堂のボタン表示を使うのに、ゲーム機向けのビルドは必要ありません。 |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | [未定](ROADMAP.md#wii-u-への移植の可能性)です。<picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch への移植後に検討する可能性があります。 |

<details open><summary><strong>🖥️ <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows の動作環境とフレーム時間</strong></summary>

#### 対応環境と動作要件

2026年12月31日、<a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 向けの初版となる <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1 をリリースしました。 <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 11 x64 を推奨します。<a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 22H2 への対応を目指しています。<picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan ドライバーに対応した GPU が必要です。<a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 をクリーンインストールした環境とメモリ 8 GB の PC での動作は未確認です。

<p>最初の段階では、<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 版と <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android 版の開発に並行して、Mod を制作する予定です。</p>

<p>次の段階では、<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植と Vita Sync との連携を進める予定です。続いて初代 <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> への移植を計画しています。その後、<picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U 版を開発する可能性もありますが、まだ未定です。</p>

<p>マルチプレイは現在利用できません。2027 年に提供を開始する予定です。</p>

[開発の各段階](ROADMAP.md#プラットフォーム別の開発順序) · [マルチプレイ](ROADMAP.md#マルチプレイ)

<a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> の「Assets」で <code>Reclassified-0.0.1-Windows-x64.zip</code> を選んでください。「Source code」のアーカイブには実行可能なランチャーが含まれていません。

<p>今後のバージョン向けに示した構成はテストの目安です。最低要件、フレームレート、公開日は未確定です。この目安だけで機器を購入しないでください。</p>

<p><strong>第1段階。</strong><picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux ではシェーダーのコンパイル、サウンド、操作を確認し、同じミッションで <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows とのフレーム時間の差を調べます。<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android ではまず起動と長時間プレイ時の安定性を確認します。対応機種は未定です。</p>

<p><strong>第2段階。</strong><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS ではユニファイドメモリが 8 GB と 16 GB の環境で <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal の性能を比較します。<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync では、端末間で進行状況を引き継げるか、セーブデータが競合したときにどう動作するかを検証する予定です。</p>

<p><strong>第3段階。</strong>初代 <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch で携帯モードと TV モードを比較します。メモリ使用量、画質、操作への応答を確認します。<picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U 版に取り組むかどうかは、この段階が終わってから判断します。</p>

#### Windows のハードウェア

<p><a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 x64</a> を推奨します。<a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a> では 22H2 x64 を対象としています。ランチャーを開いただけでは、ゲームが正常に描画されるかどうかは確認できません。</p>

ZIP には <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET、<picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2、<picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python、<picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip が同梱されており、個別のインストールは不要です。<picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 と <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan 対応のドライバーが必要です。動作確認は一部の構成で行っています。

<p>これまでの <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows での計測にはシステムメモリ 16 GB を使用しました。8 GB でのテストはこれからです。ビデオメモリは別です。</p>

<p>テスト用ノート PC の構成は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro、<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS、メモリ 16 GB、<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU（VRAM 8 GB）です。</p>

<p>性能の低い PC でのテストには、4 コア 8 スレッド、メモリ 8 GB、VRAM 4 GB の構成を想定しています。この構成で 30 FPS または 60 FPS を安定して維持できるかは未確認です。</p>

<p>展開後のゲーム、更新データ、システムソフトウェア、シェーダーキャッシュ、プロフィールを保存するための空き容量を確保してください。インポート中はアーカイブと展開後のファイルが同時に存在することがあるため、展開前に空き容量を確認します。</p>

#### パフォーマンスとフレーム時間

<p>描画解像度を低めに設定し、30 FPS から始めます。1 フレームに使える時間は 30 FPS で約 33.3 ms、60 FPS で約 16.7 ms です。平均 FPS だけでは瞬間的なカクつきを見落とすことがあります。</p>

<p>「モニタリング」で「フレーム間隔」を選び、シェーダー準備後に電源設定、解像度、垂直同期をそろえて同じ区間を 2 回プレイします。</p>

<p>フレームレートが下がる場合は描画解像度を 1 段階下げます。アンチエイリアスは別に試してください。改善しなければ画質を元に戻し、バックグラウンド処理と電源設定を確認します。</p>
</details>

<details open><summary><strong>🗓️ 各プラットフォームの開発計画と今後の移植の可能性</strong></summary>

#### Linux 試験計画

<p>最初のテストでは、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows との比較用に <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64、メモリ 16 GB、<a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> ドライバーを備えた GPU を想定しています。他のディストリビューションは個別に検証します。</p>

<p><a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> と <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan を引き続き使用する予定です。<a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> とメーカー製ドライバーでそれぞれシェーダーのコンパイル、音声、入力、フレーム間隔の安定性を検証します。</p>

<p>ランチャーのウィンドウ、プロフィールの保存先、ファイルロックの処理を移植する必要があります。<picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine と <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton は未検証です。</p>

#### Android

<p><picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android 版は <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux 版や Mod と並行して開発する予定です。ビルドも対応機種一覧もまだありません。</p>

#### macOS と Apple Silicon

<p>最初のテストには <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a> を搭載した <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> を使う予定です。ユニファイドメモリが 8 GB と 16 GB のモデルを比較し、まず 16 GB のモデルで検証します。必要な <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS の最低バージョンは未定です。</p>

<p><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon でネイティブ実行するには <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64 版が必要です。<a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> を使い、<a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> シェーダーを <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language に変換する予定です。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のシェーダーキャッシュは移行しないでください。</p>

<p>CPU と GPU がメモリを共有します。テクスチャの読み込み、メモリ使用量、ノート PC が温まった後の映像の滑らかさを検証します。<picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel Mac は現在の計画外です。</p>

<p><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植と並行して、Vita Sync を使った同期機能を追加する予定です。現在、この機能は利用できません。</p>

#### 初代 Nintendo Switch

<p><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植後、初代 <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> への移植を予定しています。現時点でコンソール版はありません。必要なシステムソフトウェアのバージョン、空き容量、目標 FPS はテスト後に決定します。</p>

<p>まずメモリの制約、描画、入力を評価し、次に携帯モードとテレビモードでの動作を比較します。互換性は未確認です。</p>

<p><picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console は PC のボタン表示設定です。PC に <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con や <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller を接続した場合は PC 版を使用します。</p>

#### Wii U

<p><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch への移植後、<picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U 版を検討する可能性があります。開発日程は決まっていません。</p>
</details>

## 初回起動

### 📦 ポータブル版 0.0.1

書き込み可能なフォルダーにアーカイブをすべて展開し、<code>App</code> フォルダーと同じ階層にある <code>Reclassified.exe</code> を起動します。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> のソースコードの ZIP ファイルには実行可能なランチャーは含まれていません。

既定では、プロフィール、セーブデータ、設定、ゲームライブラリ、シェーダーキャッシュは <code>Data</code> フォルダーに保存されます。移動する前にゲームとランチャーを終了し、Reclassified フォルダーを丸ごとコピーしてください。移動先で進行状況を確認するまで、元のフォルダーは残しておいてください。

👤 [プロフィールの移行](Profiles.md) · 🛟 [起動時のトラブル対処](../SUPPORT.md) · [ゲームファイル](#3-ゲームをインポートする) · [システムソフトウェア](#4-システムソフトウェアを設定する) · [シェーダーと起動](#5-ファイルを確認してプレイする)

1. <strong>プロフィールを作成します。</strong>アバターと画面の表示言語を選んでください。ニックネームはスペースを入れずに 10–24 文字で入力します。使えるのは半角の英字（A–Z、a–z）、数字（0–9）、記号（`! ? . _ -`）のみです。英大文字、数字、これらの記号をそれぞれ 1 文字以上含めてください。ウィザードは設定の進み具合を随時保存します。[中断した設定を再開する](Profiles.md#プロフィールの設定を再開する)

   ファイルやフォルダーの選択画面のタイトルは、ランチャーの表示言語で表示されます。「開く」や「キャンセル」などの標準ボタンは <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows が提供するため、表示言語が異なる場合があります。
2. 最初のプロフィールでは、画面、グラフィック、サウンド、操作、HUD があらかじめ設定されています。「<strong>ゲームの準備に進む</strong>」は最初のプロフィールの作成時にのみ表示され、初期状態ではチェックが入っていません。「次へ」を選ぶと、ステップ 2～6 で設定を確認、変更できます。同じ設定のままステップ 7 に進むには、先にチェックを入れてください。
3. <strong>「ゲームの準備」を開きます。</strong>ゲームとシステムソフトウェアはどちらから選んでも構いません。検出されたタイトル ID を確認し、使用できる言語を選んで「確認して適用」を押します。初回設定時は「次へ」でも選択内容が適用されます。
4. **プロフィールの作成を完了します。**「次へ」を選び、「チート」と「情報」を確認してから「プロフィールを作成」を選びます。
5. <strong>シェーダーを準備します。</strong>ホーム画面で準備を求められたら、「プレイ」の下にある「シェーダーのコンパイル」を選びます。ドライバーの更新やキャッシュのリセット後は、再度コンパイルが必要になる場合があります。
6. **使用中のプロフィールとエディションを確認します。**[「プレイ」が選べない場合](../SUPPORT.md#プレイを選べないのはなぜですか)は、その下にある 2 つの準備項目を確認してください。

### 開始手順を選ぶ

<details><summary>フォルダー、PKG、アーカイブのいずれかがある場合</summary>

新しいエディションを追加する場合はゲーム本編と、必要に応じて同じ地域の更新データを選びます。選択順は自由です。PUP を含めた場合、ランチャーはまずシステムソフトウェアをインストールします。本編をインストールしてから、対応する更新データを適用します。練習には同じエディションの 1.02 が必要です。

インストール済みのエディションには[再インポートせずに切り替え](#5-ファイルを確認してプレイする)られます。フォルダーの場合は <code>sce_sys</code> を含むフォルダーを選んでください。単体の PKG を ZIP にまとめる必要はありません。アーカイブごとに 1 つのエディションだけを入れてください。本編のみ、対応する更新データのみ、またはその両方をまとめられます。[フォルダー構成と制限を確認](#3-ゲームをインポートする)してください。

ゲームとアップデートをまとめて取り込むには、<code>app0</code> と <code>patch0</code> が入っているフォルダーを選択します。両方のタイトル ID が一致している必要があります。<code>app0</code> を再度取り込んでも、同じタイトル ID の更新データ 1.02 は残ります。1.00 を別に起動するには、新しい空のフォルダーに ZIP を展開し、そちらで <code>app0</code> だけを取り込んでください。バージョンを変更する前にゲームを終了し、[<picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) フォルダーをバックアップしてください。

> バージョン 0.0.2 ではゲームのセットアップで「フォルダー」を選び、1 つの地域版が入っている親フォルダーを指定します。ランチャーはサブフォルダー内の `sce_sys/param.sfo` を読み取り、本編、更新データ、地域、バージョンを判別します。1.00 では本編だけでプレイできます。インポートの完了を確認したら、ゲームはライブラリに保存されています。起動に元のコピーは不要です。インストール先の外にある元のゲームファイルやゲームイメージは削除できます。再インストール用のバックアップは保管してください。直接起動では Data、RecompLauncher 経由では recompdata を含め、インストールフォルダー全体を保管してください。
>
> `app/PCSB00232` + `patch/PCSB00232`

</details>

<details><summary>バックアップまたは更新データしかない場合</summary>

コンテンツ管理で作成したバックアップは復元用に保管してください。ランチャーには直接インポートできません。更新データ 1.02 を使うには、同じタイトル ID の本編 1.00 も必要です。[エディションを確認する](Editions.md) · [コピーに必要な条件を確認する](#2-個人用のコピーを作成する)。

</details>

<details><summary>ゲームはあるが <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のシステムソフトウェアがない場合</summary>

初回は <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトから <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> システムソフトウェア 3.74 をダウンロードするか、未変更の PUP ファイルを選択してください。0.0.2 の「3.74 フォルダー」は以前のインストールで展開済みのシステムソフトウェアを再利用する場合にのみ使います。ランチャーは PUP のサイズと SHA-256 ハッシュ、またはフォルダー内のバージョンファイルと 2 個のモジュールを確認します。

</details>

## 1 手持ちのゲームのエディションを確認する

[タイトル ID とゲームの対応言語を比較](Editions.md)

ゲームカードまたはインストール済みのアプリのメタデータでタイトル ID を確認し、両方のフォルダーに同じ ID を使用してください。本編は 1.00、任意で適用できる更新データは 1.02 に対応しています。更新データだけでは起動できません。言語を選ぶ前に、タイトル ID でエディションを選びます。PCSB00213 と PCSB00232 は同じ欧州版でも対応言語が異なります。

## 2 個人用のコピーを作成する

ご自身が所有するゲームを使い、お使いの機器とお住まいの地域で認められている方法でデータを書き出してください。セーブデータは別途バックアップしておきます。

- <strong>本体のバックアップ。</strong>コンテンツ管理アシスタントを使用できる PC に <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita を接続し、「コンテンツ管理」→「コンテンツをコピーする」→「<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita → パソコン」→「アプリケーション」の順に開きます。一覧にゲームがあれば選んでコピーします。<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony の[アプリケーションの転送方法](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html)と[バックアップ手順](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html)を確認してください。このコピーは復元用です。コンテンツ管理のバックアップはランチャーにインポートできません。
- **フォルダーのコピー。**<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita でゲームファイルを正規の方法で読み取れる状態になっている場合は、カード版では `gro0:app`、インストール版では `ux0:app` の下にある対象タイトルのフォルダーを探します。ファイル名と階層を変えずに、フォルダーごと PC の新しいフォルダーにコピーします。更新データが入っている場合は、`ux0:patch` の該当フォルダーも別途コピーします。転送が完了したことを確認してから接続を解除します。<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のフォルダー構成については [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K のクイックスタート](https://vita3k.org/quickstart)を参照してください。Vita3K とこのランチャーでは、インストール時に使える形式が異なります。
- <strong>既存のパッケージ。</strong>正規の入手先から取得した対応形式の PKG があれば、直接選びます。ランチャーはゲーム本編、更新データ、不足しているライセンスを取得しません。暗号化されたバックアップ、不完全なコピー、改変した実行ファイルは検証に失敗することがあります。ファイル名を変えたり ZIP にまとめたりしても、対応形式にはなりません。

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;米国版の例です。`sce_sys` が直下にあるフォルダーをそれぞれ選びます。元のファイルは書き込み可能なライブラリの外に保管してください。

```text
Base/PCSE00097/
  sce_sys/param.sfo
  eboot.bin
  build.psa
  …
Update/PCSE00097/
  sce_sys/param.sfo
  …
```

## 3 ゲームをインポートする

ローカルプロフィールを作成し、「ゲームの準備」で「フォルダー」または「パッケージ」を選びます。本編と更新データが別々の場合は、どちらを先に選んでも構いません。1 つのアーカイブにまとめる場合も、フォルダーは分けてください。タイトル ID を変更すると、それまでの読み込み元の選択は解除されます。ランチャーは手元のファイルのメタデータを読み取り、タイトル ID とバージョンを確認してから選択を受け付けます。本編は 1.00、任意の更新データは 1.02 を使用してください。この検証に合格しても、実行ファイルやすべてのリソースが一致する保証はありません。

ポータブル版には ZIP、7z、RAR の展開用に <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> が含まれています。 1 つのアーカイブに入れられるのは、本編とそれに対応する更新データがそれぞれ 1 つまでです。未対応バージョンや別のゲームが含まれていると、ランチャーは選択全体を拒否します。パスの重複や暗号化された項目もインポートできません。**0.0.1** · アーカイブ内のアーカイブは別途展開してください。単体の PKG をアーカイブにまとめる必要はありません。 **0.0.2** · ZIP、7z、RAR は 2 階層まで入れ子にできます。1 回のインポートの上限は、アーカイブ 16 個、合計 50,000 項目、展開後の合計サイズ 8 GiB です。

**<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR アーカイブを開けない場合**は、手元のファイルを <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip でテストし、各項目のタイトル ID とバージョンを確認します。現在のランチャーはリンク欄が空の通常の <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 項目にも対応しています。テストに合格してもランチャーが受け付けない場合は、[セットアップの問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)してください。<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip のバージョンと展開後のサイズを記載し、ファイル名、パス、ゲームデータは公開しないでください。

### アーカイブの展開に必要な空き容量を確認する

📦 **インポートする前に** · <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip でアーカイブの最上位階層を開き、すべての項目を選びます。「サイズ」に表示される展開後の合計バイト数を使ってください。「圧縮サイズ」は圧縮後のデータ量なので、必要な空き容量を過小に見積もるおそれがあります。

| 確認項目 | 上限または必要条件 |
| --- | --- |
| アーカイブの内容 | 上限は 50,000 項目、展開後の合計サイズは 8 GiB（8,589,934,592 バイト）です。ディスクの空き容量を増やしても、この上限は変わりません。 |
| 一時ファイル用ドライブ | 展開後のサイズに 256 MiB を加えた容量が必要です。展開後のサイズが 3 GiB の場合、一時ドライブには 3,328 MiB の空き容量が必要です。 |
| ライブラリ用ドライブ | ゲーム本編と更新データのインストール用に、別途空き容量を確保してください。一時ファイルとライブラリを同じドライブに置く場合は、両方の容量が同時に必要です。[実測サイズを参照](Performance.md#ローカルストレージ)してください。 |

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub で一時ファイルに必要な容量を計算](Setup.md#チェックリストを-1-つにまとめる) · 「Archive」を選び、展開後のバイト数だけを入力します。上の例では `3221225472` と入力します。この計算ではアーカイブの内容も各ドライブの空き容量も確認できません。

## 4 システムソフトウェアを設定する

<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony が提供する未改変の公式 PUP を使用してください。現在の <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は 3.74 のみに対応しています。3.74 以降への対応を目指し、新しいバージョンも検証でき次第追加する予定です。

| ファイル | 結果 |
| --- | --- |
| <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 公式の未改変の 3.74 PUP | ヘッダー、サイズ、<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 が一致すれば使用できます。ランチャーはインストール前に手元のファイルを再検証します。 |
| 📂 **3.74 フォルダー** · 0.0.2 | 以前のインストールで展開した 3.74 フォルダーを指定します。PUP ファイルだけがある場合は、ファイルを直接選択してください。 `Data/Library/firmware/3.74` · `recompdata/Library/firmware/3.74` |
| <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony がその後に公開したバージョン | そのバージョンへの対応が明記されたランチャーの公開をお待ちください。バージョン番号が大きいだけでは互換性を判断できません。 |
| 古い PUP、改変済みの PUP、不完全な PUP、出所不明の PUP | 使用できません。元のファイルを <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony から直接入手してください。ファイル名を変えても中身は変わりません。 |

<a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトからダウンロードするにはインターネット接続が必要です。未変更の PUP または準備済みの 3.74 のフォルダーはオフラインでも検証できます。

**システムソフトウェアがまだ見つからないと表示される場合**も、既存のフォルダーは残してください。ランチャーはランタイムと同じファイル一覧に基づき、インストール済みのバージョンの記録と 2 つの必須モジュールを確認します。フォルダー名だけではインストールが完了しているか判断できません。元の PUP をもう一度選ぶか「ダウンロード」を使い、システムソフトウェアの状態表示を確認してください。

公式の 3.74 PUP のサイズは 133,834,240 バイトです。手元のファイルを <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell で確認する場合は、ファイルがあるフォルダーで、実際のファイル名に置き換えて次のコマンドを実行します。

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 ファイルを確認してプレイする

[🔒 「プレイ」が選べない](../SUPPORT.md#プレイを選べないのはなぜですか) · [🪟 ウィンドウが空白または画面が真っ黒になる](../SUPPORT.md#起動時の問題と画面の暗転)

1. ゲームの言語を選んでください。未適用の変更を保存するには「確認して適用」、現在の設定を検証するには「確認」を選びます。インストール済みのエディションは、再インポートせずに切り替えられます。

   🛠️ **クイックスタート** · ランチャーがお手持ちのゲームの地域とバージョンを判別し、対応するコンパイル済みの <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 用実行ファイルを自動で選択します。お使いの PC でゲームのコードをコンパイルする必要はありません。 インポートが完了するまでお待ちください。案内が表示されたら、GPU 用のシェーダーを準備してからプレイを開始してください。
2. ゲームとシステムソフトウェアの状態表示を確認してください。更新データを選んだ場合は、エディションとバージョンも確認します。
3. メインメニューに戻ります。「プレイ」の下に「シェーダーのコンパイル」が未完了と表示されたら、選択して完了まで待ちます。エディションの切り替えやグラフィックドライバーの更新後は、シェーダーキャッシュを作り直す必要がある場合があります。
4. 使用中のプロフィールを確認し、「プレイ」を選びます。ボタンが無効なままなら、すぐ下に表示された未完了の手順を進めてください。

<strong>エディションの選択を保存するには。</strong>インストール済みのエディションが 1 つだけで、保存した選択内容と異なる場合、ランチャーがそのエディションを一時的に表示することがあります。選択を保存するには、言語がすでに強調表示されていてもその言語を選び直し、「確認して適用」を押します。キャンセルすると保存済みのエディションは変わりません。複数のエディションがあり、どれも選択されていない場合は、先にタイトル ID を選んでください。

ゲーム、PUP、セーブデータ、書き出したプロフィールは公開しないでください。ハッシュの一致で確認できるのはファイルが同一であることだけです。スクリーンショットや報告を共有する前に、個人情報を含むパスや通知を除いてください。

---

[はじめに](../README.md#はじめに) · [初回起動](#初回起動) · [操作を設定](PLAYER.md#操作)

[ゲームの準備と初回起動](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### 2 回目のセッションを開始する

名前とアバターを確認してプロフィールを選びます。「ゲームの準備」でエディションを確認し、「プレイ」を押してください。準備済みのファイルは同じ PC の別のプロフィールでも使えます。ドライバーの更新や描画倍率の変更後は、シェーダーの再準備を求められていないか確認してください。

**「プレイ」が使えない場合**は、すぐ下に表示された未完了の手順を確認します。[「ゲームの準備」→「データベース」](Profiles.md#データベースでファイルを探す)で元のパッケージや準備済みのフォルダーを探せます。「情報」でプロフィール、シェーダー、HUD などを検索すれば、ブラウザーを開かずに解説を読めます。

## 更新

**どのバージョンが表示されていますか？** タイトルバーとプロフィールメニューには、インストール済みの <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified のバージョンが表示されます。「ゲームの準備」にはゲームのバージョンが表示され、<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita のシステムソフトウェアは別に確認されます。例えば、任意の更新データを使わない場合、3.74 と 1.00 が並んで表示されても正常です。

| 変更内容 | 確認項目 |
| --- | --- |
| <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified のビルド | 直接起動 · プロフィールメニューでバージョン番号を選ぶと、インストール済みのビルドの変更履歴があれば読めます。このビルドでは「更新を確認」の更新元が設定されていません。ビルドを切り替える前に、[各プレイヤーのプロフィールをエクスポート](Profiles.md#移行元の-pc-での作業)してください。リポジトリの ZIP ではランチャーを更新できません。RecompLauncher 経由で起動するとデータは recompdata に保存され、更新は RecompLauncher が管理します。 |
| ゲーム本編 · 1.00 | [タイトル ID を確認](Setup.md#手持ちのエディションを選ぶ)してください。更新データしかない場合は、先にゲーム本編をインポートします。1.00 のパッケージは更新データなしでも使えます。[プレイを確認した範囲](Editions.md#結果の読み方)は別に記録しています。 |
| ゲームの公式更新データ · 1.02 | 本編 1.00 はそのまま残してください。本編と更新データのタイトル ID が一致することを確認し、[更新データをインポート](#3-ゲームをインポートする)します。システムソフトウェアをダウンロードしても、この更新データは入手できません。 |
| <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita のシステムソフトウェア · このビルドでは 3.74 のみ | <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトからダウンロードするにはインターネット接続が必要です。未変更の PUP または準備済みの 3.74 のフォルダーはオフラインでも検証できます。 |
| グラフィックドライバー | 「プレイ」の下でシェーダーの準備状況を確認します。未完了の場合は、準備が終わってから[パフォーマンスを比較](Comparison.md#2-回のテスト結果を比較する)してください。 |

<details>
<summary>ビルドの変更前後に確認すること</summary>

**変更前** · セッションを終えてランチャーに戻ります。前回エクスポートしたファイルは上書きせず、新しいファイルを別名で保存してください。プロフィールの ZIP には個人情報が含まれ、暗号化もされていません。公開しないでください。

**変更後** · 選択中のプレイヤー、タイトル ID、ゲームのバージョンを確認します。[プロフィールのチェックリスト](Profiles.md#移行結果を確認する)を使い、見覚えのあるチェックポイント、HUD のプリセット、獲得済みのトロフィー数を比較してください。進行状況がおかしい場合は、[新たにセーブする前にプレイを中断](Profiles.md#進行状況が見つからない場合)してください。

以下の内容を自分専用のメモにコピーして、2 回のセッションを比較してください。

```text
変更前 / 変更後のランチャーのビルド
変更前 / 変更後のタイトル ID とゲームのバージョン
システムソフトウェアの検証結果
ドライバーのバージョンとシェーダーの準備状況
チェックポイント、HUD のプリセット、トロフィー数
最初に気付いた違い
```

</details>

**以前は使えた機能が動かなくなりましたか？** 同じ操作が前のビルドでは成功していた場合は、[リグレッションを報告](Reports.md#以前は動作していましたか)してください。セットアップが一度も完了していない場合は、[最初につまずいた手順を特定](../SUPPORT.md#セットアップに関する報告)してください。古いビルドを再インストールしなくても、確認した現象を報告できます。

## ランチャーの解説

<details open><summary><strong>🎮 PC のセットアップ、プロフィール、メインメニュー</strong></summary>

#### Windows 11、Windows 10、PC の設定

<p><strong>推奨システム。</strong> 最新の更新プログラムを適用し、正規のライセンスで認証した <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 を使用してください。個人用 PC には Home または Pro が適しています。ランチャーに <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a> の契約は不要です。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のプロダクトキーを求めたり、ライセンス認証を管理したりすることもありません。</p>

<p><a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a> との互換性。 <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 Home と Pro の標準サポートは 2025 年 10 月 14 日に終了しました。LTSC 版と拡張セキュリティ更新プログラムには別の日程が適用されます。互換性は OS のビルド、ドライバー、システムコンポーネントによって異なります。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 のすべてのバージョンを検証したわけではありません。</p>

<p>ポータブル版には <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> と <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> が含まれています。画面が真っ白な場合は、<code>App</code> フォルダーがあるか確認し、別のフォルダーにアーカイブを展開し直してください。ゲームには、グラフィックカードまたは PC のメーカーが提供する <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> 対応ドライバーが必要です。</p>

#### 初回設定とカスタマイズ

<p>初回起動時やプロフィールの追加時に、鉛筆のアイコンを押して 27 種類のアバターから 1 つ選びます。メニューの言語を選んでください。ニックネームはスペースを入れずに 10–24 文字で入力します。使えるのは半角の英字、数字、記号（<code>! ? . _ -</code>）のみです。英大文字、数字、これらの記号をそれぞれ 1 文字以上含めてください。</p>

<p>進行状況は 9 段階で表示されます。最初のプロフィールでは、画面、グラフィック、サウンド、操作、HUD があらかじめ設定されています。「<strong>ゲームの準備に進む</strong>」は最初のプロフィールの作成時にのみ表示され、初期状態ではチェックが入っていません。「次へ」を選ぶと、ステップ 2～6 で設定を確認、変更できます。同じ設定のままステップ 7 に進むには、先にチェックを入れてください。</p>

<p><strong>初期設定</strong> · フルスクリーンで起動し、垂直同期はオン、フレームレートの上限は 60 FPS、視野角は 90°、レンダリング倍率は 2 倍です。4 項目の音量はすべて 100% です。入力デバイスは自動で選択されます。HUD の字幕の表示倍率は 65% です。</p>

<p>設定は自動で保存されます。「戻る」と「次へ」で手順を切り替えます。名前を保存すると次回も続きから設定できます。「プロフィールを作成」でメインメニューが開きます。</p>

<p>最初のプロフィールは必須です。追加のプロフィールの作成を取り消すには、進行状況バーの下の「キャンセル」を選び、2秒後に「中断」を選んでください。その後、どのプロフィールが選択されているか確認してください。</p>

#### メインメニューと起動の流れ

<p><strong>はじめに。</strong> メインメニューでプロフィールを選びます。「プレイ」ボタンが無効な場合は、その下の項目を確認します。まずゲームとシステムソフトウェアを確認し、次にシェーダーを準備してください。画面、グラフィックス、操作、HUD、サウンドはミッション開始前に設定できます。</p>

<p><strong>変更の保存。</strong> 通常の設定は変更するとすぐに反映されます。変更を残すには「保存」を選択します。終了時に確認画面が表示された場合は、「保存」または「キャンセル」を選択します。名前付きのプリセットは別途作成します。</p>

<p><a href="PLAYER.md#メニューの音楽">メニューの音楽</a>。ホーム画面でレコードを選ぶと、音楽の一時停止と再生を切り替えられます。曲を読み込めなかった場合は、もう一度レコードを選んでください。波形をマウスや指でドラッグすると、再生位置を変更できます。レコードのボタンにフォーカスがある状態で <kbd>Tab</kbd> キーを押すと、再生バーに移動します。左右の矢印キーを押すと、1 秒ずつ前後に移動します。コントローラーでは、再生バーを選んで決定ボタンを押し、方向キーの左右で再生位置を調整します。調整を終えるには、決定ボタンか戻るボタンを押してください。</p>

<p><strong>リンクと機能の提供状況。</strong> ホーム画面下部の左側の QR コードから <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> を開けます。支援者一覧のリンク先は <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> です。「情報」の上部にある 3 つの QR コードからは、<a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC の <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub プロフィール</a>、<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>、<a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> を開けます。リポジトリのアーカイブにはソースコードとドキュメントが含まれます。実行可能なランチャーは Releases からダウンロードしてください。Mod と Native Sync はまだ利用できません。現在のメニューでは「Native Sync」と表示されます。<a href="ROADMAP.md#プラットフォーム別の開発順序">ロードマップ</a>には今後の予定として Vita Sync との連携を記載しています。</p>

[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;月額支援 ↗](https://boosty.to/vasyanvc) · [₽ 1 回限りの寄付 ↗](https://boosty.to/vasyanvc/donate) · [支援方法の選び方](Projects.md#支援方法の選び方)
</details>

<details open><summary><strong>📦 パッケージ、アーカイブ、一時ファイル</strong></summary>

#### お手持ちのゲームとシステムソフトウェア

<p><strong>元のファイル。</strong> ゲームの準備画面で、お手持ちのゲームから取得したフォルダーまたはパッケージを選びます。法令とライセンスで認められている場合は、手元のゲームのイメージをローカルに作成できます。地域と更新バージョンを合わせてください。異なるエディションのパッケージは互換性がない場合があります。</p>

<p><strong>システムソフトウェア。</strong> システムソフトウェアは別途用意してください。入手と使用の際は提供元の利用条件に従ってください。PUP ファイルのインストール手順はシステムソフトウェアの項目を参照してください。</p>

<p><strong>検証。</strong> 「確認」を選ぶと、インストール済みファイルの状態が更新されます。「準備完了」は技術的な互換性の確認結果です。ファイルの出所を証明したり、使用権を付与したりするものではありません。データベースで読み込み元と準備済みのデータの場所を確認できます。</p>

<p><strong>セーブデータ。</strong> 新しいプロフィールを作成するか、自分のアーカイブをインポートしてください。インポートやリセットの前に進行状況をバックアップしてください。元のゲーム、更新データ、個人ファイルは作業用ライブラリとは別に保管してください。</p>

#### ゲームの準備とバージョンの確認

<p><strong>はじめに。</strong> ゲームのフォルダーまたはパッケージと、システムソフトウェアを指定してください。選ぶ順序は自由です。通常のプレイには本編 1.00 で十分です。練習には対応する更新データ 1.02 が必要です。言語を選び、「確認して適用」を押します。初期設定中は「次へ」でも変更を適用できます。 ゲームとアップデートをまとめて取り込むには、<code>app0</code> と <code>patch0</code> が入っているフォルダーを選択します。両方のタイトル ID が一致している必要があります。</p>

<p><strong>地域別のエディション。</strong> PCSE00097（<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;米国）、PCSB00213（<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;欧州）、PCSB00232（<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ロシア・<picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ポーランド）、PCSG00135（<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本）は個別のフォルダーを使用します。ランチャーはバージョン 1.00 に対応する実行ファイルを自動で選びます。更新データ 1.02 とゲーム本編のタイトル ID が一致している必要があります。対応言語はエディションによって異なります。一部の拡張機能やチートは 1.02 向けです。</p>

<p><strong>ゲームのエディションの切り替え。</strong> 「ゲームの準備」でインストール済みのエディションと使用できる言語を選びます。同じファイルを再インポートする必要はありません。「確認して適用」を選び、シェーダーの準備状況を確認します。選択内容は使用中のプロフィールに保存されます。進行状況を分けたい場合は、別々のプロフィールを使用してください。</p>

<p><strong>フォルダーとパッケージ。</strong> 展開済みの場合はゲームのフォルダーを指定します。パッケージの選択画面では PKG、ZIP、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR を選べます。拡張子が合っていても、ファイルの内容が必要な構成になっていないと読み込めません。更新データだけではゲーム本体の代わりになりません。ファイルを選ぶ順序は自由です。PUP を含めた場合は、PUP、本編、対応する更新データの順にインストールされます。</p>

<p><strong>検証が失敗した場合。</strong> フォルダーにアクセスできるか、ドライブに空きがあるか、パッケージのバージョンが合っているかを確認してください。再インポートの前に進行状況をバックアップしてください。他の人の環境から取得したファイルを混ぜないでください。別のエディションをインポートする前に、<a href="Editions.md#ゲームの対応言語を調べる">各タイトル ID の対応言語を確認</a>してください。</p>

#### ZIP、7z、RAR、PKG のインポート

<p>「ゲームの準備」で「パッケージ」を選択します。ポータブル版には ZIP、7z、RAR の展開用に <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> が含まれています。PKG ファイルはそのまま選択できます。</p>

<p><strong>同じアーカイブにまとめられるもの。</strong> 1 つのアーカイブには同じエディションのファイルだけを入れます。ゲーム本体 1 つと更新データ 1 つをまとめても、どちらか一方だけでも構いません。インポート時に PKG ファイルと sce_sys/param.sfo を含むフォルダーを探します。0.0.1 · アーカイブ内のアーカイブは別途展開してください。単体の PKG をアーカイブにまとめる必要はありません。 0.0.2 · ZIP、7z、RAR は 2 階層まで入れ子にできます。1 回のインポートの上限は、アーカイブ 16 個、合計 50,000 項目、展開後の合計サイズ 8 GiB です。</p>

<p><strong>手動での展開。</strong> お手持ちのアーカイブを <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip で開き、「展開」を選んで別の空のフォルダーを指定します。フォルダー構成は維持してください。展開したファイルが PKG の場合はランチャーでそのファイルを選びます。展開済みのゲームの場合は、直下に sce_sys があるフォルダーを選びます。異なるエディションのフォルダーは統合しないでください。</p>

#### インポートの制限と一時ファイル

<p><strong>展開前の確認。</strong>インポート機能はアーカイブの一覧を調べ、暗号化された項目、リンク、重複パス、展開先の外を指すパスを拒否します。上限は 50,000 項目、展開後の合計サイズは 8 GiB です。</p>

<p><strong>ディスクの空き容量。</strong> ランチャーの一時フォルダーがあるドライブには、展開後のゲームファイルの容量に加えて 256 MiB 以上の空きが必要です。ライブラリを同じドライブに保存する場合は、その分の空き容量も確保してください。</p>

<p><strong>展開後の確認。</strong> 展開の制限時間は 5 分です。展開後にファイルのパス、パッケージの種類、ゲームのエディションを確認します。通常の終了処理で作業用の一時フォルダーを削除します。これらの確認だけではファイルの出所を保証できません。信頼できる提供元のアーカイブを使用してください。</p>
</details>

<details open><summary><strong>💾 システムソフトウェア、言語、保存先</strong></summary>

#### システムソフトウェアのダウンロードとインストール

<p>初回は <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトから <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> システムソフトウェア 3.74 をダウンロードするか、未変更の PUP ファイルを選択してください。0.0.2 の「3.74 フォルダー」は以前のインストールで展開済みのシステムソフトウェアを再利用する場合にのみ使います。ランチャーは PUP のサイズと SHA-256 ハッシュ、またはフォルダー内のバージョンファイルと 2 個のモジュールを確認します。</p>

<p><strong>ダウンロードボタンの動作。</strong> ランチャーはメーカーのページにアクセスし、システムアップデートを探します。提供状況はメーカーによって決まり、アドレス、対象地域、利用条件が変わる場合があります。ダウンロードに失敗した場合は、以前に正規の方法で入手した対応ファイルを選択できます。PSVUPDAT.PUP のリンクから <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony のシステムソフトウェアの案内ページを開けます。ファイルが見つからないと引き続き表示される場合は、フォルダーを残したまま、「ダウンロード」または元の 3.74 PUP を使って<a href="#4-システムソフトウェアを設定する">システムソフトウェアを再インストール</a>してください。ランチャーはバージョンの記録と 2 つの必須モジュールを確認します。</p>

<p><strong>個別のアップデート。</strong> システムソフトウェアの更新とゲームの更新は別々です。一方をインストールしても他方は更新されません。システムソフトウェアのダウンロードには、ステージ、セーブデータ、ゲームの更新データは含まれません。</p>

#### ランチャー言語、ゲーム言語、地域

<p><strong>ランチャーの言語。</strong> ゲームの言語を適用すると、ランチャーとオーバーレイの言語も切り替わります。その後、プロフィールメニューで表示言語を変更できます。選択内容は使用中のプロフィールに保存され、項目名、メッセージ、スキップの案内、ローカルトロフィーの通知に反映されます。ゲーム内のテキスト、セリフ、映像は変わりません。</p>

<p><strong>ゲームの言語。</strong> ランチャーは選んだ言語がインストール済みのファイルに含まれるか確認します。希望の言語がない場合は、エディションとファイルを確認してください。言語を選んでも翻訳データのダウンロードや不足している音声の補完は行われません。</p>

<p><strong>地域とデータの移行。</strong> 地域によってエディションが異なります。別のエディションにセーブデータを移す前にバックアップしてください。言語が同じでも、別のエディションで進行状況や更新データが使えるとは限りません。</p>

#### データベース、作業ファイル、バックアップ

<p><strong>ファイルの場所。</strong> 「ゲームの準備」→「データベース」でインストール済みのエディションを選ぶと、元のパッケージ、展開したファイル、メディア、素材、システムソフトウェア、プロフィール、ランチャー、診断ファイルの場所を確認できます。「表示」でファイルを選択し、「開く」でフォルダーを開きます。表示される項目は利用可能なデータによって異なります。</p>

<p><strong>ディスクへの書き込み。</strong> インポート、展開、準備、設定変更、ゲームのプレイ時に PC 上のファイルが作成または更新されます。元のゲームイメージとシステム更新ファイルのコピーは別に保管してください。ライブラリは作業用の保存先です。</p>

<p><strong>ファイルを移動する前に。</strong> ゲームを終了し、ファイル操作が完了するまで待ってください。必要なプロフィールは個別にエクスポートします。移動後は以前のコピーを削除する前に、ライブラリが認識され、プロフィールと進行状況が正しく読み込まれることを確認してください。</p>
</details>

---

<sub>[↑ 初回起動に戻る](README.md#初回起動) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
