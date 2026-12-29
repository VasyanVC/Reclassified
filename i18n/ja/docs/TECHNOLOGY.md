# PS Vita から Windows へ

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/TECHNOLOGY.md) **[<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](TECHNOLOGY.md)**

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#はじめに) › [ガイド一覧](README.md) › [🧩 プロジェクト資料](README.md#プロジェクト資料)</sub>

[起動の流れ](#起動の流れ) · [用語集](#用語集) · [オリジナル版](#オリジナル版) · [クレジットおよび関連プロジェクト](Projects.md#クレジット)

<sub>このページでは、内部の<picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windowsバージョンについて説明します。 将来のポートについては、プラットフォームのロードマップを参照してください。 · [プラットフォームロードマップ](ROADMAP.md#プラットフォーム別の開発順序)</sub>

## 起動の流れ

開発者は、ゲームコードを翻訳し、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsの実行可能バージョンを前もって翻訳します。ランチャーは、タイトルIDとゲームバージョンにマッチするランタイムを選択します。[システムソフトウェアターゲット](Installation.md#4-システムソフトウェアを設定する)は3.74以降です。各リリースは、検証済みの元の<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sonyファイルが必要です。このバージョンでは、SonyのPUPバージョンの3.74のみの修正を受け付けています。ランチャーはPCにグラフィックパイプラインを準備します。

```mermaid
flowchart TD
    subgraph Dev["開発者側でのビルド"]
        A["Vita のコードを C 言語に変換"] --> B["Windows x64 向けにコンパイル"]
    end
    subgraph PC["プレイヤー側でのセットアップ"]
        C["ゲーム本編とパッチを確認"] --> D["対応するランタイムを選択"]
        D --> E["現行版：公式の 3.74 PUP ファイルを検証"]
        E --> F["グラフィックスパイプラインを準備"]
        F --> G["ローカルプロフィールで起動"]
    end
    B --> C
```

[エディションをチェックする](Setup.md) · [ステージをテーブルとして読む](#起動の流れを順に追う) · [シェーダーの準備](#シェーダーの準備)

## 起動の流れを順に追う

| ステージ | 何が起こるか | 確認項目 |
| --- | --- | --- |
| 開発者側でのビルド | ゲームの指示は、時間の前に翻訳され、ランタイムでコンパイルされます。 | [コンポーネントの構築](Projects.md#reclassified-が使用する技術) |
| エディションセレクション | ランチャーはタイトルをペアリングします ID 6つのパッケージ化されたランタイムの1つとバージョン。 | [8 検証済みのパッケージ](Editions.md) |
| ローカルの準備 | ゲームファイルとシステムソフトウェアは別々に検証されます。 | [インポートとファームウェア](Installation.md) |
| グラフィックの準備 | 選択したグラフィック設定では、どのパイプラインが準備する必要があるかを決定します。 | [シェーダーキャッシュ](#シェーダーの準備) |
| ゲームプレイ | ランタイムサービスゲームは、グラフィックワークを呼び出して送信します。 | [フレームの時間および記憶](Performance.md) |

## 自分の PC でコンパイルされるのは何ですか？

ランチャーは、GPUのグラフィックパイプラインを用意します。ゲームコードは既にコンパイル済みです。ドライバーの更新後、準備が再び実行されている場合は、ゲームのインポート前にシェーダーの信頼性を確認してください。 · [シェーダーのreadiness](Installation.md#更新)

| 質問 | ソリューション |
| --- | --- |
| 静的なrecompilerは何ですか。 | Vita CPUの指示をCに翻訳する[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativのツール](https://github.com/TheLostPantheon/nativ)。 |
| <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedとは? | 静的な recompilation を使用して造られるゲーム固有の港。ランチャーは、[エディションとバージョン](Setup.md#手持ちのエディションを選ぶ)のプレビルド実行可能を選択します。 |
| このリポジトリからゲームをコンパイルできますか? | リポジトリには、ドキュメントとプロジェクトリソースのみが含まれています。実行可能でソースバージョンキットも含まれません。 |

<details><summary>🔎 作業例 · ゲームのアップデートをインストールすると、どのような変更がありますか?</summary>

タイトルID PCSE00097で<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USコピーを検討してください。 タイトルIDは、ゲームバージョンの変更時に同じままになります。

| あなたのコピー | ランチャーが選ばれるもの | チェックリスト |
| --- | --- | --- |
| ベースゲームのみ | PCSE00097バージョン1.00のランタイム | [ゲーム本編](Setup.md#pcse00097-100) |
| マッチング1.02アップデートでベースゲーム | バージョン1.02の<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USランタイム | [更新されたゲーム](Setup.md#pcse00097-102) |

開発者は既に両方のランタイムをコンパイルしました。ランチャーがシェーダーを再び準備するように要求する場合、そのステップはPCにグラフィックを懸念します。ゲームの実行可能を再構築しません。他のエディションがランタイムを共有する方法を参照してください。 · [他のエディションがランタイムを共有する方法を見る](Editions.md#表の見方)

</details>

## プレイ前に

1. **入力選択。** タイトルIDとバージョンは、特定のテストに使用するゲーム実行を識別します。
2. **静的翻訳。**ツールチェーンは、<picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARMと親指のコードをCに翻訳します。
3. **ホストコンパイル。**コンパイラは、ネイティブ<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64コードを生成します。パッケージングチェックは、テストパッケージで実行可能で結果を比較します。

## プレイ中

[📊 フレームの時間を測定して下さい](Performance.md#テストの選択) · [💡 照明結果の比較](Performance.md#ミッション-1-のライティングテスト) · [🎛️ グラフィックを調節して下さい](PLAYER.md#グラフィックとパフォーマンス)

| コンポーネント | 責任について |
| --- | --- |
| ランタイム | 翻訳されたプログラムコールの<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaサービスを提供します |
| グラフィックレイヤー | 地図 <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM グラフィックスは、<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU と <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan を介してホスト GPU に動作します |
| デスクトップランチャー | プロファイルを選択し、ローカル設定を管理します |
| ゲーム内メニュー | 実行中のセッションで設定を露出し、ランチャーで共有 |

成功したコンパイラテストは、翻訳とツールチェーンをテストします。パッケージチェックでは、想定したファイルが存在することを確認します。[起動テスト](Editions.md#起動テスト)では、選択したランタイム、セッション録画、およびランチャーに戻ります。ミッションセッションは、ゲームプレイ中に入力とレンダリングを練習します。各結果は異なる質問に答えます。

## シェーダーの準備

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ は <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP プログラムを <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V に翻訳します。グラフィックパイプラインは、描画に必要なレンダリング状態とシェーダーを組み合わせます。ランチャーは、選択したゲームとレンダーの設定のために準備されたバリアントをチェックします。ドライバーまたはキャッシュの変更は、シーンを遅くする最初の訪問をすることができます。

## ローカルデータとネットワークアクセス

| アクション | データフロー |
| --- | --- |
| 情報を検索したり、プロフィールを表示したり | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2インターフェイスはローカルコンテンツを読み込みます。 |
| オフラインで再生 | アクティブなプロファイルは、PCで設定、保存、ローカルレコードを保存します。 |
| [サポーターボード](Projects.md#サポーターボード)をリフレッシュ | ランチャーは、署名なしで<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubから公開されたJSONファイルを読み込みます。 これは、ローカルで最後の有効なリストを保持します。 |
| システムソフトウェアをダウンロード | ダウンロードを選択すると、ランチャーが<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sonyに連絡し、インストールする前にファイルを検証します。オリジナルのPUPもご用意できます。 |
| アップデートをチェックする | インストールしたバージョンをローカルで読み込みます。更新リポジトリの設定により、ランチャーは最新の公開リリースで<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubをチェックすることができます。ダウンロードボタンは、お使いのブラウザでリリースを開きます。 |
| 外部ガイドを開く | システムブラウザは、選択したサイトに接続します。 |
| プロフィールをエクスポートする | ランチャーは、暗号化されていないZIPを選択した宛先に書きます。 |

ランチャーは、ホーム画面を開いたら、表示されている時間と接続が返したときに、リストを初めて確認します。チェックが失敗すると、最初の再試行は1分後に行われます。さらに、15分間隔で試行錯誤を繰り返す。自宅の画面が隠されている間、一時停止をチェックします。

ローカルコピーには、ニックネーム、サブスクリプションティア、ルーブルのワンタイムの量が含まれています。ランチャーは、QRのコードを検索またはスキャンしながら、読み込まれているリストを残します。拡大されたコードと拡張されたボードを閉じて、保留中の更新を確認します。

ローカルのニックネーム、ゲームファイル、プロフィール、または支払いの詳細を要求しません。ホストはネットワークアドレスとヘッダを見ることができます。欠落または無効な応答は再生をブロックしません。

ローカルプロファイルは、各プレイヤーの設定を別々に保ちます。他の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsのユーザーは、アンダーリーティングファイルにアクセスして、それらを読み込むことができます。

## クレジットとプロジェクトの範囲

[Project Nativ](https://github.com/TheLostPantheon/nativ)の<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedバージョン。ホスト技術については、[<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/)と[<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/)を参照してください。このドキュメントリポジトリは、ランタイムやサードパーティのゲームコンテンツを配布しません。

<details>
<summary>トピックで<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativを調べる</summary>

| 質問 | <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ ドキュメント |
| --- | --- |
| <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaコードがネイティブプログラムになるにはどうすればよいですか? | [建築設計](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| ゲームがコンソールから期待するサービスは何ですか? | [ランタイム](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| コンパイラがグラフィックプログラムをどのように翻訳するのですか? | [シェーダーコンパイラ](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativが結果を確認するにはどうすればよいですか? | [検証](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

これらのガイドは、<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativのメインブランチに従います。 ここでテストされた特定のバージョンとエディションについては、[<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#テスト結果)のテスト履歴を参照してください。

</details>

## 用語集

| 用語集 | このプロジェクトの意味 |
| --- | --- |
| AOT | 起動前のゲームコードのAhead-of-timeの翻訳とコンパイル。 |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARMと親指 | オリジナルのCPUプログラムで使用される指示セット。 |
| ABI | 関数が引数を受け取り、結果を返す方法を決定するコールルール。 |
| HLE | 翻訳プログラムに必要なシステムサービスの高レベルのエミュレーション。 |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | レンダリング作業を提出するために使用される<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaグラフィックインターフェイス。 |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita GPU 翻訳パスで処理されたプログラム形式。 |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkanで使われるシェーダープログラムの中間表現。 |
| タイトル ID | PCSE00097などの地域識別子。マッチングゲームのアップデートで同じ値を保持します。 |
| PKGとPUP | ゲームまたはパッチパッケージとシステムソフトウェアの更新、それぞれ。 |

---

[はじめに](../README.md#はじめに) · [ベンチマーク結果](Performance.md) · [各コンポーネントの権利表記](../../../docs/NOTICES.txt)

## Reclassified について

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativは、その<picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARMと親指の指示をCに翻訳し、その時間を先取りします。ネイティブコンパイラでPCを実行可能。起動時に、<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedは選択したエディションをランタイムにマッチし、ファイルを確認し、プロファイルをロードします。別の<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaエミュレータをインストールしたり、オンラインアカウントを作成したりすることなく、ローカルで再生することができます。

**PCの変更点**[<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC)は、デスクトップランチャーとゲーム内オーバーレイでランタイムを統合しました。複数のプレーヤーのための1つの取付けを使用して下さい、それぞれは保存、制御を救います、 HUD トロフィーの歴史。マウスからコントローラーへ切り替え、HUD要素を移動、またはグラフィック変更前後のフレーム時間を比較します。起動プログラムに戻ると、同じプロファイルを確認することができます。

<details open><summary><strong>🖥️ <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaからPCへ</strong></summary>

#### PlayStation Vita 版からの変更点

<p><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 版は本体の画面、ボタン、タッチ面を使います。PC 版の操作表示は入力機器とボタンやキーの割り当てに応じて変わります。</p>

<p>設定はプロフィールに保存され、その一部はプレイ中にオーバーレイから調整できます。HUD の倍率、視野角、カラーグレーディングで画面の見え方が変わります。利用できるミッションはゲームのバージョンによって異なります。</p>

#### 起動前の確認

<p>プロフィールを作成してメニューの言語を確認し、「ゲームの準備」を開きます。ゲームの言語を選ぶ前に、お持ちのゲームと地域コードが一致するか確認してください。</p>

<p>ゲームファイルとシステムソフトウェアを別々に確認します。検証に失敗した項目の読み込み元を修正して再検証し、シェーダーの準備状況を確認してください。</p>
</details>

## オリジナル版

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified)は2012年に<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vitaでリリースされました。ハンドヘルドプレイのために、その短いミッションが設計されました。オペレーションには10つのミッションが含まれている、タイムトライアルは、成功的な波に耐えることができる5つの課題と敵対テストを提供します。オリジナルのマルチプレイも登場。

現在のバージョンではローカルプレイをサポートしています。[マルチプレイ](ROADMAP.md#マルチプレイ)は2つの起動フェーズと確認済みの日付がありません。このプロジェクトは、公式のゲームサーバーに接続せず、オンラインアカウントにログインしたり、<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation トロフィーを同期したりしません。オリジナルのモードと<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaのトロフィーリストを参照してください。 · [オリジナルモード](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) · [Vita トロフィーリスト](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies)

## ランチャーの解説

<details open><summary><strong>⚙️ <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARMの指示からレンダリングされたフレームへ</strong></summary>

#### 静的再コンパイルの手順

<p>解析ツールは関数の範囲と関数間の分岐を特定します。<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のプロセッサは <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> と Thumb の 2 種類の命令形式に対応しています。命令を正しく読み取るには、アドレスと実行モードの両方が必要です。</p>

<p>再コンパイラはレジスタの操作や分岐など、各命令の動作を C で表します。例えば、条件分岐が直前の演算で設定されたフラグに依存する場合も、その関係が保たれます。機械語から元の変数名や開発者のコメントを復元することはできません。</p>

<p>PC のコンパイラが、この C コードとランタイムをあらかじめ x64 用のプログラムにまとめます。これが「静的」と呼ばれる理由です。通常の起動時に全関数を変換し直す必要はありません。GPU 用のシェーダーの準備は別の工程です。</p>

#### メモリ、システムコール、互換性

<p><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のメモリアドレスはゲームのアドレス空間内の位置を示します。ランタイムはその位置を PC のメモリ領域に対応付けます。関数の呼び出し時に引数をどこから読み取り、結果をどこに書き込むかを定める規則は、アプリケーションバイナリインターフェース（ABI）の一部です。</p>

<p>一部の呼び出しは変換済みのモジュールが処理します。それ以外はランタイムが高レベルエミュレーション（HLE）で必要なシステム機能を再現します。例えば、ファイルの読み込み時には、ゲームが想定する形式でデータと結果コードを返す必要があります。</p>

<p>この方式は事前にコンパイルしたコードと一部のシステムサービスのエミュレーションを組み合わせます。関数とその対応付けは特定のゲーム向けです。別の実行ファイルではアドレス、分岐、インポートの一覧が異なる場合があります。</p>

#### 描画命令からフレームの生成まで

<p>ゲームのロジックが表示内容を決め、描画処理を担う部分が <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM コマンドを処理して GPU 用のリソースを準備します。シェーダーは頂点の座標変換やピクセルの色の計算などを担当します。</p>

<p>キャッシュがあると準備済みのデータを再利用できます。GPU やドライバーを変更したら、ランチャーでシェーダーの準備状況を確認してください。シェーダーを再度準備しても、セーブデータは消えません。</p>
</details>

<details open><summary><strong>🎨 <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM 翻訳、シェーダーの準備、キャッシュ</strong></summary>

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

<p><strong>シェーダーの再準備が必要な場合。</strong>読みやすさは、実行可能値、シェーダーリスト、レンダリングスケールに関する情報を記録します。ローカルエントリには、ファイルパス、サイズ、変更回数が含まれます。ドライバーは、キャッシュされたエントリを緩和できます。読みやすさの記録をコピーする代わりに、宛先PCにシェーダーを用意します。バージョン警告が表示された場合、効果がオフであっても、グラフィックスを開き、<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6または2.3.4を選択します。変更を保存し、再び準備をしてください。</p>
</details>

<details open><summary><strong>🧰 ツール、フォント、コンポーネントのバージョンの構築</strong></summary>

#### コードの出所と開発ツール

<p><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版。 <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> と <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> のスクリプトが準備とビルドを制御します。ネイティブコードのコンパイルには <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm</a>-mingw の LLVM と <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> を使います。<a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> 製のシェルは .<a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows">NET 8</a> と <a href="https://learn.microsoft.com/dotnet/desktop/winforms/">Windows Forms</a> を利用し、<a href="https://developer.microsoft.com/microsoft-edge/webview2/">WebView2</a> がローカルの <a href="https://developer.mozilla.org/en-US/docs/Web/HTML">HTML</a>、<a href="https://developer.mozilla.org/en-US/docs/Web/CSS">CSS</a>、<a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript">JavaScript</a> で構成された画面を表示します。 · <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a></p>

<p><strong>グラフィックとメディア。</strong><a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> と <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> を使ったプロジェクトです。<a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>は、公開されたシェーダーコードとルックアップテーブルの上に描画します。<a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a>は、以前のフレームから情報を使用します。現在のバージョンでは、FSR 3.1.6と2.3.4をフレーム生成せずにサポートしています。<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>の在庫は、Vgmstreamの<a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>メディアデコード、<a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a>、<picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG係数もリストしています。実際のパッケージの内容は、プラットフォームやバージョンに依存します。 · <a href="https://github.com/vgmstream/vgmstream">HE‑VAG</a></p>

<p><strong>出典とライセンス表記。</strong> 元のプロジェクトの <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md">THIRD_PARTY.md</a> には、<a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>、<a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> の識別子データベース、補助ライブラリに由来する部分が記載されています。<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL には <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> ライセンス、<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 には <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> ライセンスが適用されます。対象のバージョン、条件、必要な表記は各コンポーネントの資料で確認してください。</p>

#### ランチャー、HUD、ボタンの書体

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> メイン画面にはランチャーに組み込んだ可変フォント Onest を使っています。一部のオーバーレイも同じ書体です。キーの表示には Onest を基に作成した字形セットを使います。© 2021 The Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>システムフォント。</strong> エディション ID と一部の数値の表示には等幅フォントを使い、利用できる場合は <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> を使います。代替フォントには <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> と汎用のサンセリフ体が含まれます。不足する字形は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows が補うことがあります。インストール済みフォントを参照しても、そのフォントファイルを再配布する権利は得られません。</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> と <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>。 ソースツリーにはネイティブ UI 用の <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed のラテン文字版とキリル文字版があり、ブランド素材には <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit が含まれます。すべての画面で使用しているわけではありません。© 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. どちらにも <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1 が適用されます。</p>

<p><strong>原作のゲーム画面。</strong> 一部の HUD 表示例では、ビルドツールがゲーム内の fonts.gfx から内部名 <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed の字形の輪郭と送り幅を読み取ります。これはランチャーのオープンフォントライセンスの対象外となる別の素材です。表示例の利用や公開については個別に確認が必要です。</p>

#### コンポーネントのバージョンと利用条件

<p><strong>ビルドツール。</strong> <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> ツールチェーンには <a href="https://llvm.org/">LLVM</a>/Clang、<a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a>、<a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a> が含まれます。ここには LLVM 例外条項付き <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> を含む開発パッケージのライセンス表記を掲載しています。ビルド済みアプリの実行にこれらの開発ツールを別途インストールする必要はありません。</p>

<p><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版ランチャーのシェル。x64バージョンでは、<a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft .NET</a> 8.0.34と<a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26を使用しています。SDKはシェルをインターフェイスに接続します。インストールされた<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2ランタイム</a>のアップデートは別々で、異なるバージョンを持つ場合があります。バージョンとライセンステキストのコンポーネントの通知を参照してください。 · <a href="Notices.md">各コンポーネントの権利表記</a></p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. ここでは外部の圧縮・展開ソフト 7-Zip 26.05 を取り上げています。コードの大部分には <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>、一部には <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a> が適用されます。また、一部のコードには、互換性のある RAR 圧縮ソフトの開発に関する制限など、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;un<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR の制限が適用されます。インストールしたバージョンが異なる場合は、その版の License.txt を確認してください。</p>

<p><strong>画像、圧縮、オーディオ。</strong> ソースツリーには画像入出力用の <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> と <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write が含まれ、<a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> ライセンスまたはパブリックドメインの扱いを選べます。<a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 のライセンス表記には Jean-loup Gailly と Mark Adler が定めた条件が記載されています。vgmstream 由来の <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> 係数には <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a> ライセンスを適用しています。</p>
</details>

---

<sub>[↑ プロジェクト資料に戻る](README.md#プロジェクト資料) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
