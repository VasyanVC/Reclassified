# PS Vita から Windows へ

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/TECHNOLOGY.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/TECHNOLOGY.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/TECHNOLOGY.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/TECHNOLOGY.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/TECHNOLOGY.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/TECHNOLOGY.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/TECHNOLOGY.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="TECHNOLOGY.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#プロジェクト資料">🧩 プロジェクト資料</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · ファイルとビルド手順</summary>

SDK の引数を使ったローカルテストで、全 4 地域の選択、不正な入力の処理、プロフィールの分離、更新データ 1.02 を適用した PCSB00232 の起動を確認しました。カタログからのインストールは未検証です。

src にはランチャー、再コンパイラー、ランタイムのソースがあります。完全なビルドには別途依存関係とローカルファイルが必要です。ゲーム、システムソフトウェア、鍵は含まれません。

開発版 0.0.2 のビルドには、リソースとコンパイル済みの実行ファイルを含む Windows 版 0.0.1 のオリジナル ZIP も必要です。

[RecompLauncher](https://recomplauncher.com/sdk) で Reclassified 0.0.2 の **Easy Setup** を開き、ゲーム本編のフォルダーを選びます。同じ地域のアップデート 1.02 のフォルダーと、PS Vita の公式システムソフトウェア 3.74 も任意で指定できます。システムソフトウェアには、未変更の PUP ファイルか検証済みのシステムフォルダーを使います。

インポートの完了を確認してください。RecompLauncher は準備時に選択したファイルを一度だけ取り込みます。**Play** を選ぶと Reclassified が開きます。システムソフトウェアを省略した場合は、ここで追加します。シェーダーを準備してからゲームを開始します。

RecompLauncher をインストールしなくても Reclassified.exe を直接起動できます。直接起動した場合や **Skip Easy Setup** を選んだ場合は、ゲームのセットアップでファイルを手動で取り込みます。Reclassified で RecompLauncher のインストール先を指定する必要はありません。

インポートの完了を確認したら、ゲームはライブラリに保存されています。起動に元のコピーは不要です。インストール先の外にある元のゲームファイルやゲームイメージは削除できます。再インストール用のバックアップは保管してください。

Reclassified のインストールフォルダーはデータを含めて丸ごと保管してください。直接起動では `Data`、[RecompLauncher](https://recomplauncher.com/sdk) 経由では `recompdata` にデータが保存されます。プロフィールは自動で移行されません。

[RecompLauncher](https://recomplauncher.com/sdk) のカタログへの掲載は未確認です。

Reclassified 独自のコードとドキュメントの自動化ツールには [GPL-3.0-only](../../../LICENSE) が適用されます。第三者のコンポーネントにはそれぞれのライセンスが適用されます。ゲーム、システムソフトウェア、画像、商標に関する権利は付与されません。

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 📦 **<a href="../../../docs/guide/ja.md#03-セットアップと起動">03 セットアップと起動</a>** — <a href="../../../docs/guide/ja.md#シェーダーコンパイルの仕組み">シェーダーコンパイルの仕組み</a>
- ⚙️ **<a href="../../../docs/guide/ja.md#08-技術とデータ">08 技術とデータ</a>** — <a href="../../../docs/guide/ja.md#静的再コンパイルの手順">静的再コンパイルの手順</a> · <a href="../../../docs/guide/ja.md#メモリシステムコール互換性">メモリ、システムコール、互換性</a> · <a href="../../../docs/guide/ja.md#描画命令からフレームの生成まで">描画命令からフレームの生成まで</a> · <a href="../../../docs/guide/ja.md#reclassified-の仕組み"><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Reclassified の仕組み</a>

</details>

[使用言語とツール](#使用言語とツール) · [起動の流れ](#起動の流れ) · [用語集](#用語集) · [オリジナル版](#オリジナル版) · [クレジットと関連プロジェクト](Projects.md#クレジット)

<sub>このページでは <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows のバージョン 0.0.1について説明します。今後の移植予定は[プラットフォーム別のロードマップ](ROADMAP.md#プラットフォーム別の開発順序)を参照してください。</sub>

ランチャーがお手持ちのゲームの地域とバージョンを判別し、対応するコンパイル済みの <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 用実行ファイルを自動で選択します。お使いの PC でゲームのコードをコンパイルする必要はありません。

## 使用言語とツール

| 言語・形式 | 用途 |
| --- | --- |
| <picture><img src="../../../docs/marks/chip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C | 再コンパイルしたゲームコード、ネイティブ実行環境、<picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan による描画に使用します。 |
| <picture><img src="../../../docs/marks/cplusplus.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C++ | ランチャーとゲームの間の通信やゲーム内オーバーレイを処理します。 |
| <picture><img src="../../../docs/marks/csharp.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C# · <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET 8 | <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows アプリのウィンドウと <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2 の連携を実装します。 |
| <picture><img src="../../../docs/marks/html5.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;HTML · <picture><img src="../../../docs/marks/css3.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;CSS · <picture><img src="../../../docs/marks/javascript.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;JavaScript | ランチャー画面の構成、デザイン、操作時の動作を定義します。 |
| <picture><img src="../../../docs/marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLSL | グラフィック効果に使うシェーダーを記述します。ビルド時に SPIR-V にコンパイルします。 |
| <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python | 静的再コンパイル用のツールや、ファイルの取り込みとプロフィール管理を行う付属ツールに使用します。 |
| <picture><img src="../../../docs/marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell | 開発時にビルドとテストを実行するスクリプトに使用します。 |
| Markdown · YAML | ガイドの作成、<picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Actions のワークフロー、報告フォーム、ディスカッションのテンプレートに使用します。 |

> ℹ️ [Languages](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-repository-languages) 欄はデフォルトブランチのファイルを集計したものです。src にはランチャー、再コンパイラー、ランタイムのソースがあります。完全なビルドには別途依存関係とローカルファイルが必要です。ゲーム、システムソフトウェア、鍵は含まれません。リリースに添付した ZIP 内のコードは集計の対象外です。

## 起動の流れ

ランチャーはタイトル ID とゲームのバージョンから必要なビルドを特定します。 [システムソフトウェアの対応目標](Installation.md#4-システムソフトウェアを設定する)は 3.74 以降です。バージョンごとに <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 公式の元ファイルを検証する必要があります。このビルドでは <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony が提供する未改変の 3.74 用 PUP のみ使用できます。ランチャーはお使いの PC でグラフィックスパイプラインを準備します。

```mermaid
flowchart TD
    subgraph Dev["開発者側でのビルド"]
        A["Vita のコードを C 言語に変換"] --> B["Windows x64 向けにコンパイル"]
    end
    subgraph PC["プレイヤー側でのセットアップ"]
        C["ゲーム本編とパッチを確認"] --> D["対応するランタイムを選択"]
        D --> E["PS Vita 3.74 · Sony / PUP / 📂"]
        E --> F["グラフィックスパイプラインを準備"]
        F --> G["ローカルプロフィールで起動"]
    end
    B --> C
```

[エディションを確認する](Setup.md) · [各段階を表で確認する](#起動の流れを順に追う) · [シェーダーの準備](#シェーダーの準備)

## 起動の流れを順に追う

**📦 バージョン 0.0.1 · <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 2026年12月31日**

<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> 3.15.2 · <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06

ポータブル版 0.0.1 は <code>App/WebView2</code> フォルダー内の <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 を使用します。システムのランタイムを更新しても、このコピーは更新されません。同梱の <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06 のライセンスは <code>App/Nativ/7zip/License.txt</code> にあります。

ポータブル版には <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> と <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> が含まれています。画面が真っ白な場合は、<code>App</code> フォルダーがあるか確認し、別のフォルダーにアーカイブを展開し直してください。ゲームには、グラフィックカードまたは PC のメーカーが提供する <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> 対応ドライバーが必要です。

📦 [インストール手順](Installation.md) · 👤 [プロフィールの移行](Profiles.md) · 🛟 [起動時のトラブル対処](../SUPPORT.md)

| 段階 | 処理内容 | 確認項目 |
| --- | --- | --- |
| **クイックスタート** | ランチャーがお手持ちのゲームの地域とバージョンを判別し、対応するコンパイル済みの <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 用実行ファイルを自動で選択します。お使いの PC でゲームのコードをコンパイルする必要はありません。 | [ビルドの構成要素](Projects.md#reclassified-が使用する技術) |
| エディションの選択 | ランチャーはタイトル ID とゲームのバージョンから必要なビルドを特定します。 | [1.00 · 1.02](Editions.md) |
| PC 上での準備 | ゲームファイルとシステムソフトウェアは別々に検証されます。 | [インポートとファームウェア](Installation.md) |
| グラフィックの準備 | 準備が必要なパイプラインは選択したグラフィック設定によって決まります。 | [シェーダーキャッシュ](#シェーダーの準備) |
| ゲームプレイ | ランタイムがゲームからの呼び出しを処理し、描画コマンドを送信します。 | [フレーム時間とメモリ](Performance.md) |

## 自分の PC でコンパイルされるのは何ですか？

GPU の交換やドライバーの更新後は、シェーダーの準備状況を確認してください。

| 質問 | 回答 |
| --- | --- |
| 静的再コンパイラとは何ですか？ | <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita の CPU 命令を C 言語に変換する [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ のツール](https://github.com/TheLostPantheon/nativ)です。 |
| <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified とは何ですか？ | ランチャーがお手持ちのゲームの地域とバージョンを判別し、対応するコンパイル済みの <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 用実行ファイルを自動で選択します。お使いの PC でゲームのコードをコンパイルする必要はありません。 |
| このリポジトリからゲームをコンパイルできますか？ | 開発版 0.0.2 のビルドには、リソースとコンパイル済みの実行ファイルを含む Windows 版 0.0.1 のオリジナル ZIP も必要です。 |

<details><summary>🔎 具体例 · ゲームの更新データをインストールすると何が変わりますか？</summary>

タイトル ID が PCSE00097 の<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;米国版を例にします。ゲームのバージョンが変わってもタイトル ID は変わりません。

| お持ちのゲーム | ランチャーが選ぶもの | チェックリスト |
| --- | --- | --- |
| ゲーム本編のみ | PCSE00097 のバージョン 1.00 用ランタイム | [ゲーム本編](Setup.md#pcse00097-100) |
| 本編に対応する更新データ 1.02 を適用済み | <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;米国版のバージョン 1.02 用ランタイム | [更新後のゲーム](Setup.md#pcse00097-102) |

インポートが完了するまでお待ちください。案内が表示されたら、GPU 用のシェーダーを準備してからプレイを開始してください。

</details>

## プレイ前に

1. <strong>変換対象の選択。</strong>タイトル ID とバージョンで、各テストに使用するゲームの実行ファイルを特定します。
2. <strong>静的変換。</strong>ツールチェーンが <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM と Thumb のコードをあらかじめ C 言語に変換します。
3. **クイックスタート** · GPU の交換やドライバーの更新後は、シェーダーの準備状況を確認してください。

## プレイ中

[📊 フレーム時間を計測する](Performance.md#テストの選択) · [💡 ライティングの結果を比較する](Performance.md#ミッション-1-のライティングテスト) · [🎛️ グラフィックを調整する](PLAYER.md#グラフィックとパフォーマンス)

| コンポーネント | 役割 |
| --- | --- |
| ランタイム | 変換したプログラムが呼び出す <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のサービスを提供する |
| グラフィック層 | <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita の <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM による描画処理を、<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU と <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan を介してホスト側の GPU の処理に対応付ける |
| デスクトップランチャー | プロフィールを選択し、ローカル設定を管理する |
| ゲーム内メニュー | プレイ中に設定を操作できるようにし、ランチャーと設定を共有する |

コンパイルの成功から確認できるのはコード変換とツールチェーンの動作です。パッケージの検証では必要なファイルがそろっているかを確認します。[起動テスト](Editions.md#起動テスト)の対象は選択されたランタイム、セッションの記録、ランチャーへの復帰です。ミッションをプレイすると実際の操作と描画を確認できます。各テストで分かることは異なります。

## シェーダーの準備

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ は対応する <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP プログラムを <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V に変換します。グラフィックスパイプラインはシェーダーと描画に必要な状態を組み合わせたものです。ランチャーは、選択したゲームと描画設定に対応する組み合わせが準備済みかを確認します。準備済みでも、ドライバーやキャッシュの変更後に初めて訪れる場面では処理が遅くなる場合があります。

## ローカルデータとネットワークアクセス

| 操作内容 | データフロー |
| --- | --- |
| 「情報」を検索する、またはプロフィールを表示する | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 の画面は PC 上のコンテンツを読み込みます。 |
| オフラインでプレイする | 設定、セーブデータ、ローカルの記録は使用中のプロフィールごとに PC に保存されます。 |
| [支援者一覧](Projects.md#支援者一覧)を更新する | ランチャーはサインインせずに <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub から公開 JSON ファイルを読み込み、最後に正常に取得した一覧を PC に保管します。 |
| システムソフトウェアをダウンロード | <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトからダウンロードするにはインターネット接続が必要です。未変更の PUP または準備済みの 3.74 のフォルダーはオフラインでも検証できます。 |
| 更新を確認 | このビルドはインストール済みのバージョンを PC 上で読み取ります。更新用リポジトリが設定されている場合は、ランチャーから <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub の最新公開リリースを確認できます。ダウンロードボタンでリリースページがブラウザーに開きます。 |
| 外部ガイドを開く | 既定のブラウザーが選択したサイトに接続します。 |
| プロフィールをエクスポートする | ランチャーは指定した保存先に暗号化されていない ZIP を作成します。 |

ランチャーはホーム画面を初めて開いたとき、表示中は約 1 時間ごと、さらに接続が復旧したときに一覧を確認します。確認に失敗した場合は 1 分後に再試行します。失敗が続くと間隔は段階的に延び、最長で 15 分になります。ホーム画面が非表示の間は確認を一時停止します。

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;公式の一覧 · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) · ランチャーは開発者が指定したアドレスからのみ一覧を取得します。手元のコピーを編集しても、ほかのプレイヤーの表示には影響しません。

PC に保存される一覧には、ニックネーム、[定期購読のプラン](https://boosty.to/vasyanvc)、[1 回限りの寄付](https://boosty.to/vasyanvc/donate)額（ルーブル）が含まれます。検索中や QR コードの読み取り中は、閲覧中の一覧が維持されます。保留中の更新を表示するには、拡大したコードと展開中の一覧を閉じます。

リクエストにはローカルのニックネーム、ゲームファイル、プロフィール、決済情報は含まれません。接続先からはネットワークアドレスとリクエストヘッダーが見えます。応答がない場合や無効な応答が返った場合でもプレイできます。

ローカルプロフィールではプレイヤーごとに設定を分けて保存します。保存先のファイルへのアクセス権を持つ他の <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ユーザーは、その内容を読める場合があります。

## クレジットとプロジェクトの範囲

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) を基盤としています。ホスト側の技術については [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) と [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) を参照してください。このドキュメント用リポジトリでは、ランタイムや第三者のゲームコンテンツを配布していません。

<details>
<summary>トピック別に <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ を調べる</summary>

| 質問 | <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ のドキュメント |
| --- | --- |
| <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のコードはどのようにネイティブプログラムになりますか？ | [アーキテクチャ](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| ゲームが本体に要求するサービスは何が提供しますか？ | [ランタイム](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| コンパイラは描画用プログラムをどのように変換しますか？ | [シェーダーコンパイラ](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ は変換結果をどのように検証しますか？ | [検証](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

これらのガイドは <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ の main ブランチに対応しています。ここでテストしたビルドやエディションについては、[<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified のテスト履歴](../CHANGELOG.md#テスト結果)を参照してください。

</details>

## 用語集

| 用語 | このプロジェクトでの意味 |
| --- | --- |
| AOT | ゲームのコードを起動前に変換し、コンパイルしておくこと。 |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM と Thumb | 原作の CPU 用プログラムで使われる命令セット。 |
| ABI | 関数が引数を受け取り、結果を返す方法を定めた呼び出し規約。 |
| HLE | 変換したプログラムが必要とするシステムサービスの高水準エミュレーション。 |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | 描画処理を送信するための <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のグラフィックスインターフェース。 |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | 変換処理の対象となる <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita の GPU 用プログラムの形式。 |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan で使用するシェーダープログラムの中間表現。 |
| タイトル ID | PCSE00097 など、ゲームの地域版を識別する ID。対応する更新データを適用しても変わりません。 |
| PKG と PUP | PKG はゲーム本編や更新データのパッケージ、PUP はシステムソフトウェアの更新ファイル。 |

---

[はじめに](../README.md#はじめに) · [ベンチマーク結果](Performance.md) · [各コンポーネントの権利表記](../../../docs/NOTICES.txt)

## Reclassified について

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ はゲームの <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM 命令と Thumb 命令をあらかじめ C 言語に変換します。次にネイティブコンパイラで PC 用の実行ファイルをビルドします。起動時に <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified が選択したエディションに合うランタイムを選び、ファイルを確認してプロフィールを読み込みます。別途 <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita エミュレーターをインストールしたり、オンラインアカウントを作成したりせずにローカルでプレイできます。

**PC 版の変更点。**[<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) がランタイムをデスクトップランチャーとゲーム内オーバーレイに統合しました。1 回のインストールで複数のプレイヤーが利用でき、セーブデータ、操作設定、HUD、トロフィーの履歴はプレイヤーごとに分かれています。マウスからコントローラーに切り替えたり、HUD の要素を移動したり、グラフィック設定の変更前後でフレーム時間を比較したりできます。ランチャーに戻っても同じプロフィールを確認できます。

<details open><summary><strong>🖥️ <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita から PC へ</strong></summary>

#### PlayStation Vita 版からの変更点

<p><strong>オリジナル版。</strong> <picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita では、2 本のスティックとタッチスクリーン、背面タッチパッドで操作します。PC 版でもミッションとトロフィーの獲得条件は同じです。マルチプレイは現在利用できません。2027 年に提供を開始する予定です。</p>

<p><strong>ランチャー。</strong> プロフィールごとにセーブデータと設定を分けられます。ガイドの検索、BGM の操作、支援者一覧の閲覧もできます。更新の確認には配信元の設定が必要です。27 種類のアバターから好きなものを選び、プレイ時間を確認できます。プロフィールは設定や進行状況と一緒に ZIP ファイルで移行できます。最初のプロフィールでは、画面、グラフィック、サウンド、操作、HUD があらかじめ設定されています。</p>

<p><strong>ゲームの準備。</strong> お持ちのゲームファイルを取り込み、エディションに合った更新データと、その地域で使える言語を選びます。「データベース」でゲームファイル、セーブデータ、ログの保存場所を確認できます。</p>

<p><strong>シェーダー。</strong> 起動前に、使用する GPU に合わせて登録済みのシェーダーを準備します。一部のエフェクトは初めて表示するときにドライバー側で追加の処理が必要になる場合があります。</p>

<p><strong>音声。</strong> <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows が認識した有線または <picture><img src="../../../docs/marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth の音声出力機器を選べます。チャンネルのテストや音声の遅延調整のほか、全体、効果音、ボイス、音楽の音量を個別に設定できます。</p>

<p><strong>画面。</strong> モニター、ウィンドウモード、垂直同期、視野角を設定できます。PC 版の初期設定は上限 60 FPS です。オリジナル版と同じ 30 FPS にも切り替えられます。さらに高い上限も検討中です。</p>

<p><strong>色調。</strong> 同じフレームで調整前後の映像を比較できます。明るさ、コントラスト、ガンマ、彩度、色温度、色合い、シャドウ、ハイライトを調整できます。</p>

<p><strong>グラフィック。</strong> GPU と描画解像度を選び、影、テクスチャフィルタリング、物体表面の光沢、光の輪、ブルームを調整できます。バージョン 1.02 ではテクスチャとモデルの精細度も変更できます。</p>

<p><strong>画質。</strong> <picture><img src="../../../docs/marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR でフレーム生成を使わずにアンチエイリアスやアップスケーリングを適用できます。FSR をオフにすると、SMAA と CAS のシャープネスを個別に設定できます。</p>

<p><strong>モニタリング。</strong> ゲーム中に FPS、フレーム時間、CPU 負荷、音声の再生状況を確認できます。ランチャーのプレビューにはサンプルデータを使用しています。</p>

<p><strong>操作。</strong> キーボード、マウス、コントローラーの割り当てを変更できます。タッチ操作の代わりに、キーやボタンで手榴弾を投げたり息を止めたりできます。操作ガイドには選んだレイアウトと割り当てが反映されます。</p>

<p><strong>コントローラー。</strong> コントローラーのレイアウトを選ぶか、ボタンを自由に割り当てられます。マウスとコントローラーを自動で切り替えられます。スティックの動作をテストし、デッドゾーンを調整できます。対応機種ではジャイロ照準や振動も使えます。 開発者がテストしたコントローラーでは振動が正常に作動しました。</p>

<p><strong>HUD とオーバーレイ。</strong> 各モードでの配置をプレビューし、各要素の位置、サイズ、表示の有無を変更してプリセットに保存できます。オーバーレイにショートカットを割り当てると、ゲームを一時停止せずに設定を変更できます。バージョン 1.02 では、一瞬の赤い点滅が敵を倒した合図です。「姿勢表示」では、立ち、しゃがみ、伏せのどの姿勢かを確認できます。</p>

<p><strong>トロフィー。</strong> オリジナル版の 34 個のトロフィーをグレードや獲得状態で絞り込めます。対応するトロフィーでは進捗を確認でき、攻略ガイドも開けます。獲得記録はプロフィールに保存され、<picture><img src="../../../docs/marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network とは同期されません。</p>

<p><strong>練習とチート。</strong> 作戦のムービーをスキップできます。バージョン 1.02 では弾薬無限など 8 種類の戦闘用チートも試せます。ムービーをスキップするだけでは練習になりません。練習中の進行状況やトロフィーは通常プレイには引き継がれません。</p>

<p><strong>保存される内容。</strong> 練習を正常に終了すると、自動ダッシュと字幕の設定が保存されます。チートで直接変更したスコアや解除したトロフィーは、選択中のプロフィールに保存されます。</p>

#### 起動前の確認

<p>プロフィールを作成してメニューの言語を確認し、「ゲームの準備」を開きます。複数のエディションがある場合は、ゲームの言語を選ぶ前に、お持ちのゲームと地域コードが一致するか確認してください。</p>

<p>ゲームファイルとシステムソフトウェアを別々に確認します。検証に失敗した場合は、該当するカードで正しいファイルを選び直し、再度検証してください。最後にシェーダーの準備状況を確認します。</p>
</details>

## オリジナル版

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) は 2012 年に <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita 向けに発売されました。短いミッションは携帯機でのプレイを想定したものです。「作戦」には 10 のミッション、「タイムトライアル」には時間を競う 5 つの課題があり、「敵部隊」では次々と押し寄せる敵にどこまで耐えられるかを試します。原作にはマルチプレイもありました。

現在のビルドではローカルプレイが可能です。[マルチプレイは 2027 年に提供開始予定です。](ROADMAP.md#マルチプレイ)現時点では公式ゲームサーバーへの接続、オンラインアカウントへのサインイン、<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation トロフィーの同期は行いません。[原作のモード](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/)と [<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のトロフィー一覧](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies)を参照してください。

## ランチャーの解説

<details open><summary><strong>⚙️ <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM 命令から画面に描画されるフレームまで</strong></summary>

#### 静的再コンパイルの手順

<p>解析ツールは関数の範囲と関数間の分岐を特定します。<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のプロセッサは <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> と Thumb の 2 種類の命令形式に対応しています。命令を正しく読み取るには、アドレスと実行モードの両方が必要です。</p>

<p>再コンパイラはレジスタの操作や分岐など、各命令の動作を C で表します。例えば、条件分岐がそれ以前の演算で設定されたフラグに依存する場合も、その関係が保たれます。機械語から元の変数名や開発者のコメントを復元することはできません。</p>

<p>PC のコンパイラが、この C コードとランタイムをあらかじめ x64 用のプログラムにまとめます。これが「静的」と呼ばれる理由です。通常の起動時に全関数を変換し直す必要はありません。GPU 用のシェーダーの準備は別の工程です。</p>

#### メモリ、システムコール、互換性

<p><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のメモリアドレスはゲームのアドレス空間内の位置を示します。ランタイムはその位置を PC のメモリ領域に対応付けます。また、関数の呼び出し時には、引数の読み取り元と戻り値の書き込み先を定めた規則に従います。これらの規則は、アプリケーションバイナリインターフェース（ABI）の一部です。</p>

<p>一部の呼び出しは変換済みのモジュールが処理します。それ以外はランタイムが高レベルエミュレーション（HLE）で必要なシステム機能を再現します。例えば、ファイルの読み込み時には、ゲームが想定する形式でデータと結果コードを返す必要があります。</p>

<p>この方式は事前にコンパイルしたコードと一部のシステムサービスのエミュレーションを組み合わせます。使用する関数の組み合わせとその対応付けは、特定のゲームに合わせて決められています。別の実行ファイルではアドレス、分岐、インポートの一覧が異なる場合があります。</p>

#### 描画命令からフレームの生成まで

<p>ゲームのロジックが表示内容を決め、グラフィックス層が <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM コマンドを処理して GPU 用のリソースを準備します。シェーダーは頂点の座標変換やピクセルの色の計算などを担当します。</p>

<p>キャッシュがあると準備済みのデータを再利用できます。GPU やドライバーを変更したら、ランチャーでシェーダーの準備状況を確認してください。シェーダーを再度準備しても、セーブデータは消えません。</p>
</details>

<details open><summary><strong>🎨 <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM 命令の変換、シェーダーの準備とキャッシュ</strong></summary>

#### リバースエンジニアリングと静的再コンパイル

<p>リバースエンジニアリングでは、プログラムと実行環境の間のデータのやり取りを調べます。例えば、コントローラーに対応させるには、ゲームがいつ入力を読み取り、どの順序でボタンの状態を受け取り、各軸の値の範囲をどう解釈するかを把握する必要があります。</p>

<p>逆コンパイルでは機械語の命令を高水準言語で表します。変数名、コメント、元のプロジェクトの構造は失われることがあります。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は開発元のソースファイルを必要とせず、変更も配布もしません。</p>

<p>現在の Windows 版 <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified では、<a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> 命令をあらかじめ C に変換して x64 向けにビルドします。生成されたコードはゲームのロジックを再現します。パッケージに開発元のソースプロジェクトが含まれていなくても、このコードの複製、翻案、配布に関する権利は個別に確認する必要があります。</p>

<p>汎用のゲーム機エミュレーターは同じ機種の複数のプログラムを対象とします。このランタイムは特定のゲームに必要なシステム機能を再現します。ランチャーは対応エディションの内容を確認し、PC 上で作業ファイルを準備してプロフィールの設定を渡します。別のゲームのフォルダー名を変更しても、そのゲームが動作するようにはなりません。</p>

#### 仕組み

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> 静的再コンパイラとランタイムは <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> と <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ の貢献者が開発しました。</p>

<p><strong>再コンパイル。</strong> ビルド時に再コンパイラが <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> 命令を C のソースコードに変換し、コンパイラがそのコードから <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 用の実行ファイルを生成します。起動のたびに変換し直す必要はありません。</p>

<p><strong>PC 上での準備。</strong> ランチャーは選択したデータを確認して展開し、ライブラリを準備して使用中のプロフィールの設定を適用します。作業ファイル、設定ファイル、キャッシュも作成します。ステージ、テクスチャ、サウンドには引き続きお手持ちのゲームデータが必要です。</p>

<p><strong>実行時の処理。</strong> ランタイムはシステムコール、入力、音声を処理します。PC 版は <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> とグラフィックス API の <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> を使います。シェーダーを事前に準備すると描画時の負荷が軽くなります。パフォーマンスは GPU、ドライバー、描画解像度によって変わります。</p>

#### シェーダー、キャッシュ、起動準備

<p><strong>目的。</strong> シェーダーは GPU が画像を描画する際の処理を記述します。既知のパターンを事前に準備することで、シーンの初回表示時の負荷を軽減します。これは CPU 命令の変換とは別の処理です。</p>

<p><strong>準備状況の確認。</strong> ゲームとシステムソフトウェアの確認後にシェーダーのコンパイルを実行してください。ランチャーは準備の結果を確認し、完了したことを PC に記録します。「プレイ」ボタンが有効になるまでお待ちください。途中で中断すると、再実行が必要になる場合があります。</p>

<p><strong>初回起動時の遅延。</strong> 事前準備を済ませても、シーンによっては初回表示時にドライバー側で追加の処理が必要になることがあります。特に更新やキャッシュの消去後に起こりやすくなります。</p>

#### シェーダーコンパイルの仕組み

<p><strong>GPUプログラム。</strong> 対応する <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP プログラムについて、<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> はグラフィックス命令を <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> に変換します。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows では <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a> バックエンドがこの中間表現を受け取ります。内蔵の画像処理プログラムとゲームのリソースに由来するシェーダーは出所が異なります。</p>

<p><strong>グラフィックスパイプラインの準備。</strong> オブジェクトの描画に必要なシェーダーと、それに対応する描画ステートの組み合わせがグラフィックスパイプラインです。ランチャーは既知の組み合わせをあらかじめ構築します。次回以降の起動時には、ドライバーが以前のコンパイル結果を再利用できる場合があります。</p>

<p><strong>「シェーダー準備完了」の意味。</strong> 既知のモジュールとコンパイルに成功したものを照合し、選択した倍率で省略したバリエーションは別に扱います。パイプラインの作成状況、エラー、ローカルの warm.txt を確認します。準備完了の表示は確認した設定にのみ適用されます。</p>

<p><strong>シェーダーの再準備が必要な場合。</strong> 準備状況の記録には、実行ファイル、シェーダー一覧、描画倍率の情報が含まれます。ファイルのパス、サイズ、更新日時が PC 上に記録される場合もあります。ドライバーがキャッシュの一部を削除することがあります。準備完了の記録をコピーせず、移行先の PC でシェーダーを準備してください。バージョンに関する警告が出たら、効果がオフでも「グラフィック」を開いて <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 または 2.3.4 を選びます。変更を保存し、準備状況を再確認してください。</p>
</details>

<details open><summary><strong>🧰 ビルドツール、フォント、コンポーネントのバージョン</strong></summary>

#### コードの出所と開発ツール

<p><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版。 <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> と <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> のスクリプトが準備とビルドを制御します。ネイティブコードのコンパイルには <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> の <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> と <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> を使います。<a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> 製のシェルは <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET 8</a> と <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a> を利用し、<a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> がローカルの <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>、<a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a>、<a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a> で構成された画面を表示します。</p>

<p><strong>グラフィックとメディア。</strong> このプロジェクトでは <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> と <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> を使用します。<a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> は公開されているシェーダーコードとルックアップテーブルを利用します。<a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> は過去のフレームの情報を使います。現在のビルドは FSR 3.1.6 と 2.3.4 に対応し、フレーム生成は行いません。<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> の構成要素一覧には、<a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a> によるメディアのデコード、<a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a>、<picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream 由来の <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a> 係数も記載されています。実際のパッケージの内容はプラットフォームとビルドによって異なります。</p>

<p><strong>出典とライセンス表記。</strong> 元のプロジェクトの <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md"><code>THIRD_PARTY.md</code></a> には、<a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>、<a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> の識別子データベース、補助ライブラリに由来する部分が記載されています。<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL には <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> ライセンス、<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 には <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> ライセンスが適用されます。対象のバージョン、条件、必要な表記は各コンポーネントの資料で確認してください。</p>

#### ランチャー、HUD、ボタンの書体

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> メイン画面にはランチャーに組み込んだ可変フォント <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest を使っています。一部のオーバーレイも同じ書体です。キーの表示には <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest を基に作成した字形セットを使います。© 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>システムフォント。</strong> エディション ID と一部の数値の表示には等幅フォントを使い、利用できる場合は <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> を使います。代替フォントには <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> と汎用のサンセリフ体が含まれます。不足する字形は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows が補うことがあります。インストール済みフォントを参照しても、そのフォントファイルを再配布する権利は得られません。</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> と <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>。 ソースツリーにはネイティブ UI 用の <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed のラテン文字版とキリル文字版があり、ブランド素材には <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit が含まれます。すべての画面で使用しているわけではありません。© 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. どちらにも <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1 が適用されます。</p>

<p><strong>原作のゲーム画面。</strong> 一部の HUD 表示例では、ビルドツールがゲーム内の fonts.gfx から内部名 <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed の字形の輪郭と送り幅を読み取ります。これはランチャーのオープンフォントライセンスの対象外となる別の素材です。表示例の利用や公開については個別に確認が必要です。</p>

#### コンポーネントのバージョンと利用条件

<p><strong>ビルドツール。</strong> <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> ツールチェーンには <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a>/Clang、<a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a>、<a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a> が含まれます。ここには <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM 例外条項付き <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> を含む開発パッケージのライセンス表記を掲載しています。ビルド済みアプリの実行にこれらの開発ツールを別途インストールする必要はありません。</p>

<p><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版ランチャーのシェル。 x64 ビルドでは <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> 8.0.34 と <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26 を使用します。SDK はシェルと画面をつなぎます。インストール済みの <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> は別に更新されるため、バージョンが異なる場合があります。バージョンとライセンス本文については<a href="Notices.md">各コンポーネントの権利表記</a>を参照してください。</p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. ここでは外部の圧縮・展開ソフト <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip 26.05 を取り上げています。コードの大部分には <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>、一部には <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a> が適用されます。また、一部のコードには、互換性のある <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR 圧縮ソフトの開発に関する制限など、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;unRAR の制限が適用されます。インストールしたバージョンが異なる場合は、その版の License.txt を確認してください。</p>

<p><strong>画像、圧縮、オーディオ。</strong> ソースツリーには画像入出力用の <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> と <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write が含まれ、<a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> ライセンスまたはパブリックドメインの扱いを選べます。<a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 のライセンス表記には Jean-loup Gailly と Mark Adler が定めた条件が記載されています。<picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream 由来の <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> 係数には <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a> ライセンスを適用しています。</p>
</details>

---

<sub>[↑ プロジェクト資料に戻る](README.md#プロジェクト資料) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
