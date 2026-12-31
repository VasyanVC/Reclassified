# テスト履歴

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CHANGELOG.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CHANGELOG.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CHANGELOG.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CHANGELOG.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CHANGELOG.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CHANGELOG.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CHANGELOG.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CHANGELOG.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#はじめに"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;ガイド一覧</a> › <a href="docs/README.md#テスト">📊 テスト</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · ファイルとビルド手順

- 📂 バージョン 0.0.2 ではゲームのセットアップで「フォルダー」を選び、1 つの地域版が入っている親フォルダーを指定します。ランチャーはサブフォルダー内の `sce_sys/param.sfo` を読み取り、本編、更新データ、地域、バージョンを判別します。1.00 では本編だけでプレイできます。
- 📦 ZIP、7z、RAR は 2 階層まで入れ子にできます。1 回のインポートの上限は、アーカイブ 16 個、合計 50,000 項目、展開後の合計サイズ 8 GiB です。
- 🌐 マルチプレイは現在利用できません。2027 年に提供を開始する予定です。

SDK の引数を使ったローカルテストで、全 4 地域の選択、不正な入力の処理、プロフィールの分離、更新データ 1.02 を適用した PCSB00232 の起動を確認しました。カタログからのインストールは未検証です。

[RecompLauncher](https://recomplauncher.com/sdk) で Reclassified 0.0.2 の **Easy Setup** を開き、ゲーム本編のフォルダーを選びます。同じ地域のアップデート 1.02 のフォルダーと、PS Vita の公式システムソフトウェア 3.74 も任意で指定できます。システムソフトウェアには、未変更の PUP ファイルか検証済みのシステムフォルダーを使います。

インポートの完了を確認してください。RecompLauncher は準備時に選択したファイルを一度だけ取り込みます。**Play** を選ぶと Reclassified が開きます。システムソフトウェアを省略した場合は、ここで追加します。シェーダーを準備してからゲームを開始します。

RecompLauncher をインストールしなくても Reclassified.exe を直接起動できます。直接起動した場合や **Skip Easy Setup** を選んだ場合は、ゲームのセットアップでファイルを手動で取り込みます。Reclassified で RecompLauncher のインストール先を指定する必要はありません。

インポートの完了を確認したら、ゲームはライブラリに保存されています。起動に元のコピーは不要です。インストール先の外にある元のゲームファイルやゲームイメージは削除できます。再インストール用のバックアップは保管してください。

Reclassified のインストールフォルダーはデータを含めて丸ごと保管してください。直接起動では `Data`、[RecompLauncher](https://recomplauncher.com/sdk) 経由では `recompdata` にデータが保存されます。プロフィールは自動で移行されません。

[RecompLauncher](https://recomplauncher.com/sdk) のカタログへの掲載は未確認です。

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

## 2026-12-31

**新機能 · 0.0.1** · [リリース](https://github.com/VasyanVC/Reclassified/releases)

2026年12月31日、<a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 向けの初版となる <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1 をリリースしました。 最初のプロフィールには画面、グラフィック、サウンド、操作、HUD の初期設定が用意されています。順番に確認することも、すぐにゲームの準備に進むこともできます。ファイルとシェーダーを準備すればオフラインでプレイできます。ランチャーは 8 言語に対応し、初期設定ではプロフィールとセーブデータを Data フォルダーに保存します。

**バージョン 0.0.1** · [PC 版の特徴](../../docs/guide/ja.md#pc-版とオリジナルの-ps-vita-版の違い) · [ZIP の選び方](../../docs/guide/ja.md#リリースソースコードおよびサードパーティのランチャー) · [SHA-256 の確認](../../docs/guide/ja.md#証明書デジタル署名ファイル検証)

🛠️ **クイックスタート**

- ランチャーがお手持ちのゲームの地域とバージョンを判別し、対応するコンパイル済みの <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 用実行ファイルを自動で選択します。お使いの PC でゲームのコードをコンパイルする必要はありません。
- <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> のシステムソフトウェア 3.74 は、ダウンロードを選ぶと <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトから自動でインストールされます。未変更の PUP ファイルまたは準備済みの 3.74 のフォルダーも選べます。ランチャーは PUP のサイズと SHA-256 ハッシュ、またはフォルダー内の必須ファイル 3 点を検証します。他のバージョンにはまだ対応していません。
- ゲームとアップデートをまとめて取り込むには、<code>app0</code> と <code>patch0</code> が入っているフォルダーを選択します。両方のタイトル ID が一致している必要があります。バージョン 1.00 には <code>app0</code> だけで十分です。練習にはアップデート 1.02 が必要です。
- インポートが完了するまでお待ちください。案内が表示されたら、GPU 用のシェーダーを準備してからプレイを開始してください。

<sub>以前のビルドでの結果です。今回のビルドの起動テストは別途記録しています。</sub>

Windows のテスト機で、展開、ファイルの整合性、プロフィール作成、2 通りの初期設定、オフライン起動を確認しました。メモリ 8 GB のクリーンな環境での検証は今後行います。

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🖥️ **<a href="../../docs/guide/ja.md#02-互換性とパフォーマンス">02 互換性とパフォーマンス</a>** — <a href="../../docs/guide/ja.md#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a>
- 📦 **<a href="../../docs/guide/ja.md#03-セットアップと起動">03 セットアップと起動</a>** — <a href="../../docs/guide/ja.md#シェーダーキャッシュ起動準備">シェーダー、キャッシュ、起動準備</a>
- 🎮 **<a href="../../docs/guide/ja.md#04-pcゲームの設定">04 PCゲームの設定</a>** — <a href="../../docs/guide/ja.md#計測値の確認と読み方">計測値の確認と読み方</a>
- 👤 **<a href="../../docs/guide/ja.md#06-プロフィールと進行状況">06 プロフィールと進行状況</a>** — <a href="../../docs/guide/ja.md#プレイ時間と統計">プレイ時間と統計</a>

</details>

[現在の互換性](README.md#互換性) · [ビルドを切り替える前に](docs/Installation.md#更新) · [各テストで確認できること](docs/Editions.md#結果の読み方)

[未解決のリグレッション](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [報告に補足コメントを追加](docs/Reports.md#追加コメントをコピーする) · [最近の変更を確認する方法](docs/Feedback.md#最近の改善点の確認) · [今後テストが必要な項目](docs/Feedback.md#既知の制限と未検証の項目)

## テスト結果

> **開発者による確認** · 開発者は全ミッションをクリアし、再プレイでも進行を妨げる問題がないことを確認しました。 開発者がテストしたコントローラーでは振動が正常に作動しました。 開発者は構成の異なる複数の PC でゲームの動作を確認しました。 開発者によるプレイテストと性能測定は別々に実施しました。

[振動](docs/ROADMAP.md#5-実機のコントローラーで振動をテストする) · [各地域版の再プレイ検証](docs/ROADMAP.md#6-地域版ごとに最後まで通してプレイする)

**テスト実施時点の結果** · 2026年12月29日 · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版ランチャー · 内部テスト版 0.0.1

| 項目 | 手元の環境で確認したこと | 今後の確認事項 |
| --- | --- | --- |
| [ゲームの起動](docs/Editions.md#起動テスト) | 4 エディションで行った計 30 回の起動テストはすべて、489 フレーム目まで進んでランチャーに戻りました。各回とも 1.00 または 1.02 に対応するデータファイルを使用しました。 | 各バージョンでプレイできるミッションと、最後まで通してプレイできるかどうか |
| [アーカイブの選択](docs/Installation.md#3-ゲームをインポートする) | 同じ 40 件のメタデータを使ったテストでは、フォルダー、ZIP、<picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR のいずれでも結果が一致しました。<picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows でのアーカイブ選択テスト 44 件には、キリル文字や日本語を含むパスもありました。 | その他の圧縮方法とアーカイブツール |
| [ゲームのアップデート](docs/Installation.md#3-ゲームをインポートする) | ZIP、<picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、単一ファイルの <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 からそれぞれ日本版のゲーム本編をインストールし、同じ形式で対応するアップデート 1.02 を適用しました。毎回、再起動後にインストール状態を確認しました。 | 他のエディションや単体の PKG ファイルからのインストール |
| [アップデート後の初回起動](docs/Editions.md#起動テスト) | 別の ZIP テストでは、インストール済みのランチャーでシェーダーを準備し、更新後のファイルから 1.02 を起動しました。ランチャーに戻るとセッションが 1 件記録されました。 | アップデート後にミッションを最後までプレイできるかどうか |
| [プロフィール](docs/Profiles.md#プロフィールの設定を再開する) | プロフィールを切り替えると、切り替え前に要求したリセット、削除、エディションの変更は実行されませんでした。中断したセットアップは再起動後に再開されました。 | 旧バージョンのプロフィールを使った移行テストの拡充 |
| [色調プリセット](docs/PLAYER.md#色調プリセット) | 「元に戻す」「キャンセル」「リセット」と、再起動後の保存枠の再利用を確認しました。応答が届かない状況と編集の競合も再現しました。 | 旧ビルドからインポートした他のプロフィールでの確認 |
| [インターフェース](docs/PLAYER.md) | 8 言語、5 種類のウィンドウサイズで 12 画面を確認しました。「情報」の QR コードは全 120 件の検証で正しいリンク先と一致しました。 | 他のディスプレイや実機のコントローラーでの確認と翻訳の見直し |
| [ガイド検索](docs/PLAYER.md#ランチャーのガイド内を検索する) | 8 言語、2 種類のウィンドウサイズで全 113 見出しを検索しました。画面に表示された見出し、キーボードショートカット、検索をクリアした後も開いているトピックを確認しました。 | 他の入力方法やスクリーンリーダーでの検証 |
| [支援者一覧](docs/Projects.md#支援者一覧) | 公開リストを確認し、テスト用のデータで検索、スクロール、再接続を検証しました。 | 今後の支援者一覧の更新が実際に反映されるかどうか |
| [バージョンの確認](docs/Installation.md#更新) | 応答が届かない状況を再現した後、次のリクエストは完了し、ランチャーにローカル版の状態が表示されました。サーバーからの応答は模擬したものです。このビルドには更新情報の取得先が設定されていません。 | 実際のリリースを対象にした更新確認の一連の動作 |
| [リソース](docs/Performance.md#ランチャーのリソース使用量) | 同じ PC で CPU 使用率とプライベートメモリ使用量を比較し、最小化と復元のテストを繰り返しました。 | メモリ 8 GB の PC と長時間のセッションでの検証 |

30 回の起動テストには、準備済みのローカルファイルと個別のテスト用プロフィールを使いました。インポートの検証には日本版の別のコピーと検証済みのシステムコンポーネントを使いました。ZIP と <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 ではファイルを圧縮せずに格納し、<picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z では圧縮しました。

- **ファームウェアの確認** · ランチャーはインストール前に選択したファイルを再確認します。[システムソフトウェアの検証](docs/Installation.md#4-システムソフトウェアを設定する)には、<picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 公式の未改変の PUP ファイルが必要です。対応目標は 3.74 以降ですが、現行版で使用できるのは 3.74 のみです。
- <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon での性能 · [AC 電源接続時の再テスト](docs/Performance.md#ac-電源接続時の再テスト)では、結果にばらつきがありました。[別のミッション 7 のテスト](docs/Performance.md#ミッション-7-の測定結果の再現性)では、最後の 2 回を合わせた平均が 15.53 FPS でした。どちらも 60 FPS を維持できませんでした。

**テスト実施時点の結果** · 非公開の開発版 · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · 2026年12月15日時点のテスト結果

| 項目 | テスト版で確認したこと | 未確認の項目 |
| --- | --- | --- |
| キャンペーン | PCSB00232 にアップデート 1.02 を適用し、作戦 1 が動作することを確認しました。別の [<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon テスト](docs/Performance.md#radeon-でのキャンペーンテスト)では 10 ミッションの開始時に性能を測定しました。 | キャンペーンを最後までクリアできるかどうか |
| エディション | エディションとバージョンの全 8 通りの組み合わせで使用するパッケージファイルを検証 | 各地域版での全編の通しプレイ |
| 入力 | ミッション中のキーボードとマウスの操作、<picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense の認識 | 実機での振動とモーション入力、コントローラーでの全編の通しプレイ |
| 設定 | 再起動後もゲームとランチャーの両方で音量、視野角、表示モードの設定を維持 | 他のディスプレイや PC での検証 |
| オーバーレイ | ゲーム内で変更したボタンの割り当てがランチャーに反映されることを確認 | 他のコントローラー実機とカスタムレイアウト |
| パフォーマンス | モニタリングの 5 種類の表示と「オフ」を切り替え | さまざまな PC での性能 |
| ローカルトロフィー | ブロンズトロフィーを獲得し、再起動後に確認 | 全トロフィーの獲得条件 |
| 音声 | セリフ、効果音、メニュー音楽を個別にミュートできることを確認 | ゲーム全編を通した聴感上の音質 |

[測定値の比較](docs/Comparison.md) · [パッケージの検証結果の見方](docs/Editions.md#表の見方)

## 2026-12-29

- [ゲームの準備](docs/Installation.md)では、ゲーム本編がない状態、システムソフトウェアがない状態、シェーダー準備中、起動可能な状態を区別して表示します。ファームウェアのインストールが未完了の場合は、起動可能と判定しなくなりました。
- [ファイル選択](docs/Installation.md#3-ゲームをインポートする)時に、アーカイブ内のゲーム本編とアップデートをそれぞれ確認してから選択を受け付けるようになりました。セットアップウィザードの途中で手順を中断しても「戻る」と「次へ」を使えます。
- [プロフィールとアーカイブの復元](docs/Profiles.md)時に、設定途中のプロフィールを設定済みのものと分けて扱います。使用中のプレイヤーを更新すると、別のプレイヤーに対して行った以前の確認は無効になります。エクスポート済みのファイルを誤って上書きしないようにしました。
- [ホーム画面](docs/Projects.md#支援者一覧)でアカウントメニューを開いても、支援者一覧とマルチプレイのお知らせが表示されます。更新に失敗した場合は、一覧が空の場合とは異なるメッセージが表示されます。
- [メニューの音楽](docs/PLAYER.md#メニューの音楽)をミュートしている間は、再生位置の表示を更新する頻度を下げました。無音状態が続いた後に読み込みに失敗しても、再試行時に曲の再生位置が保持されます。タッチ操作で再生位置を変える際は最初に触れた指だけでプレビューを操作し、ドラッグを取り消すと元の位置に戻ります。
- [設定](docs/PLAYER.md#保存キャンセルリセット)の保存またはキャンセルが完了してから、次の変更を行えるようになりました。メニューに戻る際に言語を切り替えても、選択内容が保存されます。
- [画面](docs/PLAYER.md#色調プリセット)設定で、直前の色調整を残したまま名前の変更を取り消せます。終了時にキャンセルすると、未保存のプリセットだけが使っていた保存枠が空きます。
- [ニックネームやプリセット名がメニューの項目名と同じでも、言語を切り替えたときに入力した名前がそのまま残ります](docs/Profiles.md#プロフィールの設定を再開する)。
- [HUD レイアウト](docs/PLAYER.md#hudエディタ)の保存完了通知がランチャーに届かなかった場合は、保存済みプリセットを確認するようになりました。振動テストも応答待ちの間は重複したクリックを受け付けません。
- 「[情報](docs/Projects.md#開発者)」では、開発者のプロフィール、[AI ツールとその役割](docs/AI.md#ツールと役割分担)、支援方法、現時点での機能制限をランチャーの全 8 言語で読めます。[検索結果](docs/PLAYER.md#ランチャーのガイド内を検索する)から長いライセンス本文を読み込んでも、選択した見出しが画面内に残ります。バージョンに関する注記は原文のままです。
- このビルドで利用できたのはローカルプレイだけです。[現在のマルチプレイの計画](docs/ROADMAP.md#マルチプレイ)をご覧ください。

## 2026-12-15

### 再現可能な比較

- [タイトル画面テスト](docs/Performance.md#オーバーレイによる負荷)では、各状態で 2 回ずつ測定しました。別途、[ランチャーからゲームへの移行](docs/Performance.md#ランチャーの性能測定)も確認しました。テストの再現方法は[比較ガイド](docs/Comparison.md)をご覧ください。

### ランチャーとオーバーレイの性能測定

- ランチャーは必要に応じて 4 枚のヘルプ画像を読み込みます。通常サイズとコンパクトサイズの両方で、ライセンス本文、ページ移動、起動を確認しました。
- [変更前後の測定](docs/Performance.md#オーバーレイによる負荷)ではタイトル画面での CPU 使用率と常駐メモリ使用量を調べました。同じページの上部にあるシーン別のベンチマークでは、別のビルドを使用しています。

### オーバーレイとプロフィールの操作

- ゲーム内で変更したオーバーレイのボタン割り当てがランチャーにも反映されました。
- キーボードとコントローラーの操作ガイドに、保存したショートカットが表示されます。新規設定時のマスター音量の既定値は 100% になりました。すでに設定した音量は変わりません。
- コンパクト表示のランチャーで、ショートカットの登録と復元、トロフィー表示、画面移動を確認しました。ソフトウェアによる入力テストでは、コントローラーのボタン割り当て枠 26 個とトリガーを確認しました。実機の振動やモーションセンサーの動作は測定していません。
- 以前のビルドでの結果です。今回のビルドの起動テストは別途記録しています。 6 種類のランタイムのビルド結果は、パッケージ内の対応するファイルとすべて一致しました。今回の確認で他のエディションのミッションが検証済みになったわけではありません。

## 2026-12-14

- ランチャーはタイトル ID とゲームのバージョンから必要なビルドを特定します。
- **作戦 1** — 個別のテスト用プロフィールで PCSB00232 1.02 をテストし、キーボードとマウスの操作、オーバーレイのショートカット、表示設定の変更を確認しました。
- **プロフィール設定の保持** — 再起動後もランチャーとゲームの両方で視野角、音量、表示モードの設定が保持されることを確認しました。
- **サウンド** — セリフ、効果音、メニュー音楽を個別にミュートしながら <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows の音声出力を記録しました。聴感上の音質はまだ評価していません。
- **モニタリング** — 「FPS のみ」「詳細」「フレーム間隔」「システム」「コンパクト」「オフ」を確認しました。ショートカットの案内が消えた後もモニタリング表示が残ることを確認しました。
- **トロフィー** — オフラインプレイ中に獲得したブロンズトロフィーの記録が再起動後も残ることを確認しました。
- **練習** — スクリプトを使った 14 回のセッションで、検証対象の 8 つの効果のうち 7 つを確認できました。味方を保護する効果は確認できませんでした。

リポジトリのアーカイブにはソースコードとドキュメントが含まれます。実行可能なランチャーは [Releases](https://github.com/VasyanVC/Reclassified/releases) からダウンロードしてください。 · [リリース](https://github.com/VasyanVC/Reclassified/releases)
