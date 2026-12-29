# 性能テストと回帰テスト

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Comparison.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Comparison.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Comparison.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Comparison.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Comparison.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Comparison.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Comparison.md) **[<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](Comparison.md)**

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#はじめに) › [ガイド一覧](README.md) › [📊 テスト](README.md#テスト)</sub>

[📊 記録されたテストを選ぶ](Performance.md#テストの選択) · [🧮 <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubで計算する](#githubで計算する) · [🐞 リグレッションを報告](#以前のバージョンで動作していた機能に問題が生じた場合)

## 2 回のテスト結果を比較する

[バッテリーテスト](Performance.md#radeon-でのキャンペーンテスト)では、Mission_01のみが両方のバージョンの実績があります。[プラグイン再テスト](Performance.md#ac-電源接続時の再テスト)カバーミッション1と7。同じ電源を使用して同じミッションの実行を比較します。[ミッション7の反復性テスト](Performance.md#ミッション-7-の測定結果の再現性)は、独自のベースラインを持っています。

同じ[版およびパッチ](Editions.md)、場面、カメラの位置および入力順序を使用して下さい。1つの変数を変更します。バージョン比較では、同じグラフィック設定を保持します。設定比較では、同じバージョンを維持します。

| 質問 | 実行 A | 実行 B | レコード |
| --- | --- | --- | --- |
| オーバーレイを開くとロードが加算されますか? | タイトル画面、パネルクローズ | 同じスクリーン、トロフィーは開きます | CPU、GPU、同じプロセスの常駐メモリ |
| ナビゲーションはランチャーに影響しますか? | ホーム, 可視 | 安定したペースでタブを切り替える | シェルとすべての<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2プロセス |
| ミッションがよりスムーズになりましたか? | イヤーライヤーバージョン | 新しいバージョン | 平均 FPS、1% 低く、p99 フレームの時間 |
| 入力が応答しなくなったか? | ワーキングバージョン | ススペクトバージョン | プロフィールの設定、装置、割り当てられた行為および観察された結果 |

### 再度テストする

1. バージョンを切り替える前にプロファイルをバックアップします。進行状況を変えることができるテストのために使い捨てプロファイルを使用してください。バックアップをプライベートに保ちます。
2. バージョン、タイトルID、ゲームバージョン、ドライバ、解像度、スケール、フレームキャップ、VSync、パワーモードを書き留めます。窓を目に見えるようにして下さい。
3. シェーダーの準備が終了することを可能にします。一度ルートを実行してウォームアップします。初回発行の場合、初回パスを別々に記録します。
4. A、B、A、B、等しいサンプリングの窓が付いている。[オーバーレイテスト](Performance.md#オーバーレイによる負荷)では、各トグルとサンプル約12秒後に最初の4秒をスキップします。
5. それぞれの結果を保持します。リピート間のスプレッドが明らかな変化を超えた場合は、バリエーションを記述します。一般的な速度の要求を避けて下さい。

## GitHubで計算する

書き込みアクセスとアクションを有効にすると、アクション → 2つの実行を比較 → ワークフローを実行します。デフォルトブランチにワークフローが存在しなければならない。信頼できるブランチを選択します。この計算は、供給された数値のみを使用します。ゲームを実行しません。

1. 1つ以上のペアを入力してください。各フィールドはA、スペース、Bを要します。最大8桁の小数点と最大4桁の小数点を使用できます。Omit単位および幾千の分離器。FPSおよびp99は肯定的でなければなりません。CPU そして、 GPU キャンセル 0 – 100 , メモリは、0 以上の MiB を受け入れます。未処理の行を空白のままにします。リポジトリアクセスを持つ人々は、ワークフローの入力とログが表示されることがあります。共有したい測定だけを入力してください。
2. タイトル画面の例では、GPUと<code>811.7 813.3</code>の<code>13.87 13.93</code>を常駐メモリに入力します。 · [タイトル画面例](Performance.md#オーバーレイによる負荷)
3. 完了した実行を開き、サマリーを読んでください。この例では、+0.06 pp と +1.6 MiB が表示されます。問題やコメントが自動的に投稿されることはありません。
4. あなた自身のデータで、比較をドラフトするか、まとめの回帰をドラフトするかを選択します。<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubは、結果フィールドの測定値で編集可能なフォームを開きます。単位を確認し、バージョン識別子と繰り返し数を追加し、送信前にレポートを見直します。フィールドが空の場合、要約からテーブルをコピーします。決して新しい観察としてサンプルを提出しません。

書き込みアクセスなし, 直接更新後にパフォーマンスの比較または回帰を使用してください. [フォームを選択](../SUPPORT.md#報告フォームを選ぶ)してください · [性能比較](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) · [アップデート後に発生した不具合](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [マニュアル計算](#数値の読み方)。

## 数値の読み方

[ミッション1](Performance.md#ミッション-1-のライティングテスト)からの例14.32から15.24までの平均FPSバラ、p95フレームの時間が83.70から88.15msに増加しました。平均1秒あたりのフレームは、いくつかのフレームの待ち時間が長くなります。

B から A を抽出します。13.87%のGPU読み込みは、+0.06パーセンテージポイントによる13.93%変更後です。p99フレームの時間が高ければ、テール付近のフレームが遅くなります。より低い1%はより滑らかな配達を示します。60 FPS のキャップで、平均値が 60 近くで滞在しても、両方のメトリックを比較します。

同じ CPU のデノミネーターを全体で使用して下さい。1つの完全な論理の中心の読書を使用してプロセス 100 パーコアツールと約% 8.33 の % の 12 -ねじ機械。比較のための機械全体の比率を入れて下さい。行方不明のメトリクスを空白にします。

## 以前のバージョンで動作していた機能に問題が生じた場合

回帰は、以前働いた行動であり、今失敗する行動です。実際にテストした最後の作業バージョンと、テストした初期の失敗バージョンを記録します。間にテストされていないバージョンがある場合、そう言ってください。1つのバージョンしかない場合は、バグを報告してください。 · [バグ報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)

**例** — バージョン A で入力が機能し、バージョン D で停止しました。BとCがテストされていない場合、Aを試した最後の動作バージョンとして報告し、Dは観察した初期の失敗です。原因を開いたままにします。リスクステップのダウングレードやリピートは必要ありません。

[オープン回帰を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [退会を提出する](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [報告された修正を検証する](Reports.md#報告された修正を検証する)

| レポートフィールド | 含まれるもの |
| --- | --- |
| 環境方針 | タイトル ID、パッチ、OS、CPU、GPU、RAM、運転者および力モード |
| AとB | 識別子、単一の変更および未テストのギャップを造ります |
| ステップステップ | シーン、設定、アクション、想定される実際の動作 |
| 根拠 | 機能的なバグについては、最初の目に見える変更を記述します。ベンチマークには、繰り返し、ユニット、サンプリング期間、プロセススコープが含まれます。 |

プライベートパスとアカウント名を削除します。ゲームコンテンツ、ファームウェア、キー、保存、またはメモリダンプを添付しないでください。

[記録された測定](Performance.md) · [テスト履歴](../CHANGELOG.md) · [サポート](../SUPPORT.md)

---

<sub>[↑ テストに戻る](README.md#テスト) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
