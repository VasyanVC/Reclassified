# テスト履歴

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CHANGELOG.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CHANGELOG.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CHANGELOG.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CHANGELOG.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CHANGELOG.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CHANGELOG.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CHANGELOG.md) **[<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](CHANGELOG.md)**

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#はじめに) › [ガイド一覧](docs/README.md) › [📊 テスト](docs/README.md#テスト)</sub>

[現在の互換性](README.md#互換性) · [バージョンを切り替える前に](docs/Installation.md#更新) · [各チェック手段について](docs/Editions.md#結果の読み方)

[未解決のリグレッション](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [報告に補足コメントを追加](docs/Reports.md#追加コメントをコピーする) · [最近の変更を確認する方法](docs/Feedback.md#最近の改善点の確認) · [テストを必要としているもの](docs/Feedback.md#既知の制限と未検証の項目)

## テスト結果

2026年12月29日 · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版ランチャー · 内部版 0.0.1

| エリア | 現地で確認 | チェックの残り |
| --- | --- | --- |
| [ゲームスタートアップ](docs/Editions.md#起動テスト) | 4 エディションで行った計 30 回の起動テストはすべて、489 フレーム目まで進んでランチャーに戻りました。各回とも 1.00 または 1.02 に対応するデータファイルを使用しました。 | 各バージョンの再生可能なミッションとフルプレイスルー |
| [アーカイブの選定](docs/Installation.md#3-ゲームをインポートする) | 同じ40のメタデータ例は、フォルダ、ZIP、<picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RARで一貫した結果をもたらしました。44 <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows アーカイブのセレクションには、Cyrillicと日本語のパスが含まれています。 | その他の圧縮方法とアーカイブツール |
| [ゲームアップデート](docs/Installation.md#3-ゲームをインポートする) | ZIP、<picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、シングルボリューム<picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5から日本ベースゲームをインストールしました。同じフォーマットでマッチング1.02アップデートを適用しました。各再起動後にインストールを確認しました。 | 他のエディションとスタンドアローンPKGファイルからのインストール |
| [アップデート後の初回起動](docs/Editions.md#起動テスト) | 別々に ZIP テスト、インストールされたランチャー準備シェーダー、ラン 1.02 更新されたファイルから1回のセッションを返しに記録します。 | アップグレード後の完全なミッション |
| [プロフィール](docs/Profiles.md#プロフィールの設定を再開する) | プロフィールを切り替えると、切り替え前に要求したリセット、削除、エディションの変更は実行されませんでした。中断したセットアップは再起動後に再開されました。 | 旧プロファイルによるブロードラーマイグレーションテスト |
| [色調プリセット](docs/PLAYER.md#色調プリセット) | 再起動後にアンドー、キャンセル、リセット、およびスロット再使用をチェック。 模倣された見逃された返信と競合編集。 | 古いバージョンからインポートされたプロファイル |
| [インターフェース](docs/PLAYER.md) | 8 言語、5 種類のウィンドウサイズで 12 画面を確認しました。「情報」の QR コードは全 120 件の検証で正しいリンク先と一致しました。 | 追加表示、物理コントローラー、言語レビュー |
| [ガイド検索](docs/PLAYER.md#ランチャーのガイド内を検索する) | 全てを調べる 113 2つのウィンドウサイズで8つの言語で見出します。検索をクリアした後、目に見える見出し、キーボードショートカット、オープントピックをチェックしました。 | より多くの入力方法およびスクリーンの読者 |
| [サポーターボード](docs/Projects.md#サポーターボード) | 公開リストをチェックし、検索、スクロールおよびシミュレートされたエントリとの再接続をテストしました。 | サポーターリストへの将来のライブ変更 |
| [バージョンチェック](docs/Installation.md#更新) | 回答を省略した後、次の完了リクエストとランチャーがローカルバージョンの状態を報告しました。リモートレスポンスをシミュレートしました。このバージョンではアップデートソースはありません。 | エンドツーエンドのアップデートは、実際のリリースに対してチェックします |
| [リソース](docs/Performance.md#ランチャーのリソース使用量) | 同じPCでCPUとプライベートメモリを比較し、テストの最小化と復元を繰り返しました。 | 8 GB PC以上のセッション |

30のスタートアップは、準備されたローカルファイルとテストプロファイルを別々にチェックします。インポートチェックは、日本語版の別々のコピーと、以前に検証されたシステムコンポーネントを使用していました。ZIPと<picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5は圧縮なしでファイルを保存しました。<picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7zアーカイブは圧縮を使用しました。リポジトリには、ドキュメントとプロジェクトリソースのみが含まれています。

- **ファームウェアチェック** · ランチャーは、インストール前に選択したファイルを再確認します。[システムソフトウェア検証](docs/Installation.md#4-システムソフトウェアを設定する)は、未修正の公式<picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUPが必要です。対象は3.74以降となります。本バージョンは3.74のみとなります。
- <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon性能 · プラグイン再テストは、混合結果を示しています。別のミッション 7 平均テスト 15.53 FPS 2つの最終実行中。ネザーは60 FPSを支持しました。 · [AC 電源接続時の再テスト](docs/Performance.md#ac-電源接続時の再テスト) · [別のミッション7テスト](docs/Performance.md#ミッション-7-の測定結果の再現性)

プライベート開発バージョン · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · 12月のスナップショットをテストする 15 , 2026

| エリア | テスト版で観察 | 残りはいつ開いているか |
| --- | --- | --- |
| キャンペーン | 業務内容 1 上に走った PCSB00232 更新情報 1.02 . 別々 <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon ミッション・エントランスを10本入試。 · [Radeonテスト](docs/Performance.md#radeon-でのキャンペーンテスト) | 全キャンペーン完了 |
| エディション | 全8版とバージョンの組み合わせで使用したパッケージファイルを検証 | 地域を横断するフルプレイスルー |
| 入力 | ミッションのキーボードとマウス, <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense 検出 | 物理的な振動、動きの入力および完全なコントローラーのプレースルー |
| 設定 | 音量、フィールドのビューと表示モードは、ゲームとランチャーの間で再起動した後に持続します | より多くのディスプレイとPCを介したカバレッジ |
| オーバーレイ | ゲーム内バインディング変更がランチャーに登場したことを確認 | 他の物理的なコントローラーおよび注文のレイアウト |
| パフォーマンス | 5つのモニタービューとオフの間で切り替え | 異なるPC間でのパフォーマンス |
| ローカルトロフィー | ブロンズトロフィーを獲得し、再起動後に確認 | すべてのトロフィー条件 |
| 音声 | 独立したミュートは、音声、エフェクト、メニュー音楽をチェックします | ゲーム全体で品質を聴く |

[測定値の比較](docs/Comparison.md) · [パッケージのチェックを読む方法](docs/Editions.md#表の見方)

## 2026-12-29

- [ゲームのセットアップ](docs/Installation.md)は、不足しているゲーム、システムソフトウェアの欠落、シェーダーの準備、ゲームを開始するための準備を区別します。不完全なファームウェアのインストールは、もはや準備どおりにカウントされません。
- [ファイル選択](docs/Installation.md#3-ゲームをインポートする)は、選択を受け入れる前に、各ベースゲームをチェックし、アーカイブで更新します。セットアップウィザードのステップを中断した後、戻って次の滞在が使用可能です。
- [プロファイルとアーカイブの回復](docs/Profiles.md)は、完成したプロファイルとは別々に未完成のセットアップを維持します。アクティブプレーヤーをリフレッシュすると、別のプレーヤーの以前の確認が無効になります。既存の輸出は偶然の取り替えから保護されます。
- [ホーム画面](docs/Projects.md#サポーターボード)は、アカウントメニューが開くと、サポーターボードとマルチプレイ通知が表示されるようにします。失敗したリフレッシュは、空のリストから分離された独自のメッセージを持っています。
- [メニューの音楽](docs/PLAYER.md#メニューの音楽)は、突然変異しながら、進行状況インジケータが少なく更新されます。サイレンス期間後にロードが失敗した場合、再試行すると、トラック内の場所が保存されます。タッチで探すと、最初の指だけがプレビューを制御します。ドラッグをキャンセルすると、元のポジションが保持されます。
- [設定](docs/PLAYER.md#保存キャンセルリセット)は、より多くの変更を加えることができる前に保留またはキャンセルを待ちます。メニューに戻ると、言語を切り替えて選択を保存します。
- 表示すると、以前の色の調整を失わずに名前を変更できます。キャンセルは、未保存のプリセットでのみ使用されるスロットを解放します。 · [画面](docs/PLAYER.md#色調プリセット)
- ニックネームやプリセット名がメニューコマンドにマッチしても、言語を変更するときに入力したように、[カスタム名](docs/Profiles.md#プロフィールの設定を再開する)が保持されます。
- [HUDレイアウト](docs/PLAYER.md#hudエディタ)は、ランチャーが保存確認を失うと保存されたプリセットをチェックします。振動テストは、応答を待ちながら、重複クリックをブロックします。
- [情報](docs/Projects.md#開発者)には開発者のプロフィールが含まれます。 AI すべての8つのランチャー言語でツールとその役割、サポートオプションと現在の機能制限。長いライセンスが読み込まれると、選択した見出しが表示されるようになりました。バージョンノートは、元の文言を保持します。 · [AI ツールとその役割](docs/AI.md#ツールと役割分担) · [検索結果](docs/PLAYER.md#ランチャーのガイド内を検索する)
- このバージョンはローカルプレイのみをサポートしました。[現在のマルチプレイプラン](docs/ROADMAP.md#マルチプレイ)をご覧ください。

## 2026-12-15

### 再現可能な比較

- [タイトル画面テスト](docs/Performance.md#オーバーレイによる負荷)は、ステートごとに2つのウィンドウと別の[ランチャーハンドオフチェック](docs/Performance.md#ランチャーの性能測定)で行います。チェックを繰り返すための[比較ガイド](docs/Comparison.md)を参照してください。

### ランチャーとオーバーレイの性能測定

- ランチャーは、要求に応じて4つのヘルプ画像をロードします。デスクトップとコンパクトなチェックには、ライセンステキスト、ナビゲーション、スタートアップが含まれます。
- [測定前後](docs/Performance.md#オーバーレイによる負荷)にCPUをカバーし、タイトル画面に常駐メモリをカバーします。シーンのベンチマークは、そのページが異なるバージョンを使用しました。

### オーバーレイとプロフィールの操作

- ランチャーは、ゲームで行われたオーバーレイバインディングへの変更を反映した。
- キーボードおよびコントローラーのプロンプトは保存されたショートカットを反映します。デフォルトのマスターボリュームは、新しい設定で100%です。既存の容量の選択肢は保存されます。
- コンパクトなランチャーテストは、ショートカットキャプチャと復元、トロフィー表示とナビゲーションをカバーしました。ソフトウェア入力テストは26のコントローラーのボタン スロットを点検し、制動機付けます。物理的な振動や動きのセンシングは測定しません。
- 6つのランタイムバージョンは、パッケージされたカウンターパートと一致しました。 これらのチェックは、ミッションカバレッジを他のエディションに展開しません。

## 2026-12-14

- **パッケージの完全性** — 6 <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 実行可能は、対応するバージョンの出力と一致しました。4つの専用実行可能カバー 1.00 .2つの実行可能カバー 1.02 すべての4つのエディションのために、 <picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US 残り3人で共有する。
- **作戦 1** — 独立したプロファイルでPCSB00232 1.02をテストしました。チェックされたキーボードとマウス、オーバーレイショートカットと表示変更。
- プロファイルの永続性 — 再起動後にランチャーとゲーム全体でビュー、ボリューム、表示モードの検証フィールド。
- **サウンド** — 対話、エフェクト、メニューの音楽を個別にミュートしながら、<picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsオーディオ出力をキャプチャ。主観的なリスニング品質は、未評価のままです。
- **モニタリング** — チェックされたFPS、詳細、フレームパッシング、システム、コンパクト、オフ。モニターが見える間にショートカットヒントがクリアされたことを確認しました。
- **トロフィー** — オフライン再生中に獲得したブロンズトロフィーが再起動後に残っていることを確認しました。
- 練習 — 14 スクリプト化されたセッションは、8つのテスト効果の7つの証拠を生成しました。アリ保護効果が確認されていない。

ログレコードは内部バージョンに変更されます。公開バージョンはありません。
