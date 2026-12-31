# ランチャーの情報

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Information.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Information.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Information.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Information.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Information.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Information.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Information.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Information.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › ℹ️&nbsp;情報</sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [ソースコードとビルド手順](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · ファイルとビルド手順</summary>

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

📚 [ガイド全文](../../../docs/guide/ja.md)

**バージョン 0.0.1** · [PC 版の特徴](../../../docs/guide/ja.md#pc-版とオリジナルの-ps-vita-版の違い) · [ZIP の選び方](../../../docs/guide/ja.md#リリースソースコードおよびサードパーティのランチャー) · [SHA-256 の確認](../../../docs/guide/ja.md#証明書デジタル署名ファイル検証)

ホーム画面で「情報」を開きます。以下の 10 セクションはランチャーと同じ順序で並んでいます。トピックを選ぶと、バージョン 0.0.1ガイドの該当箇所が開きます。ランチャーでは同じ内容を英語、フランス語、ドイツ語、イタリア語、日本語、ポーランド語、ロシア語、スペイン語で読めます。

**オフライン検索** · ランチャーでキーワードをいくつか入力します。<kbd>Enter</kbd> で次の検索結果に進み、<kbd>Shift</kbd> + <kbd>Enter</kbd> で前の結果に戻ります。外部ページを開くにはインターネット接続が必要です。

📖 [テキスト版](Information.txt) · [開発ロードマップ](ROADMAP.md#プラットフォーム別の開発順序)

**クイックリンク** · [開発者について](Projects.md#開発者) · [エディションを選択](Editions.md#ゲームの対応言語を調べる) · [設定を検索](Settings.csv) · [翻訳の問題を報告](Feedback.md#言語に関する問題を報告する) · [サポート](../SUPPORT.md#症状別の対処法)

## セクション

[🚀&nbsp;概要](#概要と使い方) · [🖥️&nbsp;互換性](#互換性とパフォーマンス) · [📦&nbsp;セットアップ](#セットアップと起動) · [🎮&nbsp;設定](#pcゲームの設定) · [🎛️&nbsp;オーバーレイ](#ゲーム内のオーバーレイと設定)

[👤&nbsp;プロフィール](#プロフィールと進行状況) · [🛠️&nbsp;開発者](#作者の担当作業) · [⚙️&nbsp;テクノロジー](#技術とデータ) · [⚖️&nbsp;権利](#権利と条件) · [📜&nbsp;ライセンス表記](#ライセンス本文と注意事項)

## 概要と使い方

<sub>🚀 <a href="../../../docs/guide/ja.md#01-概要と使い方">01 概要と使い方</a> · [このセクションをプレーンテキストで読む](Information.txt#L49)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [PC 版とオリジナルの <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 版の違い](TECHNOLOGY.md#playstation-vita-版からの変更点) | PC 版で追加された機能と、プロフィールに保存される変更点を確認できます。 |
| [起動前の確認](TECHNOLOGY.md#起動前の確認) | タイトル ID を手持ちのゲームと照合し、ゲーム本編とシステムソフトウェアを別々に確認します。 |
| [変更の確認](PLAYER.md#変更の確認) | 必要なら先にゲームを一時停止します。設定を 1 つだけ変更し、同じシーンで変更前後を比較して、使用中のプロフィールを確認します。 |
| [不具合の調査と報告](Profiles.md#結果が異なる場合) | カクつきが繰り返し発生するかどうかを確認し、状況を記録します。 |

## 互換性とパフォーマンス

<sub>🖥️ <a href="../../../docs/guide/ja.md#02-互換性とパフォーマンス">02 互換性とパフォーマンス</a> · [このセクションをプレーンテキストで読む](Information.txt#L149)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [対応環境と動作要件](Installation.md#対応環境と動作要件) | 現行版と[開発段階](ROADMAP.md#プラットフォーム別の開発順序)を確認します。 |
| [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のハードウェア](Installation.md#windows-のハードウェア) | **現行版** · テストに使用したメモリ 16 GB の PC と、今後検証する予定のメモリ 8 GB の構成を比較します。 開発者は構成の異なる複数の PC でゲームの動作を確認しました。 |
| [パフォーマンスとフレーム時間](Installation.md#パフォーマンスとフレーム時間) | 同じ区間を 2 回プレイし、フレーム時間が急に長くなる箇所がないか確認します。 |
| [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux 試験計画](Installation.md#linux-試験計画) | **計画中** · 初回テストで予定している構成を確認します。 |
| [<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS と <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon](Installation.md#macos-と-apple-silicon) | **計画中** · メモリとシェーダーに関する目標や Vita Sync との連携計画を確認します。 |
| [初代 <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch](Installation.md#初代-nintendo-switch) | **計画中** · ゲーム機への移植と、PC 版でのコントローラー用ボタン表示の違いを確認します。 |

## セットアップと起動

<sub>📦 <a href="../../../docs/guide/ja.md#03-セットアップと起動">03 セットアップと起動</a> · [このセクションをプレーンテキストで読む](Information.txt#L249)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [初回設定とカスタマイズ](Installation.md#初回設定とカスタマイズ) | 最初のプロフィールの設定を確認するか、ゲームの準備に直接進みます。プロフィールを作成し、中断したセットアップを再開します。 |
| [プロジェクトの目的と配布条件](Projects.md#プロジェクトの目的と配布条件) | 他のゲームでこのランタイムを使えない理由を確認します。 |
| [作者への任意の支援](Projects.md#作者への任意の支援) | 作者本人であることを確認し、支援者一覧で自分の名前を探します。<br>[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;月額支援 ↗](https://boosty.to/vasyanvc) · [₽ 1 回限りの寄付 ↗](https://boosty.to/vasyanvc/donate) |
| [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10、PC の設定](Installation.md#windows-11windows-10pc-の設定) | パッケージに含まれるものと、別途用意するものを確認します。 |
| [プロジェクトのメンテナンスとアップデート](Projects.md#プロジェクトのメンテナンスとアップデート) | ビルドを切り替える前にプロフィールをバックアップします。 |
| [お手持ちのゲームとシステムソフトウェア](Installation.md#お手持ちのゲームとシステムソフトウェア) | インストール済みのファイルを確認し、作業用コピーの保存先を調べます。 |
| [メインメニューと起動の流れ](Installation.md#メインメニューと起動の流れ) | 「プレイ」を選べない理由や、メニュー音楽の再生位置を変える方法を確認します。 |
| [ゲームの準備とバージョンの確認](Installation.md#ゲームの準備とバージョンの確認) | 地域の異なるファイルを混在させずに、エディションの選択、インポート、切り替えを行います。 |
| [ZIP、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR、PKG のインポート](Installation.md#zip7zrarpkg-のインポート) | フォルダーまたはパッケージを選び、アーカイブ内に別のアーカイブがある場合の扱いを確認します。 |
| [インポートの制限と一時ファイル](Installation.md#インポートの制限と一時ファイル) | アーカイブの項目数の上限、一時ファイル用の空き容量、展開の制限時間を確認します。 |
| [システムソフトウェアのダウンロードとインストール](Installation.md#システムソフトウェアのダウンロードとインストール) | 初回は Sony のサイトから PS Vita システムソフトウェア 3.74 をダウンロードするか、未変更の PUP ファイルを選択してください。0.0.2 の「3.74 フォルダー」は以前のインストールで展開済みのシステムソフトウェアを再利用する場合にのみ使います。 |
| [ランチャー言語、ゲーム言語、地域](Installation.md#ランチャー言語ゲーム言語地域) | 利用できる音声言語とは別にメニューの言語を変更します。 |
| [データベース、作業ファイル、バックアップ](Installation.md#データベース作業ファイルバックアップ) | ファイルを移動またはバックアップする前に、「データベース」で保存先を確認します。 |
| [シェーダー、キャッシュ、起動準備](TECHNOLOGY.md#シェーダーキャッシュ起動準備) | ゲームの準備を終えたら、起動準備の状態を示す表示を確認します。 |
| [シェーダーコンパイルの仕組み](TECHNOLOGY.md#シェーダーコンパイルの仕組み) | 描画倍率を変更したときにシェーダーの再準備が必要になる条件を確認します。 |

## PCゲームの設定

<sub>🎮 <a href="../../../docs/guide/ja.md#04-pcゲームの設定">04 PCゲームの設定</a> · [このセクションをプレーンテキストで読む](Information.txt#L529)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [PCゲームの設定](PLAYER.md#pcゲームの設定) | 機器、画質、サウンドの各設定に対応するパネルを探します。 |
| [画面、フレームレート、視野角](PLAYER.md#画面フレームレート視野角) | ディスプレイを選び、視野角や色の設定を比較します。 |
| [グラフィック、フィルタリング、シャープネス](PLAYER.md#グラフィックフィルタリングシャープネス) | プリセット、テクスチャの詳細度、影、画像再構成の設定を比較します。 |
| [画質設定の選び方](PLAYER.md#画質設定の選び方) | 解像度、フィルタリング、シャープネスを 1 項目ずつ調整します。 |
| [計測値の確認と読み方](PLAYER.md#計測値の確認と読み方) | プレビューの表示値とプレイ中の実測値の違いを確認します。 |
| [キーボード、マウス、操作ガイド](PLAYER.md#キーボードマウス操作ガイド) | 操作の割り当てを変更するか、変更した割り当てを 1 つだけ既定値に戻します。 |
| [コントローラー、スティック、モーション、振動](PLAYER.md#コントローラースティックモーション振動) | 機器に合うボタン記号を選び、センサーをテストします。 |
| [HUDエディタ、お気に入り、プリセット](PLAYER.md#hudエディタお気に入りプリセット) | レイアウトを比較し、プリセットに名前を付けて保存します。 |
| [HUD の表示条件と動画のスキップ](PLAYER.md#hud-の表示条件と動画のスキップ) | 特定のイベントで表示される操作ガイドと、ボタン長押しによるスキップの動作を確認します。 |
| [音声の試聴と同期](PLAYER.md#音声の試聴と同期) | 音声の出力先を選び、各チャンネルをテストして遅延を調整します。 |

## ゲーム内のオーバーレイと設定

<sub>🎛️ <a href="../../../docs/guide/ja.md#05-ゲーム内のオーバーレイと設定">05 ゲーム内のオーバーレイと設定</a> · [このセクションをプレーンテキストで読む](Information.txt#L732)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [オーバーレイの開閉とサイズ](PLAYER.md#オーバーレイの開閉とサイズ) | 設定済みのショートカットでオーバーレイを開き、HUD とは別にパネルのサイズを調整します。 |
| [オーバーレイの開閉ボタンと入力機器](PLAYER.md#オーバーレイの開閉ボタンと入力機器) | 入力元ごとに異なるショートカットを設定します。 |
| [操作、割り当て、アイコン](PLAYER.md#操作割り当てアイコン) | ガイドに記載された操作に現在どのキーやボタンが割り当てられているか確認します。 |
| [ゲーム中の画面、音声、モニタリング](PLAYER.md#ゲーム中の画面音声モニタリング) | プレイ中に機器一覧を更新し、バージョン 1.02 が必要な項目を確認します。 |
| [トロフィーの進行状況と攻略](Profiles.md#トロフィーの進行状況と攻略) | カウンターを確認し、トロフィーのフィルターを両方とも解除します。 |
| [保存、キャンセル、リセット](PLAYER.md#保存キャンセルリセット) | 1 項目だけをリセットする場合と、未確定の変更をすべて破棄する場合の違いを確認します。 |

## プロフィールと進行状況

<sub>👤 <a href="../../../docs/guide/ja.md#06-プロフィールと進行状況">06 プロフィールと進行状況</a> · [このセクションをプレーンテキストで読む](Information.txt#L810)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [プロフィール、アーカイブ、リセット](Profiles.md#プロフィールアーカイブリセット) | プレイヤーを切り替え、個人用のバックアップをエクスポートします。 |
| [プロフィールのアーカイブに含まれるデータ](Profiles.md#プロフィールのアーカイブに含まれるデータ) | マニフェストを確認し、移行元の PC に残るデータを調べます。 |
| [進行状況をリセットするとどうなるか](Profiles.md#進行状況をリセットするとどうなるか) | リセットの対象となる記録を詳しく確認します。 |
| [プレイ時間と統計](Profiles.md#プレイ時間と統計) | 同じイベントを二重に数えないように合計値を確認します。 |
| [トロフィーコレクションとステータス](Profiles.md#トロフィーコレクションとステータス) | ローカルで獲得したトロフィーと通知に表示されるショートカットを確認します。 |
| [トロフィーの獲得日時とプレイ時間の見方](Profiles.md#トロフィーの獲得日時とプレイ時間の見方) | 日付が空欄になる理由や、タイムゾーンとプレイ時間の見方を確認します。 |
| [トロフィーのリンクと外部の攻略ガイド](Profiles.md#トロフィーのリンクと外部の攻略ガイド) | 表示言語ごとにどの外部ガイドが開くかを確認します。 |
| [チート、トレーニング、進行状況の変化](Profiles.md#チートトレーニング進行状況の変化) | 一時的な効果と、記録に残る直接編集の違いを確認します。 |
| [ゲーム内でのチートの適用方法](Profiles.md#ゲーム内でのチートの適用方法) | 練習を終了して通常のセーブデータに戻ります。 |

## 作者の担当作業

<sub>🛠️ <a href="../../../docs/guide/ja.md#07-作者の担当作業">07 作者の担当作業</a> · [このセクションをプレーンテキストで読む](Information.txt#L956)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [作者の担当作業](Projects.md#プロジェクトの背景と経緯) | Reclassified の開発者が担当する作業と、基盤となる Project Nativ のチームによる貢献を確認します。 |

## 技術とデータ

<sub>⚙️ <a href="../../../docs/guide/ja.md#08-技術とデータ">08 技術とデータ</a> · [このセクションをプレーンテキストで読む](Information.txt#L1033)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [静的再コンパイルの手順](TECHNOLOGY.md#静的再コンパイルの手順) | ゲーム機の CPU 命令がネイティブコードに変換される過程をたどります。 |
| [メモリ、システムコール、互換性](TECHNOLOGY.md#メモリシステムコール互換性) | ゲームが使うサービスをランタイムが提供する仕組みを確認します。 |
| [描画命令からフレームの生成まで](TECHNOLOGY.md#描画命令からフレームの生成まで) | ゲームが命令を出してから 1 フレームの画像が描画されるまでの流れをたどります。 |
| [リバースエンジニアリングと静的再コンパイル](TECHNOLOGY.md#リバースエンジニアリングと静的再コンパイル) | コードの変換と元のソースコードの復元の違いを確認します。 |
| [仕組み](TECHNOLOGY.md#仕組み) | ビルド時に行う作業と、プレイヤーの PC で行う準備を区別します。 |
| [コードの出所と開発ツール](TECHNOLOGY.md#コードの出所と開発ツール) | ランタイムやインターフェースの依存関係と、ビルドに必要なツールを確認します。 |
| [ランチャー、HUD、ボタンの書体](TECHNOLOGY.md#ランチャーhudボタンの書体) | フォントの入手元と、代替フォントに切り替わる条件を確認します。 |
| [調査したプロジェクトの比較](Projects.md#調査したプロジェクトの比較) | 参考にした資料と、プロジェクトで実際に使用するコンポーネントの違いを確認します。 |
| [調査した再コンパイラと SDK](Projects.md#調査した再コンパイラと-sdk) | コードの変換方法とランタイムの設計方針を比較します。 |
| [証明書、デジタル署名、ファイル検証](../SUPPORT.md#証明書デジタル署名ファイル検証) | 発行元を確認し、ファイルのハッシュ値をリリース時に公開された値と照合します。 |
| [インターネット接続、アカウント登録、サブスクリプション](../SUPPORT.md#インターネット接続アカウント登録サブスクリプション) | オフラインで使える機能とネットワークを使用する機能を確認します。 |
| [データ、プライバシー、ネットワーク通信](../SUPPORT.md#データプライバシーネットワーク通信) | ローカルデータ、スクリーンショットに写る個人情報の扱い、[マルチプレイの計画](ROADMAP.md#マルチプレイ)を確認します。 |
| [データの処理場所とアクセス権](../SUPPORT.md#データの処理場所とアクセス権) | PC 上のアクセス権限とクラウド同期フォルダーの仕組みを確認します。 |
| [更新、ダウンロード、外部サイト](../SUPPORT.md#更新ダウンロード外部サイト) | 自動リクエスト、手動ダウンロード、再試行の間隔を確認します。 |

## 権利と条件

<sub>⚖️ <a href="../../../docs/guide/ja.md#09-権利と条件">09 権利と条件</a> · [このセクションをプレーンテキストで読む](Information.txt#L1242)</sub>

| 「情報」内の項目 | できること |
| --- | --- |
| [配布内容と別途用意するもの](Rights.md#配布内容と別途用意するもの) | リポジトリのファイル、プレビュー版の素材、自分が所有するゲームのコピーを区別します。 |
| [費用をかけずに協力する方法と金銭的な支援](Rights.md#費用をかけずに協力する方法と金銭的な支援) | 個人用のファイルを添付せずに問題を報告します。 |
| [個人利用と共有](Rights.md#個人利用と共有) | 個人利用の範囲を確認します。 |
| [報告、動画、追加コンテンツ](Rights.md#報告動画追加コンテンツ) | 公開前にスクリーンショット、録画、ファイルを確認します。 |
| [開発に使用した AI ツール](AI.md#開発に使用した-ai-ツール) | 開発者が各ツールをどのように使ったかを確認します。 |
| [移植と配布の権利](Rights.md#移植と配布の権利) | 移植版を公開する前に必要な作業を確認します。 |
| [クレジット、権利、ライセンス](Rights.md#クレジット権利ライセンス) | 各コンポーネントの作者と適用されるライセンスを確認します。 |
| [ゲーム、プラットフォーム、商標](Rights.md#ゲームプラットフォーム商標) | オリジナル版のゲームやプラットフォーム名に関するクレジット表記を確認します。 |
| [コンポーネントのバージョンと利用条件](TECHNOLOGY.md#コンポーネントのバージョンと利用条件) | 各コンポーネントに対応するライセンス表記を探します。 |
| [スクリーンショット、ロゴ、サウンド、HUD素材](Rights.md#スクリーンショットロゴサウンドhud素材) | 共有する予定の素材の出所を確認します。 |
| [MOD と最適化](Profiles.md#mod-と最適化) | 現在使える設定と、キャンペーンの新モードやカットシーンに関する構想を比較します。 |
| [アドオンの権利と公開条件](Rights.md#アドオンの権利と公開条件) | アドオンに関する条件案とその適用範囲を確認します。 |
| [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub 以外での公開](Rights.md#github-以外での公開) | 作者がミラーサイトでの配布に設けている条件を確認します。 |
| [リリース、ソースコードおよびサードパーティのランチャー](../SUPPORT.md#リリースソースコードおよびサードパーティのランチャー) | 対象のリリースを特定し、入手元と配布者を確認します。 |
| [配布とサードパーティ製パッケージ](Rights.md#配布とサードパーティ製パッケージ) | 第三者が配布するパッケージに何が含まれる可能性があるかを確認します。 |
| [利用、保証および責任](Rights.md#利用保証および責任) | 互換性の制限とサポートの範囲を確認します。 |
| [相互運用性とコードの利用範囲](Rights.md#相互運用性とコードの利用範囲) | コードの利用目的と情報開示の範囲がなぜ重要なのかを確認します。 |
| [判例に見る再コンパイルと相互運用性](Rights.md#判例に見る再コンパイルと相互運用性) | インターフェースとソフトウェアの機能に関する事例を確認します。 |
| [国際規範と判例](Rights.md#国際規範と判例) | 引用されている条約と裁判例を探します。 |
| [互換性、改変、ライセンス](Rights.md#互換性改変ライセンス) | 争点ごとに裁判例を調べます。 |
| [ソフトウェアとライセンスに関する判例](Rights.md#ソフトウェアとライセンスに関する判例) | ソフトウェアの変更とライセンス条件に関する裁判例を探します。 |
| [インターフェース、表現方法、利用目的に関する判例](Rights.md#インターフェース表現方法利用目的に関する判例) | 画面の見せ方に関する事例を確認します。 |
| [ファイルの共有やビルドの公開前に](Rights.md#ファイルの共有やビルドの公開前に) | パッケージの内容を確認し、個人情報を削除します。 |

## ライセンス本文と注意事項

<sub>📜 <a href="../../../docs/guide/ja.md#10-ライセンス本文と注意事項">10 ライセンス本文と注意事項</a> · [このセクションをプレーンテキストで読む](Information.txt#L1628)</sub>

[25 件のコンポーネント別ライセンス表記を確認](Notices.md)するか、[原文を開く](../../../docs/NOTICES.txt)ことができます。この一覧にはプロジェクト本体とビルドツールが含まれます。実際に含まれるコンポーネントはリリースごとに異なる場合があります。

---

<sub>[↑ セクション](#セクション) · [ガイド一覧](README.md) · [ドキュメントの誤りを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)</sub>
