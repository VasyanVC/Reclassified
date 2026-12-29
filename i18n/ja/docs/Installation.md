# 手持ちの PS Vita 版の準備から初回起動まで

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Installation.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Installation.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Installation.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Installation.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Installation.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Installation.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Installation.md) **[<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](Installation.md)**

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#はじめに) › [ガイド一覧](README.md) › [🎮 初回起動](README.md#初回起動)</sub>

> [!IMPORTANT]
> このガイドは、内部<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsランチャーをカバーしています。ドキュメンテーション ZIP にはインストーラーはありません。元の<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vitaゲームと[公式システムソフトウェア](#4-システムソフトウェアを設定する)のあなた自身の合法的に購入したコピーが必要です。アップデートを使用する場合は、IDのタイトルをベースゲームにマッチします。

[あなたのエディションのチェックリストを入手する](Setup.md) · [インポート方法の選択](Setup.md#インポート方法) · [セットアップの問題を報告](../SUPPORT.md#セットアップに関する報告)

[動作環境](#動作環境) · [初回起動](#初回起動) · [インポート](#3-ゲームをインポートする) · [システムソフトウェア](#4-システムソフトウェアを設定する) · [次回の起動](#2-回目のセッションを開始する) · [更新](#更新)

[オフラインチェックリストとファイル検証](Setup.md#チェックリストを-1-つにまとめる)

## 動作環境

システムRAMの8 GBでPCをテストする予定です。16 GB を使用した日付の <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のテスト。8 GBの安定した性能は、未検証のままです。ビデオメモリは別々です。

| アイテム | 現在の開発セットアップ |
| --- | --- |
| システム | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64。ランチャーガイドは、最新のWindows 11インストールを推奨しています。 |
| ランチャー | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2ランタイムは別途必要です。内部パッケージには、.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET、<picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python通訳者、サポートスクリプトが含まれます。 |
| グラフィック | SDL3 GPUによる<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan。 GPUとVRAMの最小値はまだ評価されています。 |
| ゲーム | 1.00で<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vitaエディションをマッチングしました。ノーマルプレイはベースゲームで動作します。オフラインの練習は、同じタイトルIDの公式1.02アップデートが必要です。 · [オフライン練習](Profiles.md#オフライン練習とローカル記録) |
| システムソフトウェア | 公式<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vitaシステムソフトウェア。 ターゲット3.74以降。 現在のバージョン3.74のみ。 |
| インポート | ゲームディレクトリまたはスタンドアロンPKG。 [<picture><img src="../../../docs/marks/archive.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZIP](https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5)、[<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z](https://www.7-zip.org/7z.html)、[<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR](https://www.rarlab.com/)の処理は、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zipのローカルインストールを使用します。 |

### お使いの PC とテスト環境を比較する

テスト ラップトップは動くこと <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 プロと <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS , 16 GB のりょう RAM そして2つのグラフィック プロセッサ。フレームレートを比較する前に使用されるゲームをGPUにチェックしてください。

| あなたのセットアップ | 最も近い参照 | 確認項目 |
| --- | --- | --- |
| 🔋 電池の統合された<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon | [ミッション・エントランス10](Performance.md#radeon-でのキャンペーンテスト) | 同じミッションとパワーモードを比較します。 |
| 🔌 AC電源に<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeonを統合 | [ミッション 1 と 7](Performance.md#ac-電源接続時の再テスト) | 同じ列内の実行を比較します。電池テストは異なるベースラインを使用しました。 |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [作戦 1](Performance.md#作戦-1) | この履歴テストでは、異なるバージョンとサンプリングウィンドウを使用しました。 |
| 🔎 8 GBシステム RAM | [ハードウェアテストの終了](ROADMAP.md#4-メモリ-8-gb-の-pc-で性能を測定する) | 4コア、8スレッド CPU そして、 GPU とりあえる 4 GB のりょう VRAM テストを予定しています。 いいえ FPS お見積りも承っております。 |

<sub>異なるハードウェア? 自分の2つの実行を比較する PC 同じミッション、設定、パワーモードを使って。 · [自分の PC で 2 回のテスト結果を比較](Comparison.md#2-回のテスト結果を比較する)</sub>

### プラットフォーム

[🗺️ 開発段階](ROADMAP.md#プラットフォーム別の開発順序) · [📊 <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsテスト結果](Performance.md) · [🛟 セットアップのヘルプ](../SUPPORT.md#セットアップに関する報告)

| プラットフォーム | 交通アクセス |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | 現在の開発バージョン。 <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 が推奨されます。 Windows 10 22H2 は互換性のあるターゲットです。 |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android と mods と一緒に計画しました。最初のテストは<picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS、<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkanで意図されています。<picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine と <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton は未確認です。 |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](ROADMAP.md#11-android-への移植を計画する) と mods と一緒に計画されています。サポートされているデバイスと最小限の要件はまだ決定されています。 |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | 次のフェーズでVita Syncで計画されている。最初のターゲットは、MetalでM1 <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Macです。<picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel Macは現在の計画外にあります。 |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOSポートの後に元のコンソールにポートを計画しています。<picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo ボタンプロンプトを使用して PC はコンソールバージョンを必要としません。 |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | 暫定的。私達は<picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch段階の後で港を探検できます。 · [未定](ROADMAP.md#wii-u-への移植の可能性) |

<details open><summary><strong>🖥️ <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows仕様とフレーム時間</strong></summary>

#### 対応環境と動作要件

<p>現在の内部テスト版は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 で動作します。どの段階でも、パフォーマンスの最適化と安定性の向上に取り組み、ランチャーとそのインターフェースを改善し続けます。</p>

<p>最初の段階では、<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 版と <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android 版の開発に並行して、Mod を制作する予定です。</p>

<p>次の段階では、<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植と Vita Sync との連携を進める予定です。続いて初代 <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> への移植を計画しています。その後、<picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U 版を開発する可能性もありますが、まだ未定です。</p>

<p>マルチプレイはまだ利用できません。<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux 版、<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android 版、Mod の開発中か、<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植中に提供を開始する可能性があります。開始日は未定です。</p>

[開発フェーズ](ROADMAP.md#プラットフォーム別の開発順序) · [マルチプレイ](ROADMAP.md#マルチプレイ)

<p>各プラットフォームは、互換性のあるランチャーとランタイムを必要とします。公開版はありません。<a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>にバージョンが公開されている場合は、オペレーティングシステム、CPUアーキテクチャ、およびダウンロード前にバージョンを確認してください。</p>

<p>今後のバージョン向けに示した構成はテストの目安です。最低要件、フレームレート、公開日は未確定です。この目安だけで機器を購入しないでください。</p>

#### Windows のハードウェア

<p>プリファー<a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64。<a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2">Windows 10 x64</a>の互換性ターゲットは22H2です。<a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>ドライバと<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2ランタイム</a>を確認します。ホーム画面に到達すると、ランチャーが起動してプロファイルをロードしたことを確認します。ゲームの設定とゲームプレイでは、別々のチェックが必要です。</p>

<p>現在の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows測定は、システムRAMの16 GBを使用します。 8 GBのテストはまだ終了しています。 ビデオメモリは別です。</p>

<p>テスト用ノート PC の構成は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro、<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS、メモリ 16 GB、<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU（VRAM 8 GB）です。</p>

<p>4コア8スレッド、メモリ8 GB、VRAM 4 GB の構成も試験候補です。30 または60 FPS の安定動作は未確認です。</p>

<p>展開後のゲーム、更新データ、システムソフトウェア、シェーダーキャッシュ、プロフィールの保存に必要な空き容量を確保してください。インポート中はアーカイブと展開後のファイルが同時に存在することがあります。</p>

#### パフォーマンスとフレーム時間

<p>低い描画解像度と30 FPSから始めます。1フレームは30 FPSで約33.3 ms、60 FPSで約16.7 msです。平均値だけでは瞬間的な遅延が分かりません。</p>

<p>「モニタリング」で「フレーム間隔」を選び、シェーダー準備後に電源設定、解像度、垂直同期をそろえて同じ区間を 2 回プレイします。</p>

<p>フレームレートが下がる場合は描画解像度を 1 段階下げます。アンチエイリアスは別に試してください。改善しなければ画質を元に戻し、バックグラウンド処理と電源設定を確認します。</p>
</details>

<details open><summary><strong>🗓️ プラットホームの計画および可能な未来の港</strong></summary>

#### Linux 試験計画

<p>最初のテストでは、Windows との比較用に <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64、メモリ 16 GB、<a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> ドライバーを備えた GPU を想定しています。他のディストリビューションは個別に検証します。</p>

<p><a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> と <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan を引き続き使用する予定です。<a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> とメーカー製ドライバーでそれぞれシェーダーのコンパイル、音声、入力、フレーム間隔の安定性を検証します。</p>

<p>ランチャーのウィンドウ、プロフィールの保存先、ファイルロックの処理を移植する必要があります。<picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine と <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton は未検証です。</p>

#### Android

<p><picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Androidでは<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linuxとmodsの併用を予定しています。バージョンやデバイスの互換性リストは使用できません。</p>

#### macOS と Apple Silicon

<p>最初のテストには <a href="https://support.apple.com/en-sg/120282">macOS Sequoia 15</a> を搭載した <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> を使う予定です。ユニファイドメモリが 8 GB と 16 GB のモデルを比較し、まず 16 GB のモデルで検証します。必要な <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS の最低バージョンは未定です。</p>

<p><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon でネイティブ実行するには <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64 版が必要です。<a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> を使い、<a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> シェーダーを <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language に変換する予定です。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のシェーダーキャッシュは移行しないでください。</p>

<p>CPU と GPU がメモリを共有します。テクスチャの読み込み、メモリ使用量、ノート PC が温まった後の映像の滑らかさを検証します。<picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel Mac は現在の計画外です。</p>

<p><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植と並行して、Vita Sync を使った同期機能を追加する予定です。現在、この機能は利用できません。</p>

#### 初代 Nintendo Switch

<p><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植後、初代 <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> への移植を予定しています。現時点でコンソール版はありません。システム要件、空き容量、目標 FPS は試験後に決定します。</p>

<p>メモリの制約、描画、入力を評価したうえで、携帯モードとテレビモードでテストする必要があります。互換性は未確認です。</p>

<p><picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console は PC のボタン表示設定です。PC に <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con や <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller を接続した場合は PC 版を使用します。</p>

#### Wii U

<p>Nintendo Switchフェーズ後に<picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii Uポートを探索することができます。開発作業は予定されていません。</p>
</details>

## 初回起動

**内部の設置を一緒に保って下さい。**<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedを起動し、ランチャーのショートカットから起動します。プレビューフォルダは、インストールの他の部分に依存して、プロファイルをロードし、ゲームを準備します。そのフォルダに移動したら、任意のプレーヤーデータを変更する前にインストールを確認してください。 · [インストールを確認する](../SUPPORT.md#起動時の問題と画面の暗転)

1. **プロフィールを作成します。**アバターと画面の表示言語を選んでください。ニックネームはスペースを入れずに 10–24 文字で入力します。使えるのは半角の英字（A–Z、a–z）、数字（0–9）、記号（`! ? . _ -`）のみです。英大文字、数字、これらの記号をそれぞれ 1 文字以上含めてください。ウィザードは設定の進み具合を随時保存します。中断した設定を再開する · [中断されたセットアップを再開する](Profiles.md#プロフィールの設定を再開する)

   ランチャーは、ファイルとフォルダピッカーのタイトルにインターフェイス言語を使用します。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsは、OpenやCancelなどの標準ボタンを用意しているため、その言語は異なる場合があります。
2. **ディスプレイ、グラフィック、サウンド、コントロール、HUDの設定を選択します。** 後でパフォーマンスを比較したい場合は、デフォルトで開始します。
3. **ゲームのセットアップを開きます。**いずれかの注文でゲームとシステムソフトウェアを選択します。検出されたタイトルのIDを確認し、利用可能な言語を選択し、チェックを選択して適用します。初期設定では、次のオプションも適用されます。
4. プロファイルの作成を完了します。 [次へ] を選択し、チートと情報を確認し、[プロファイルの作成] を選択します。
5. **シェーダーを用意します。**ホーム画面で、プロンプトが表示された場合、再生中のシェーダーコンパイルを選択します。ドライバの更新またはキャッシュのリセットは、別のコンパイルが必要な場合があります。
6. **アクティブなプロファイルとエディションを確認します。** 再生がロックされている場合は、その下に2つの準備行を確認してください。 · [プレイがロックされたままの場合](../SUPPORT.md#プレイを選べないのはなぜですか)

### 開始手順を選ぶ

<details><summary>フォルダ、PKG、アーカイブ</summary>

新しいエディションでは、ベースゲームを選択し、オプションで、マッチング地域のアップデートを選択します。任意の順序でファイルを選択できます。PUP を含めると、ランチャーが最初にシステムソフトウェアをインストールします。マッチング更新前にベースゲームをインストールします。練習は、そのエディションの1.02が必要です。既にインストールされている場合は、再度インポートせずに切り替えます。フォルダの場合は、<code>sce_sys</code> を含むディレクトリを選択します。PKGはZIPのラッパーを必要としません。アーカイブごとに1つのエディションを使用します。ベースゲーム、マッチングアップデート、または両方をパッケージ化できます。レイアウトと制限をチェックします。 · [再びそれを輸入しないで転換して下さい](#5-ファイルを確認してプレイする) · [レイアウトと限界をチェックする](#3-ゲームをインポートする)

</details>

<details><summary>バックアップまたは更新のみ</summary>

回復のためのコンテンツマネージャのバックアップを保持してください。ランチャーは直接インポートできません。1.02アップデートでは、1.00ベースと同タイトルIDが必要です。[エディションを識別する](Editions.md) · コピーの要件を見直します。 · [コピーの要件を確認する](#2-個人用のコピーを作成する)

</details>

<details><summary>私はゲームを持っていますが、まだ<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaシステムソフトウェアが必要です</summary>

ゲームのセットアップでは、ダウンロードまたは独自のPUPを選択します。現在のバージョンでは、ゲームアップデートとは別に3.74 PUPをチェックします。ファイルサイズと<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256をチェックします。 · [ファイルサイズとSHA-256をチェックする](#4-システムソフトウェアを設定する)

</details>

## 1 手持ちのゲームのエディションを確認する

[タイトルIDとゲーム言語を比較する](Editions.md)

カードまたはインストールされたアプリケーションのメタデータでタイトルIDを確認してください。両方のフォルダに同じIDを使用します。ベースは1.00であり、サポートされているオプションのアップデートは1.02です。パッチだけではゲームを始めることができません。言語を選択する前に、IDでエディションを選択します。PCSB00213とPCSB00232は、ヨーロッパ版リリースにもかかわらず、異なる言語セットを持っています。

## 2 個人用のコピーを作成する

自分のゲームのコピーを使用してください。システムと場所のために許可されているエクスポート方法を選択します。別の保存バックアップを保持してください。

- **コンソールバックアップ。**すでに利用可能なコンテンツマネージャーアシスタントを持つシステムでは、<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaをPCに接続し、コンテンツマネージャを開く → コンテンツのコピー → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS VitaシステムからPC → アプリケーションへ、リストしてコピーする場合はゲームを選択します。<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sonyの[アプリケーション転送](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html)と[バックアップ手順](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html)を確認してください。これは回復コピーです。コンテンツマネージャのバックアップは、サポートされたランチャーのインポートではありません。
- **フォルダダンプ。**<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaがすでに読みやすいゲームファイルへの許可されたアクセスを提供している場合は、インストールされたゲーム用のカードまたは `ux0:app` の `gro0:app` の下のタイトルフォルダーを見つけます。完全なフォルダーを PC の新しいディレクトリにコピーし、ファイル名と階層を保存します。更新がインストールされている場合は、一致するフォルダを `ux0:patch` から個別にコピーします。切断前に完了した転送を確認してください。Vitaディレクトリレイアウトの[<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3Kクイックスタート](https://vita3k.org/quickstart)を参照してください。インストーラーのフォーマットは、このランチャーと異なる。
- **既存のパッケージ。**既に認証されたソースから互換性のあるPKGを持っている場合は、直接選択してください。ランチャーは、ゲーム、アップデート、または欠落したライセンスを取得しません。暗号化されたバックアップ、不完全なコピーおよび修正された実行可能は確認を失敗できます。それらをリネームするか、ZIPにそれらを入れることはそれらに互換性をしません。

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US 版の例。直接 `sce_sys` を含む各フォルダーを選択します。書き込み可能なライブラリの外でオリジナルを保管してください。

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

ローカルプロファイルを作成します。ゲームの設定を開き、フォルダーまたはパッケージを選択します。ベースとアップデートが分離されている場合は、最初にいずれかを選択することができます。結合されたアーカイブでは、2つのディレクトリを別々に保ちます。タイトルを変更する ID 前のソースの選択をクリアします。ランチャーはローカルメタデータを読み込み、選択を受け入れる前に、タイトルIDとバージョンをチェックします。ベースゲームと1.02用の1.00をオプションアップデートで使用してください。このチェックを渡すと、実行可能か、全てのリソースが一致することを保証するものではありません。

ZIP、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RARは標準のWindowsインストールで[<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip](https://www.7-zip.org/)を必要とします。ほとんどの1つのベースゲームと1つのマッチングアップデートで含める。同じアーカイブでサポートされていないバージョンまたは2番目のゲームは、ランチャーが選択全体を拒否する原因となります。importer は、重複したパスと暗号化されたエントリを拒否します。ネストされたアーカイブを別々に抽出します。スタンドアローンPKGはアーカイブラッパーを必要としません。

<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR アーカイブが開かない場合は、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zipで独自のアーカイブをテストし、各項目のタイトルIDとバージョンを確認してください。ランチャーは、通常の<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5エントリを空のリンクフィールドで認識できるようになりました。アーカイブがテストを通過するが、ランチャーがまだそれを拒否した場合、セットアップの問題が報告されます。<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zipバージョンとパッケージされていないサイズを含める。ファイル名、パス、ゲームデータをプライベートに保ちます。 · [セットアップの問題報告](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### アーカイブの展開に必要な空き容量を確認する

📦 **インポートする前に** · <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zipでは、アーカイブをトップレベルに開き、すべてのエントリを選択します。バイトの合計アンパックされたサイズを使用してください。パックされたサイズの列は圧縮されたデータを表示し、必要なスペースを過小評価できます。

| 確認項目 | 限界か条件 |
| --- | --- |
| アーカイブコンテンツ | までの流れ 50 , 000 エントリーとエントリー 8 GiB 未梱包 (未梱包) 8 , 589 , 934 , 592 バイト)。 ディスク容量が制限を上げることはできません。 |
| 仮設ドライブ | 未梱包サイズと256 MiB。抽出後の3 GiBアーカイブは、一時的なスペースの3,328 MiBを必要とします。 |
| 図書館ドライブ | インストールされたゲームやアップデートの空きスペースを離れます。両拠点が1つのドライブを共有している場合、両方の予算を一度に共有します。測定されたサイズを参照してください。 · [測定サイズを見る](Performance.md#ローカルストレージ) |

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubの一時的なスペースを計算する](Setup.md#チェックリストを-1-つにまとめる) · アーカイブを選択し、アンパックされたバイト数のみを入力します。上記の例については、`3221225472` を入力してください。計算は、アーカイブを調べたり、ドライブをチェックしたりすることはできません。

## 4 システムソフトウェアを設定する

<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sonyで統一された公式PUPを使用してください。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedは現在3.74のみを受け入れています。対象は3.74以降となります。新しいバージョンのサポートを検証する予定です。

| ファイルファイル | 結果発表 |
| --- | --- |
| オリジナル<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 PUP | ヘッダー、サイズ、<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 が一致したときに受け入れられます。ランチャーは、インストール前に再びローカルファイルをチェックします。 |
| <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sonyリリース後 | 明示的にサポートするランチャーバージョンを待ちます。より高いバージョン番号だけでは互換性が確認できません。 |
| 古い, 修正, 不完全または不明 PUP | 取り消し。 <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony から元のファイルを直接入手してください。 ファイルを名前を変更することは、その内容を変更することはできません。 |

ゲームセットアップでシステムソフトウェアの行を開きます。[<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/)のサポートページからアップデートをリクエストするか、ローカルPUPを選択します。ローカルチェックはオフラインで動作します。ファームウェアのダウンロードはゲームパッチをインストールしません。

**システムソフトウェアがまだ欠落していると思われる場合**は、既存のフォルダを所定の場所に残します。ランチャーは、インストールしたバージョンレコードと2つの必要なモジュールを、ランタイムの使用リストと同じファイルに対してチェックします。フォルダ名だけでは、インストールが完了していないことを確立できません。元のPUPを再度選択するか、ダウンロードを使用して下さい、そしてシステム ソフトウェア表示器を点検して下さい。

公式3.74 PUPの場合、予想されるサイズは133,834,240バイトです。どちらのパスも<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256をチェックします。<picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShellで自分のファイルを調べるには、そのディレクトリから次のコマンドを実行し、実際の名前を置換します。

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 ファイルを確認してプレイする

[🔒 遊びはロックされています](../SUPPORT.md#プレイを選べないのはなぜですか) · [🪟 空白の窓か黒いスクリーン](../SUPPORT.md#起動時の問題と画面の暗転)

1. ゲーム言語を選択します。Check を使用して、保留中の変更を保存したり、Check を使用して現在の設定を確認します。インストールしたエディションをインポートせずに切り替えることができます。
2. ゲームとシステムソフトウェアのインジケーターを確認します。 更新を選択した場合は、エディションとバージョンを確認します。
3. メインメニューに戻る。シェーダーコンパイルがPlayで終わる場合は、それを選択し、それが完了するまで待ちます。エディションを変更したり、グラフィックドライバを更新したりするには、新しいシェーダーキャッシュが必要です。
4. アクティブなプロファイルをチェックし、再生を選択します。 ボタンがロックされている場合は、その下にある保留ステップを直接フォローしてください。

**選択されたエディションを保持します。**インストールされたエディションのみが保存された選択肢と異なる場合、ランチャーは一時的に表示できます。それを維持するために、既に強調されている場合でも、その言語を選択し、チェックを選択して適用します。保存された版が変更されていない葉をキャンセルします。いくつかのエディションとどれも選択されていない場合は、まずIDのタイトルを選択します。

ゲーム、PUP、保存、プロファイルのエクスポートをプライベートに保ちます。成功したハッシュチェックは、ファイル ID のみを確立します。スクリーンショットやレポートを共有する前に、個人的なパスと通知を削除します。

---

[はじめに](../README.md#はじめに) · [初回起動](#初回起動) · [制御の設定](PLAYER.md#操作)

[ゲームの準備と初回起動](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### 2 回目のセッションを開始する

名前とアバターでプロファイルを選択します。ゲームのセットアップの下の版を点検し、演劇を使用して下さい。このPC上の他のプロファイル用の準備されたファイルを再利用します。ドライバーの更新やレンダリングスケール変更後、シェーダーの準備が再び要求されるかどうかを確認します。

再生が利用できなくなった場合、その下にある保留中の手順を直接お読みください。ゲーム設定 → データベースを使用して、ソースパッケージまたは準備されたディレクトリを見つけます。情報では、プロファイル、シェーダー、またはHUDを検索して、ブラウザを開くことなく助けを見つける。 · [ゲームの準備 → データベース](Profiles.md#データベース内のファイルを見つける)

## 更新

**どのバージョンを見ているの?**タイトルバーとプロファイルメニューは、インストールされた<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedバージョンを表示します。ゲームのセットアップはゲーム版を示し、<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vitaシステムソフトウェアを別々にチェックします。たとえば、1.00と3.74を眺めると、オプションのパッチなしで再生すると正常です。

| 変更内容 | 確認項目 |
| --- | --- |
| <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedバージョン | プロファイルメニューで、バージョン番号を選択して、インストールされたバージョンのノートを読み込みます。更新情報については、このバージョンでは更新情報はありません。バージョンを切り替える前に、各プレイヤーのプロフィールをエクスポートします。リポジトリZIPは、ランチャーを更新できません。 · [各プレイヤーのプロフィールをエクスポートする](Profiles.md#移行元の-pc-での作業) |
| ゲーム本編 · 1.00 | IDのタイトルを確認してください。アップデートのみの場合、オリジナルゲームを最初にインポートします。1.00パッケージはパッチを必要としません。[ゲームプレイのカバレッジ](Editions.md#結果の読み方)は別々に追跡されます。 · [タイトル ID を確認](Setup.md#手持ちのエディションを選ぶ) |
| 公式ゲームパッチ · 1.02 | 1.00ベースを保ちましょう。両方のコピーでタイトルIDにマッチし、更新をインポートします。システムソフトウェアのダウンロードは、このパッチを提供できません。 · [更新をインポートする](#3-ゲームをインポートする) |
| <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vitaシステムソフトウェア · このバージョンでは3.74のみ | ゲームのセットアップ → システム ソフトウェア. [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation サポート](https://www.playstation.com/en-us/support/hardware/psvita/system-software/)から PUP をダウンロードまたは使用. これは、ゲームを更新しません. · [ゲームセットアップ → システムソフトウェア](#4-システムソフトウェアを設定する) |
| グラフィックドライバー | 再生後のシェーダーの信頼性を確認してください。準備が終了している場合は、パフォーマンスを比較する前に仕上げましょう。 · [性能を比較する](Comparison.md#2-回のテスト結果を比較する) |

<details>
<summary>バージョン変更前後</summary>

**前のページへ** · セッションを終了し、ランチャーに戻ります。以前のエクスポートのintactを保ち、別の名前で新しいものを保存します。プロファイルZIPには、個人データが含まれており、暗号化されていない。それらをプライベートに保つ。

**アフターフォロー** · アクティブプレーヤー、タイトルID、ゲームバージョンを確認します。プロファイルチェックリストを使用して、よくあるチェックポイント、HUDプリセット、および得られたトロフィーカウントを比較します。進捗が間違っている場合は、[新しい保存を書く前に一時停止](Profiles.md#進行状況が見つからない場合)します。 · [プロフィールのチェックリスト](Profiles.md#移行結果を確認する)

このブロックをプライベートノートにコピーして、2つのセッションを比較します。

```text
変更前 / 変更後のランチャーのビルド
変更前 / 変更後のタイトル ID とゲームのバージョン
システムソフトウェアの検証結果
ドライバーのバージョンとシェーダーの準備状況
チェックポイント、HUD のプリセット、トロフィー数
最初に気付いた違い
```

</details>

**何かが機能しなくなったのか?**以前のバージョンで同じアクションが機能した場合は、退会を報告します。セットアップが終了しなかった場合は、最初のブロックされたステップを識別します。古いバージョンを再インストールせずに観察を報告できます。 · [リグレッションを報告](Reports.md#以前は動作していましたか) · [最初のブロックされたステップを識別する](../SUPPORT.md#セットアップに関する報告)

## ランチャーの解説

<details open><summary><strong>🎮 PC セットアップ、プロファイル、メインメニュー</strong></summary>

#### Windows 11、Windows 10、PC の設定

<p><strong>推奨システム。</strong> 最新の更新プログラムを適用し、正規のライセンスで認証した <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 を使用してください。個人用 PC には Home または Pro が適しています。ランチャーに <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a> の契約は不要です。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のプロダクトキーを求めたり、ライセンス認証を管理したりすることもありません。</p>

<p><a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a> との互換性。 Windows 10 Home と Pro の標準サポートは 2025 年 10 月 14 日に終了しました。LTSC 版と拡張セキュリティ更新プログラムには別の日程が適用されます。互換性は OS のビルド、ドライバー、システムコンポーネントによって異なります。Windows 10 のすべてのバージョンを検証したわけではありません。</p>

<p><strong>インターフェイスとゲーム。</strong><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64パッケージには.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NETが含まれています。メニューには、<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2ランタイム</a>が必要です。ウィンドウが空白の場合、実行時間を確認し、必要に応じてMicrosoftのインストーラを使用して修復します。ゲームレンダラーは<a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>ドライバーが必要です。グラフィックまたはPCメーカーからドライバーの更新を取得します。</p>

#### 初回設定とカスタマイズ

<p>初回起動時やプロフィールの追加時に、鉛筆のアイコンを押して 27 種類のアバターから 1 つ選びます。メニューの言語を選んでください。ニックネームはスペースを入れずに 10–24 文字で入力します。使えるのは半角の英字、数字、記号（<code>! ? . _ -</code>）のみです。英大文字、数字、これらの記号をそれぞれ 1 文字以上含めてください。</p>

<p>進行状況は9段階で表示します。名前の後は画面、グラフィック、サウンド、操作、HUD、ゲームの準備、任意のチート、情報の順です。</p>

<p>設定は自動で保存されます。「戻る」と「次へ」で手順を切り替えます。名前を保存すると次回も続きから設定できます。「プロフィールを作成」でメインメニューが開きます。</p>

<p>最初のプロフィールは必須です。追加のプロフィールの作成を取り消すには、進行状況バーの下の「キャンセル」を選び、2秒後に「中断」を選んでください。その後、どのプロフィールが選択されているか確認してください。</p>

#### メインメニューと起動の流れ

<p><strong>はじめに。</strong> メインメニューでプロフィールを選びます。「プレイ」ボタンが無効な場合は、その下の項目を確認します。まずゲームとシステムソフトウェアを確認し、次にシェーダーを準備してください。画面、グラフィックス、操作、HUD、サウンドはミッション開始前に設定できます。</p>

<p><strong>変更の保存。</strong> 通常の設定は変更するとすぐに反映されます。変更を残すには「保存」を選択します。終了時に確認画面が表示された場合は、「保存」または「キャンセル」を選択します。名前付きのプリセットは別途作成します。</p>

<p><a href="PLAYER.md#メニューの音楽">メニュー音楽</a>。ホーム画面で、再生を一時停止または再開するレコードを選択します。トラックがロードできなかった場合は、再試行するために再びレコードを選択します。マウスや指で波形をドラッグして探す。レコードボタンを集中して、タブを押してタイムラインに到達します。左または右矢印キーを押して、1秒ずつ移動します。コントローラーで、タイムラインに焦点を合わせて下さい、確認を押して下さい、そしてDパッドの左か右を押して下さい。押す 確認するか、または終わるために戻って下さい。 · <kbd>Tab</kbd></p>

<p><strong>リンクと機能の提供状況。</strong>画面の下部に左のQRコードが<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>を開きます。<a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>へのサポーターボードリンク。インフォメーショントップ3 QR コード 開いた <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> ?????????? <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub プロフィール, <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> そして、 <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> .プライベート<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedリポジトリを開くには、アクセスしたアカウントで<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubにサインインします。リポジトリZIPには、ドキュメントとサポートリソースが含まれています。再生可能なバージョンは含まれていません。変更およびNative Syncはまだ利用できません。Native Syncは現在のメニューラベルです。<a href="ROADMAP.md#プラットフォーム別の開発順序">ロードマップ</a>は、Vita Syncの統合を計画された作業としてリストします。</p>
</details>

<details open><summary><strong>📦 パッケージ、アーカイブおよび一時ファイル</strong></summary>

#### お手持ちのゲームとシステムソフトウェア

<p><strong>元のファイル。</strong> ゲームの準備画面で、お手持ちのゲームから取得したフォルダーまたはパッケージを選びます。法令とライセンスで認められている場合は、手元のゲームのイメージをローカルに作成できます。地域と更新バージョンを合わせてください。異なるエディションのパッケージは互換性がない場合があります。</p>

<p><strong>システムソフトウェア。</strong> システムソフトウェアは別途用意してください。入手と使用の際は提供元の利用条件に従ってください。PUP ファイルのインストール手順はシステムソフトウェアの項目を参照してください。</p>

<p><strong>検証。</strong>インストールしたファイルのステータスを更新するためにチェックを選択します。Ready は、技術的な互換性チェックを示します。これは、証明または付与の権利を確立できません。データベースは、ソースと準備されたデータが存在する場所を示しています。</p>

<p><strong>セーブデータ。</strong> 新しいプロフィールを作成するか、自分のアーカイブをインポートしてください。インポートやリセットの前に進行状況をバックアップしてください。元のゲーム、更新データ、個人ファイルは作業用ライブラリとは別に保管してください。</p>

#### ゲームの準備とバージョンの確認

<p><strong>はじめに。</strong>ゲームフォルダまたはパッケージとシステムソフトウェアをいずれかの順番で選択します。バージョン1.00は通常の遊びに十分です。練習は、マッチング1.02アップデートが必要です。言語を選択し、チェックを選択し、適用します。初期設定では、次の変更も適用されます。</p>

<p><strong>地域別のエディション。</strong>PCSE00097(<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US)、PCSB00213(<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;ヨーロッパ)、PCSB00232(ロシアとポーランド)、PCSG00135(<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;日本)は別々のフォルダを使用します。バージョン1.00は、マッチングのローカルランタイムが必要です。オプションのアップデート 1.02 は、ゲームの領域にマッチする必要があります。対応言語はエディションにより異なります。いくつかの強化とターゲット1.02を不正行為.</p>

<p><strong>ゲームのエディションの切り替え。</strong>ゲームセットアップでは、インストールされたエディションと利用可能な言語を選択します。同じファイルを再びインポートせずに切り替えることができます。チェックを選択し、適用し、シェーダーの可読性を確認してください。あなたのアクティブなプロファイルは、選択を覚えています。別のプロファイルを使用して、進行状況を解消します。</p>

<p><strong>フォルダーとパッケージ。</strong>抽出されたデータのためのゲームディレクトリを選択します。パッケージピッカーは、PKG、ZIP、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RARをリストします。拡張子はファイルを選択することを可能にしますが、内容は期待されるレイアウトを必要とします。ベースゲームではアップデートは代替できません。任意の順序でファイルを選択できます。PUPが含まれている場合は、ランチャーが最初にインストールし、ベースゲームの後、マッチング更新します。</p>

<p><strong>検証が失敗した場合。</strong>ドライブに空きスペースがあり、パッケージバージョンがマッチするフォルダがアクセス可能であることを確認してください。再びインポートする前に、進捗をバックアップします。他の人のインストールからファイルを混合しないでください。別のエディションをインポートする前に、各タイトルIDの言語を確認してください。 · <a href="Editions.md#ゲームの対応言語を調べる">各タイトルの言語をチェック ID</a></p>

#### ZIP、7z、RAR、PKG のインポート

<p><strong>ランチャーの使い方。</strong>ゲーム設定では、パッケージオプションを選択します。ZIP、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RARは、C:\Program Files\<a href="https://www.7-zip.org/">7-Zip</a>\7z.exeで7-Zipの<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsインストールを呼び出します。スタンドアローンPKGは、まずZIPに入れずに直接選択できます。 · <code>C:\Program Files\<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip\7z.exe</code></p>

<p><strong>同じアーカイブにまとめられるもの。</strong> 1 つのアーカイブには同じエディションのファイルだけを入れます。ゲーム本体 1 つと更新データ 1 つをまとめても、どちらか一方だけでも構いません。インポート時に PKG ファイルと sce_sys/param.sfo を含むフォルダーを探します。ゲームがアーカイブ内の ZIP に入っている場合は、先にその ZIP を別途展開してください。</p>

<p><strong>手動での展開。</strong> お手持ちのアーカイブを <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip で開き、「展開」を選んで別の空のフォルダーを指定します。フォルダー構成は維持してください。展開したファイルが PKG の場合はランチャーでそのファイルを選びます。展開済みのゲームの場合は、直下に sce_sys があるフォルダーを選びます。異なるエディションのフォルダーは統合しないでください。</p>

#### インポートの制限と一時ファイル

<p><strong>展開前の確認。</strong> 展開前にアーカイブ内の項目を確認します。暗号化された項目、リンク、重複するパス、展開先フォルダーの外を指すパスがある場合はインポートできません。上限は 50,000 項目、展開後の合計サイズは 8 GiB です。これらの制限は、このバージョンでのアーカイブのインポートに適用されます。</p>

<p><strong>ディスクの空き容量。</strong> 一時フォルダーのあるドライブには、展開後のデータ容量に加えて 256 MiB 以上の空きが必要です。作業用ライブラリの保存先にも別途空き容量が必要です。ライブラリを別のドライブに保存する場合も、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows の一時フォルダーがあるドライブの空き容量を確認してください。</p>

<p><strong>展開後の確認。</strong> 展開の制限時間は 5 分です。展開後にファイルのパス、パッケージの種類、ゲームのエディションを確認します。通常の終了処理で作業用の一時フォルダーを削除します。これらの確認だけではファイルの出所を保証できません。信頼できる提供元のアーカイブを使用してください。</p>
</details>

<details open><summary><strong>💾 システムソフトウェア、言語および貯蔵</strong></summary>

#### システムソフトウェアのダウンロードとインストール

<p><strong>2 通りのインストール方法。</strong>ローカルの.pupを選択するか、ダウンロードを選択します。<a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> 3.74 の公式ファイルサイズと <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> を既知の値から検証するパスの両方。ミスマッチは拒否されます。</p>

<p><strong>ダウンロードボタンの動作。</strong>ランチャーは、ベンダーページをリクエストし、システムの更新を特定します。在庫はベンダーによって異なります。アドレス、地域の可用性、条件が変更される場合があります。ダウンロードが失敗した場合は、以前に合法的に入手した互換性のあるファイルを選択できます。PSVUPDAT.PUP のリンクから <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony のシステムソフトウェアの案内ページを開けます。起動プログラムが欠落したファイルをまだ報告している場合は、フォルダを所定の場所に残します。ダウンロードまたは元の3.74 PUPを使用してシステムソフトウェアを再インストールします。ランチャーは、バージョンレコードと2つのモジュールをチェックします。 · <a href="#4-システムソフトウェアを設定する">システムソフトウェアを再インストールする</a></p>

<p><strong>個別のアップデート。</strong> システムソフトウェアの更新とゲームの更新は別々です。一方をインストールしても他方は更新されません。システムソフトウェアのダウンロードには、ステージ、セーブデータ、ゲームの更新データは含まれません。</p>

#### ランチャー言語、ゲーム言語、地域

<p><strong>ランチャーの言語。</strong>ゲーム言語を適用すると、ランチャーとオーバーレイ言語も設定できます。プロファイルメニューでインターフェイス言語を変更できます。その選択は、アクティブなプロファイルのために保存されます。ラベル、メッセージ、スキッププロンプト、ローカルトロフィー通知に影響します。ゲーム内のテキスト、対話、ビデオは変更されません。</p>

<p><strong>ゲームの言語。</strong>ランチャーは、インストール中に検出された言語に対する選択をチェックします。言語が見つからない場合、エディションとファイルを確認してください。セレクターは、翻訳をダウンロードしたり、不足しているボイス録画を提供したりしません。</p>

<p><strong>地域とデータの移行。</strong> 地域によってエディションが異なります。別のエディションにセーブデータを移す前にバックアップしてください。言語が同じでも、別のエディションで進行状況や更新データが使えるとは限りません。</p>

#### データベース、作業ファイル、バックアップ

<p><strong>ファイルの場所。</strong>ゲームのセットアップ → データベースを開きます。ソースパッケージ、抽出されたファイル、メディア、アセット、システムソフトウェア、プロファイル、ランチャー、診断を見つけるためにインストールされたエディションを選択します。ファイルを選択します。フォルダを開きます。利用可能なデータに依存します。</p>

<p><strong>ディスクへの書き込み。</strong> インポート、展開、準備、設定変更、ゲームのプレイ時に PC 上のファイルが作成または更新されます。元のゲームイメージとシステム更新ファイルのコピーは別に保管してください。ライブラリは作業用の保存先です。</p>

<p><strong>ファイルを移動する前に。</strong> ゲームを終了し、ファイル操作が完了するまで待ってください。必要なプロフィールは個別にエクスポートします。移動後は以前のコピーを削除する前に、ライブラリが認識され、プロフィールと進行状況が正しく読み込まれることを確認してください。</p>
</details>

---

<sub>[↑ 初回起動に戻る](README.md#初回起動) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
