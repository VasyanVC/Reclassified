# 不具合と改善

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Feedback.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Feedback.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Feedback.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Feedback.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Feedback.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Feedback.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Feedback.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Feedback.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#トラブルシューティング">🛟 トラブルシューティング</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [ソースコードとビルド手順](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🚀 **<a href="../../../docs/guide/ja.md#01-概要と使い方">01 概要と使い方</a>** — <a href="../../../docs/guide/ja.md#不具合の調査と報告">不具合の調査と報告</a>
- ⚖️ **<a href="../../../docs/guide/ja.md#09-権利と条件">09 権利と条件</a>** — <a href="../../../docs/guide/ja.md#費用をかけずに協力する方法と金銭的な支援">費用をかけずに協力する方法と金銭的な支援</a> · <a href="../../../docs/guide/ja.md#mod-と最適化">MOD と最適化</a>

</details>

**不具合がありましたか？** [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [未解決の不具合を確認](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [専用フォームを探す](../SUPPORT.md#報告フォームを選ぶ)

**改善できそうな点はありますか？** [改善を提案](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [検討中の提案](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [議論の多い提案](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## 既知の制限と未検証の項目

[システムソフトウェアの互換性](Installation.md#4-システムソフトウェアを設定する) · <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony のサイトからシステムソフトウェアをダウンロードするか、未変更の PUP ファイルを選択してください。対応目標は 3.74 以降ですが、現在使用できるのは 3.74 のみです。0.0.2 の「3.74 フォルダー」は以前のインストールで展開済みのファイルを再利用する場合にのみ使います。

この表には現在の制限、予定している機能、未検証の項目をまとめています。[テスト履歴](../CHANGELOG.md#テスト結果)では、12 月 15 日のプレイ結果と 12 月 29 日のランチャーの検証を区別しています。対応する Issue がない項目もあります。報告は[課題管理システム](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue)をご覧ください。

| 項目 | 分かっていること | 役立つ情報 |
| --- | --- | --- |
| 🖥️ 対応プラットフォーム | <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 0.0.1。[他のプラットフォームへの移植計画](ROADMAP.md#プラットフォーム別の開発順序)にリリース日は設定されていません。<picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U 版は未定です。 | 移植先の提案には、[その機器での使い方を具体的に記載](#改善を提案)してください。 |
| 📊 フレームレート | 内蔵 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon は[ミッション 7 の再テスト](Performance.md#ミッション-7-の測定結果の再現性)でも[ミッション 1 のライティングテスト](Performance.md#ミッション-1-のライティングテスト)でも、目標の 60 FPS に届きませんでした。 | [比較結果](Comparison.md)には GPU、電源の種類、描画倍率、シーンを記載してください。 |
| ゲームの言語 | 利用できる言語とムービーはエディションによって決まります。選択したゲーム言語はセリフにも反映されます。ランチャーの言語は、ランチャーの表示、トロフィー通知、スキップの案内に適用されます。 | [タイトル ID を確認](Editions.md)してください。対応言語を選んでも別の言語が表示される場合は、[誤ったテキストを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml)してください。 |
| オーバーレイのショートカット | オーバーレイの開閉にはキーまたはコントローラーのボタンを割り当てられます。マウスボタンやスティックの軸は使えません。 | [機能しないボタン割り当てを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)するか、[他の入力方法への対応を要望](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)してください。 |
| 統計データ | 日時の記録がない場合や、カウンターが記録されていない古いセーブデータでは、値が空欄になることがあります。 | [表示されない統計を確認](PLAYER.md#一部の統計が表示されない理由)してください。以前記録された値が消えた場合は、元のセーブデータをそのまま残してください。 |
| キャンペーン | 開発者は全ミッションをクリアし、再プレイでも進行を妨げる問題がないことを確認しました。 全 8 通りの組み合わせで[起動とランチャーへの復帰の確認](Editions.md#起動テスト)に合格しました。別途記録したプレイ結果は PCSB00232 1.02 の作戦 1 が対象です。 | エディション、ミッション、最後に到達したチェックポイントを添えて[テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)してください。 |
| マルチプレイ | 2027 年に提供開始予定。 | [ロードマップ](ROADMAP.md#マルチプレイ)をご覧ください。現行版ではローカルプレイが可能です。 |
| 実機のコントローラー | 開発者がテストしたコントローラーでは振動が正常に作動しました。 <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense の認識を確認済みです。ソフトウェアによる入力テストでは、実機の振動やモーション入力への対応は確認できません。 | [使用した機器](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)、接続方法、フィードバックが生じるはずの操作を記載してください。 |
| オフライン練習 | テストした 8 つの効果のうち 7 つで効果を裏付ける結果が得られました。味方を保護する効果は未確認です。 | [テスト報告](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)にシーンと実際の結果を記録してください。 |
| パフォーマンス | 掲載したノート PC の測定結果はメモリ 16 GB の環境で得たものです。同じ条件での 8 GB の測定記録はありません。 | [同じ区間、ドライバー、描画倍率、フレームレート上限で 2 回の結果を比較してください](Comparison.md)。 |

### 確認したい 2 つの点

どちらも内部テストで 1 回ずつ発生し、その後の確認では再発していません。再現できなくても報告できます。

| 確認した症状 | 報告に含める情報 |
| --- | --- |
| 「[ゲームの準備 → データベース](Profiles.md#データベースでファイルを探す)」で Tab を押すとフォーカス枠が消える。 | ドイツ語でのテストでは目的のエディションに移動できましたが、ブラウザーにキーボードのフォーカスが表示されませんでした。[最後に枠が表示されたボタン](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)、表示言語、表示倍率、直前にウィンドウのサイズ変更やアプリの切り替えを行ったかどうかを報告してください。 |
| ミュート中に[メニュー音楽](PLAYER.md#メニューの音楽)の再生位置が飛ぶ、または止まる。 | タッチ操作を行う前に、タイミングの測定値が 1 回だけ許容範囲の 160 ms を外れました。原因は不明です。[表示された再生時間](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)、ウィンドウが表示されていたかどうか、曲がループした直後だったかどうかを報告してください。 |

## 最近の改善点の確認

すでに特定の不具合を追跡していますか？ [自分の結果を元の報告と比較](Reports.md#報告された修正を検証する)してください。

| 変更点 | 確認方法 | 結果が異なる場合 |
| --- | --- | --- |
| オーバーレイの新しい割り当てが操作ガイドに反映される | オーバーレイで別のキーを割り当てます。ランチャーを開き直して同じプロフィールを確認します。 | [入力に関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| 新規プロフィールではマスター音量が最大に設定される | 再生音をミュートして、新しいプロフィールのスライダーを確認します。元のプロフィールに戻り、保存済みの値を確認します。 | [音声に関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| ミュート中も[メニューの音楽プレイヤー](PLAYER.md#メニューの音楽)で再生時間が進む | 曲を再生して 20 秒間ミュートし、解除する前後の再生位置を確認します。曲がループするため、冒頭付近で試してください。 | [再生の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| [メニューの音楽プレイヤー](PLAYER.md#メニューの音楽)でタッチ操作による再生位置の変更 | 曲を一時停止します。波形を指 1 本でドラッグし、その位置で指を止めます。もう 1 本の指で別の位置に触れます。プレビューは最初の指の位置に残り、操作がキャンセルされた場合は元の再生位置に戻るはずです。 | [機器、ウィンドウサイズ、表示された再生時間を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| ゲーム中はランチャーのブラウザープロセスが終了する | ランチャーを表示した状態とゲームをプレイ中の状態を比較します。ゲームとランチャーのプロセスは別々に数えます。 | [対象プロセスと測定値](Performance.md#ランチャーの性能測定) |
| ゲームアーカイブの選択 | フォルダー、ZIP、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR のいずれかに収めた対応エディションを 1 つ選びます。適用する前に、検出されたタイトル ID とバージョンを確認します。キャンセルしてインストール済みのゲームに変更がないことを確認します。 | [アーカイブの要件](Installation.md#3-ゲームをインポートする) · [セットアップに関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 最初のプロフィールの設定を確認する | 設定を 1 つ変更して保存し、ランチャーを再起動します。変更した値が保存されていることを確認してください。 | [プロフィールの復元](Profiles.md#プロフィールの設定を再開する) |
| 再起動後にプロフィールの設定を再開できる | 新しいテスト用プロフィールで手順を 1 つ完了し、ランチャーを閉じて開き直します。ウィザードが最後に保存した手順に戻ることを確認します。ファイルの選択に失敗した場合は、その手順が開いたままになることを確認してください。 | [プロフィールの復元](Profiles.md#プロフィールの設定を再開する) |
| 言語変更後の名前 | テスト用プロフィールで色調プリセットに `Display` と名付け、表示言語を切り替えます。メニューの表記だけが変わり、プリセット名が変わらないことを確認します。[プロフィール一覧](Profiles.md#プロフィールの設定を再開する)と[データベース](Profiles.md#データベースでファイルを探す)も確認してください。 | [インターフェースまたはプロフィールの不具合](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| プリセットの変更を元に戻す | テスト用プロフィールでプリセットを保存します。色合いを変えてからプリセットの名前を変更し、「元に戻す」を選びます。新しい色合いを保ったまま名前だけが元に戻るはずです。終了時に「キャンセル」を選びます。同じプロフィールで「画面」を開き直し、最初に保存した色合いに戻ったことを確認します。 | [色調プリセット](PLAYER.md#色調プリセット) · [問題を報告する](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| ホーム画面に戻る際の言語変更 | 「グラフィック」を閉じてすぐにプロフィールメニューで言語を切り替えます。再起動後もメニューと同じプロフィールにその言語が適用されることを確認します。 | [言語の問題を報告](#言語に関する問題を報告する) |
| 小さなウィンドウでライセンスを検索 | 「情報」で `zlib`、次に `vgmstream` を検索します。選択した見出しが検索バーの下に表示されることを確認します。検索語を消した後も、以前開いていたトピックが開いたままか確認します。 | [ガイド検索とショートカット](PLAYER.md#ランチャーのガイド内を検索する) |
| 音声の遅延補正欄に戻る | テスト用プロフィールで「サウンド」に新しい遅延値を入力します。入力欄にカーソルを置いたままランチャーを閉じようとし、保存の確認画面で Esc を押します。入力欄を再度クリックしなくても同じ値を編集できるはずです。ランチャーを閉じ、次の確認画面で「キャンセル」を選びます。再起動して元の遅延値と音量を確認します。 | [保存、キャンセル、リセット](PLAYER.md#保存キャンセルリセット) |
| セットアップ中に前の手順に戻る | プロフィール作成中に「ゲームの準備」が開くタイミングで Esc を押します。「インターフェース (HUD)」に戻った場合は、もう一度「次へ」を選びます。「ゲームの準備」が開いたら、「戻る」と「次へ」が表示され、「戻る」で HUD に戻れることを確認します。 | [セットアップを再開](Profiles.md#プロフィールの設定を再開する) |
| 確定したゲーム言語がプロフィールに保存される | 「ゲームの準備」で強調表示された言語を選んで適用します。別のエディションも利用できる状態でランチャーを再起動し、[保存したエディション](Installation.md#5-ファイルを確認してプレイする)が引き続き選択されていることを確認します。 | [セットアップに関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 再起動後も HUD プリセットが残る | テスト用プロフィールでレイアウトに名前を付けて保存し、お気に入りに登録してフローティングパネルを移動します。ランチャーを開き直し、同じプロフィールで 3 項目すべてを確認します。 | [保存したレイアウトを確認](PLAYER.md#hudエディタお気に入りプリセット) |
| ファイルの検証とシェーダーの準備は別の手順 | ゲームとシステムソフトウェアの準備が済み、シェーダーが未準備の状態で「ゲームの準備」のメッセージを確認します。シェーダーのコンパイルを案内する表示が出て、準備が完了すると「プレイ」のロックが解除されるはずです。 | [起動準備の状態を確認](Installation.md#5-ファイルを確認してプレイする) |
| ウィンドウの高さを縮めてもデータベースのナビゲーションが表示される | 「ゲームの準備 → データベース」で Tab を使い、最後のセクションへのリンクにフォーカスを移します。ウィンドウの幅を狭めてからフォルダー間を移動します。選択したリンクが常に画面内にあり、見出しがフォーカス中の行を隠さないことを確認します。 | [データベースのナビゲーション](Profiles.md#データベースでファイルを探す) |
| コントローラーで選択したメニュー項目が開く | ホーム画面で「設定」のサブメニューを閉じたまま「設定」にフォーカスを合わせ、クリックせずにポインターをプロフィールに重ねます。下方向キーで「トロフィー」を選択します。コントローラーで決定してから戻り、「トロフィー」が選択されたままか確認します。 | [ホームメニューと操作方法](PLAYER.md) |
| 接続が復旧すると支援者一覧も更新される | 支援者一覧を開いたまま再接続します。最後に取得した有効な一覧が空だった場合は、開き直さなくても最初の名前が表示されるはずです。接続が途切れている間も、保存済みの一覧が表示される場合があります。 | [支援者一覧のトラブルシューティング](../SUPPORT.md#支援者一覧) |
| 機器の変更が「サウンド」に反映される | 別のページを開いたままヘッドセットを接続します。「サウンド」に戻って出力先の一覧を確認します。 | [音声の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| テスト中にコントローラーを再接続する | 「操作」で「振動をテスト」を 1 回試します。接続が変わったら、現在の機器でテストが使えるかどうかを確認します。テストの結果はゲーム中のフィードバックと分けて記録します。 | [コントローラーの確認](../SUPPORT.md#コントローラーの確認) |
| ファイル選択画面のタイトルがランチャーの言語に従う | 表示言語を変更し、ゲームまたはプロフィールの選択画面を開いてキャンセルします。タイトルの言語を <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 標準のボタンとは別に確認します。 | [翻訳について報告](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

開発版で確認された変更が、手元のビルドには含まれていない場合があります。以前使えていた機能が使えなくなった場合は、[リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)してください。両方のビルドの識別子が分かれば記載します。

## 改善を提案

1. [設定一覧](Settings.csv)、[ロードマップ](ROADMAP.md)、[過去の提案](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement)を確認してください。別の名前ですでに設定が存在する場合があります。
2. 同じ提案があればリアクションを付けるか、まだ議論されていない使用例を説明します。更新通知を受け取るにはスレッドを購読してください。コメント数は議論の量を表し、優先度を決めるものではありません。
3. 該当する提案がなければ[機能の要望を 1 件送信](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)します。やりたいこと、どこで困るか、解決できたことを確認する方法を 1 つ記載してください。病歴や個人情報は不要です。

<details><summary>♿ アクセシビリティの改善を提案する</summary>

プレイヤーが何を見る、聞く、または操作する必要があるかを説明してください。個人情報や医療情報の記載は不要です。

| 漠然とした要望 | 検証できる具体例 |
| --- | --- |
| 「文字を大きくしてほしい」 | 「ミニマップの大きさを変えずにセリフの字幕だけを拡大したい」 |
| 「ボタンの案内を改善してほしい」 | 「コントローラーを切り替えた後も、長押しの進行表示の横に割り当てたボタンを表示してほしい」 |

他のプロジェクトで公開されている例を任意で添えられます。該当箇所に直接リンクし、どの動作が役立つのかと、変えずに残したい点を説明してください。スクリーンショットや素材のコピーは不要です。

Area 欄で Accessibility を選びます。選択内容は Issue 本文に記録されます。メンテナーは accessibility ラベルを追加することもできます。

[分野別に要望を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [ラベル付きの報告を表示](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [変更を提案](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

提案の例 · 保存前に長い HUD ラベルをプレビューする

- **目的** — 2 つの表示言語に対応できる HUD レイアウトを作る。
- **困っている点** — 短いラベルは収まりますが、長い表記を確認するたびに言語を切り替えて同じレイアウトを開き直す必要があります。
- **確認方法** — 保存済みのレイアウトや現在の言語を変えずに、長いラベルをプレビューしてキャンセルできること。

これは要望の書き方の例です。ロードマップで実装を約束した機能ではありません。

## 言語に関する問題を報告する

🌐 まず両方の言語設定を確認してください。[ランチャーとゲームの言語を比較](Editions.md#どの言語設定を変更すればよいですか) · [言語に関する過去の報告を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

表現の誤り、意図しない言語への切り替わり、文字の欠落には「[Language or text issue](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml)」を使ってください。報告は英語で、該当する操作を簡潔に説明するだけで十分です。セリフの貼り付け、言語ファイルのアップロード、プロフィールの添付はしないでください。

- **表現は正しいが文字が見切れる** — [グラフィックの報告フォーム](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)に解像度、UI 倍率、該当する画面を記載してください。
- **手持ちのエディションに言語が収録されていない** — 不具合を報告する前に[対応言語一覧](Editions.md#ゲームの対応言語を調べる)を確認してください。
- **新しい言語への対応要望** — 「[Feature request](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)」を選び、対象がランチャー、オーバーレイ、ゲーム本編のどれかを指定してください。

[自分の報告を追跡](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [不具合報告ガイド](Reports.md) · [セキュリティポリシー](../SECURITY.md)

---

<sub>[↑ トラブルシューティングに戻る](README.md#トラブルシューティング) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
