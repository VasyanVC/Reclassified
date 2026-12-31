# 性能テストと回帰テスト

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Comparison.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Comparison.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Comparison.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Comparison.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Comparison.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Comparison.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Comparison.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Comparison.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#テスト">📊 テスト</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🚀 **<a href="../../../docs/guide/ja.md#01-概要と使い方">01 概要と使い方</a>** — <a href="../../../docs/guide/ja.md#変更の確認">変更の確認</a>
- 🖥️ **<a href="../../../docs/guide/ja.md#02-互換性とパフォーマンス">02 互換性とパフォーマンス</a>** — <a href="../../../docs/guide/ja.md#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a>
- 🎮 **<a href="../../../docs/guide/ja.md#04-pcゲームの設定">04 PCゲームの設定</a>** — <a href="../../../docs/guide/ja.md#計測値の確認と読み方">計測値の確認と読み方</a>
- 🎛️ **<a href="../../../docs/guide/ja.md#05-ゲーム内のオーバーレイと設定">05 ゲーム内のオーバーレイと設定</a>** — <a href="../../../docs/guide/ja.md#ゲーム中の画面音声モニタリング">ゲーム中の画面、音声、モニタリング</a>

</details>

[📊 記録済みのテストを選ぶ](Performance.md#テストの選択) · [🧮 <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub で計算する](#github-で計算する) · [🐞 リグレッションを報告](#以前のバージョンで動作していた機能に問題が生じた場合)

## 2 回のテスト結果を比較する

[バッテリー駆動時のテスト](Performance.md#radeon-でのキャンペーンテスト)で両ビルドの結果があるのは Mission_01 だけです。[AC 電源接続時の再テスト](Performance.md#ac-電源接続時の再テスト)はミッション 1 と 7 が対象です。同じ電源条件で同じミッションの結果を比較してください。[ミッション 7 の再現性テスト](Performance.md#ミッション-7-の測定結果の再現性)には別の基準値があります。

[エディションとパッチ](Editions.md)、シーン、カメラ位置、入力順序をそろえ、条件を 1 つだけ変えます。ビルドの比較ではグラフィック設定を、設定の比較ではビルドを固定してください。

| 質問 | テスト A | テスト B | 記録する項目 |
| --- | --- | --- | --- |
| オーバーレイを開くと負荷が増えますか？ | タイトル画面でパネルを閉じた状態 | 同じ画面で「トロフィー」を開いた状態 | 同じプロセスの CPU 使用率、GPU 使用率、常駐メモリ使用量 |
| 画面の切り替えはランチャーの負荷に影響しますか？ | ホーム画面を表示 | 一定の間隔でタブを切り替える | シェルとすべての <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 プロセス |
| ミッション中の動きが以前より滑らかでなくなりましたか？ | 以前のビルド | 新しいビルド | 平均 FPS、1% low、フレーム時間の p99 |
| 入力が反応しなくなりましたか？ | 正常に動作したビルド | 問題が疑われるビルド | プロフィール設定、機器、割り当てた操作、実際の結果 |

### 再度テストする

1. ビルドを切り替える前にプロフィールをバックアップします。進行状況が変わるおそれのあるテストでは、一時的なテスト用プロフィールを使います。バックアップは共有しないでください。
2. ビルド、タイトル ID、ゲームのバージョン、ドライバー、解像度、倍率、フレームレートの上限、VSync、電源モードを記録します。ウィンドウは表示したままにします。
3. シェーダーの準備が終わるまで待ちます。ウォームアップのために対象区間を 1 回プレイします。初回だけの問題を調べる場合は、最初の結果を別に記録してください。
4. 測定時間をそろえ、A、B、A、B の順に交互に測ります。[オーバーレイテスト](Performance.md#オーバーレイによる負荷)では開閉のたびに最初の 4 秒を除き、その後の約 12 秒間を測定します。
5. 各回の結果を残します。測定ごとのばらつきが比較対象間の差より大きい場合は、そのばらつきを説明し、全般的に高速化したなどの結論は避けてください。

## GitHub で計算する

書き込み権限があり Actions が有効な場合は、Actions → Compare two runs → Run workflow を開きます。ワークフローは既定のブランチに存在する必要があります。信頼できるブランチを選択してください。計算には入力した数値だけを使用し、ゲームは実行しません。

1. 1 組以上の測定値を入力します。各欄には A と B の値をこの順でスペースで区切って入力します。整数部は最大 8 桁、小数部は最大 4 桁です。単位や桁区切り記号は省きます。FPS と p99 は正の値、CPU と GPU は 0～100、メモリは 0 MiB 以上です。未測定の行は空欄のままにします。リポジトリにアクセスできる人には、ワークフローの入力やログが見える場合があります。共有する測定値だけを入力してください。
2. [タイトル画面の例](Performance.md#オーバーレイによる負荷)では、GPU 欄に <code>13.87 13.93</code>、常駐メモリ欄に <code>811.7 813.3</code> と入力します。
3. 完了した実行を開き、Summary を確認します。この例では表示値から +0.06 pp と +1.6 MiB の差が得られます。Issue やコメントが自動投稿されることはありません。
4. 自分のデータを使う場合は、概要で Draft a comparison または Draft a regression を選びます。<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub で結果欄に測定値が入力された編集可能なフォームが開きます。単位を確認し、ビルドの識別子と繰り返し回数を追加して、送信前に報告内容を見直してください。結果欄が空なら概要の表をコピーします。記入例を新しい測定結果として投稿しないでください。

書き込み権限がない場合は「[Performance comparison](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml)」または「[Regression after an update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)」を直接使います。[フォームを選択](../SUPPORT.md#報告フォームを選ぶ) · [手計算](#数値の読み方)。

## 数値の読み方

[ミッション 1](Performance.md#ミッション-1-のライティングテスト) の例。トレースをオフにした状態で、平均 FPS は 14.32 から 15.24 に上がりましたが、フレーム時間の p95 も 83.70 から 88.15 ms に増えました。平均 FPS が向上しても、一部のフレームでは待ち時間が長くなることがあります。

B から A を引きます。GPU 使用率が 13.87% から 13.93% に上がった場合の差は +0.06 ポイントです。フレーム時間の p99 が大きいほど、処理の遅いフレームでの待ち時間が長くなります。通常、1% low が高いほど動きは滑らかです。上限が 60 FPS の場合、平均が 60 付近でも両方の指標を比較してください。

CPU 使用率の基準は統一してください。論理コアを 1 つ使い切るプロセスの使用率は、コアごとに測るツールでは 100%、12 スレッドの PC 全体では約 8.33% です。比較には PC 全体に対する割合を入力します。未測定の項目は空欄にしてください。

## 以前のバージョンで動作していた機能に問題が生じた場合

以前は正常だった動作に問題が生じた場合をリグレッションと呼びます。実際に試した中で、最後に正常動作したビルドと最初に問題を確認したビルドを記録してください。間に未検証のバージョンがあれば明記します。ビルドが 1 つしかない場合は[不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)してください。

**例** — 入力がビルド A では機能し、ビルド D では反応しなくなりました。B と C を試していない場合は、最後に正常動作を確認したビルドを A、最初に問題を確認したビルドを D と報告し、原因は断定しないでください。ダウングレードや危険な手順の再実行は不要です。

[未解決のリグレッションを検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [報告された修正を検証する](Reports.md#報告された修正を検証する)

| 報告欄 | 記載内容 |
| --- | --- |
| 環境 | タイトル ID、パッチ、OS、CPU、GPU、RAM、ドライバー、電源モード |
| A と B | ビルド識別子、変更した 1 項目、間にある未検証のバージョン |
| 手順 | シーン、設定、操作、期待した動作と実際の動作 |
| 根拠 | 機能の不具合では、最初に気付いた変化を説明します。ベンチマークでは繰り返し回数、単位、測定時間、対象プロセスを記載します。 |

個人情報を含むパスやアカウント名を削除してください。ゲームのコンテンツ、ファームウェア、キー、セーブデータ、メモリダンプは決して添付しないでください。

[測定記録](Performance.md) · [テスト履歴](../CHANGELOG.md) · [サポート](../SUPPORT.md)

---

<sub>[↑ テストに戻る](README.md#テスト) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
