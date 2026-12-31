# パフォーマンスとリソース使用量

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Performance.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Performance.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Performance.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Performance.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Performance.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Performance.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Performance.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Performance.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#テスト">📊 テスト</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🖥️ **<a href="../../../docs/guide/ja.md#02-互換性とパフォーマンス">02 互換性とパフォーマンス</a>** — <a href="../../../docs/guide/ja.md#windows-のハードウェア"><picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows のハードウェア</a> · <a href="../../../docs/guide/ja.md#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a>
- 🎮 **<a href="../../../docs/guide/ja.md#04-pcゲームの設定">04 PCゲームの設定</a>** — <a href="../../../docs/guide/ja.md#画質設定の選び方">画質設定の選び方</a> · <a href="../../../docs/guide/ja.md#計測値の確認と読み方">計測値の確認と読み方</a>

</details>

## テストの選択

| テスト | 分かること | 対象範囲 |
| --- | --- | --- |
| 🪟 [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 版ランチャー](#ランチャーのリソース使用量) | ランチャー更新前後の CPU 使用率とプライベートメモリ | ホーム画面、「情報」、ウィンドウ最小化時 |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon、バッテリー駆動](#radeon-でのキャンペーンテスト) | ミッション開始時のフレーム時間 | 10 ミッション、基準値は 1 ミッション分 |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon、AC 電源接続時](#ac-電源接続時の再テスト) | 計測ごとのばらつき | ミッション 1 と 7 |
| 🔁 [再現性](#ミッション-7-の測定結果の再現性) | メモリ使用量の減少が再計測でも続いたか | ミッション 7 で 3 回計測 |
| 💡 [ライティングの比較](#ミッション-1-のライティングテスト) | 描画処理の変更後の平均フレーム時間と遅いフレームの処理時間 | ミッション 1 で 2 組の比較 |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#作戦-1) | 2 種類のプリセットでのフレームレート | 過去の作戦 1 のテスト |

*[まず、お使いの機器に近い構成を探してください。GPU、電源モード、ビルドが異なる結果は直接比較できません](Installation.md#お使いの-pc-とテスト環境を比較する)。*

<sub>[2 回のテスト結果を比較する](Comparison.md) · [オーバーレイ](#オーバーレイによる負荷) · [ランチャー](#ランチャーの性能測定) · [ストレージ](#ローカルストレージ)</sub>

**ランチャーのメモリ使用量は？** ランチャーの表示中と最小化時で [CPU 使用率とプライベートメモリ](#ランチャーのリソース使用量)を比較します。ゲームには別途メモリが必要です。以前のテストではプレイ中にブラウザープロセスが終了し、残ったシェルの常駐メモリはゲームと補助プロセスを除いて 24.8–25.9 MiB でした。[以前のプレイ中の計測結果を参照](#プレイを選んだ後も動作するもの)してください。

**新しいビルドでゲームの動作が変わりましたか？** [同じ場面を 2 回比較](Comparison.md)し、最後に正常に動作したビルドを記録してください。遅いフレームが 1 つでもあれば調査の価値はありますが、それだけで以前より性能が落ちたとは判断できません。

## Radeon でのキャンペーンテスト

2026年12月15日 · PCSB00232 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ノート PC、バッテリー駆動 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · 内蔵 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphics · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

2,400 フレームの平均は **15.24 FPS** · 1 フレームあたり **65.61 ms** · 目標の 16.67 ms 以内に収まったのは **6 フレーム**です。

更新後のビルドでは、計測した全ミッションで平均が 60 FPS を下回りました。計測範囲は 10 ミッションそれぞれの冒頭だけです。最後までクリアできるかは分かりません。[以前の作戦 1 のテスト](#作戦-1)とは GPU と計測区間が異なります。

![フレーム時間の平均値と 99 パーセンタイル値。フレーム間隔の平均値は 56.7～80.6 ms です。](Campaign.svg)

[全 11 件のサンプルを見る](Campaign.csv) · [自分のテスト結果を比較](Comparison.md#2-回のテスト結果を比較する)

<strong>グラフの見方。</strong>各点はフレーム間隔の平均値を示します。白い印は p99、つまりサンプルの 99% がその値以下に収まったフレーム時間です。レベル ID は記録した順に並んでいます。線が長いほど、遅いフレームと平均値の差が大きくなります。

<details>
<summary>特定のミッションを探す、または 2 つのビルドを比較する</summary>

<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub で CSV を開き、<code>Mission_01</code> で絞り込みます。計測結果を共有するには行番号を選んでください。基準値を除外するには 「<code>更新後</code>」 で絞り込みます。

このバッテリー駆動時のテストで基準値があるのは最初のミッションだけです。平均は 12.391 から 12.411 FPS に、p99 は 116.735 から 118.321 ms に上昇しました。各ビルド 1 回ずつの計測で負荷も若干異なるため、高速化したとも低速化したとも判断できません。

</details>

<details>
<summary>テスト条件と計測の限界</summary>

- 実行ファイルの <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 の先頭は、基準ビルドが <code>2e8afce3</code>、更新後が <code>acc91ec3</code> です。どちらも専用の独立したプロフィールで直接起動し、音声をミュートしてムービーをスキップし、ネットワーク通信を無効にしました。
- どちらも表示方式は FIFO、描画倍率は 2×、<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA はレベル 2、異方性フィルタリングは 16× です。<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR とフレーム生成はオフにしました。
- 各項目の計測範囲はフレーム 2201–2440 です。最初のルートでは後にリトライ画面が表示されますが、計測区間はその前で終わっています。新しく生成されたゲームのフレームを 1 回ずつ数え、総フレーム数を合計経過時間で割って全体の FPS を求めます。
- CSV には目標時間内に収まったフレーム数、GPU の 3D 使用率、プロセスの常駐メモリ（MiB）が含まれます。GPU 使用率だけでは特定の効果の処理負荷は分かりません。

</details>

## AC 電源接続時の再テスト

2026年12月15日 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · 内蔵 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · AC 電源 · 描画倍率 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA レベル 2 · 1920 × 1080 のウィンドウで毎回 240 フレームを計測しました。同じ行の中で比較してください。[バッテリー駆動時の計測](#radeon-でのキャンペーンテスト)には別の基準値を使っています。

| ミッション | 基準ビルドの FPS | 更新後の FPS | 再計測時の FPS | 全 3 回で 16.67 ms 以内に収まったフレーム数 |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11.98 | 11.84 | 14.93 | 720 中 0 |
| 7 | 14.55 | 17.12 | 17.61 | 720 中 3 |

**ミッション 7** では、更新後の 2 回の計測でいずれも高速化しました。ミッション 1 では戦闘の展開とカメラの動きに違いがありました。更新後の初回計測ではフレーム時間の p95 が悪化しました（118.38 ms、基準は 100.25 ms）。どちらのルートでも 60 FPS を維持できませんでした。短時間のテストのため、キャンペーン全体の性能やバッテリー駆動時間は予測できません。

[自分のテスト結果を比較](Comparison.md#2-回のテスト結果を比較する) · [リグレッションを報告](Reports.md#以前は動作していましたか)

### ミッション 7 の測定結果の再現性

2026年12月15日 · 別途実施した AC 電源接続時のテスト · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · 内蔵 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

各回ともミッション 7 の冒頭で、スクリプトによる入力と準備済みのシェーダーキャッシュを使い、連続する 240 フレームを計測しました。ここでは別の基準値を使用しています。先ほどのミッション別の計測と混ぜず、下の 3 列の間で比較してください。

| 指標 | 変更前 | 最終ビルド | 同じビルドで再計測 |
| --- | ---: | ---: | ---: |
| 🎞️ 平均 FPS | 15.35 | 15.55 | 15.51 |
| 平均フレーム時間 | 65.16 ms | 64.31 ms | 64.48 ms |
| フレーム時間の 99 パーセンタイル値 | 71.94 ms | 67.92 ms | 67.42 ms |
| GPU の 3D 使用率 | 99.25% | 99.04% | 98.93% |
| プロセスのワーキングセット | 2,707 MiB | 2,559 MiB | 2,716 MiB |

**何が変わりましたか？** 最終ビルドの 2 回分を合わせた平均は 15.53 FPS でした。どちらも 60 FPS に必要な 1 フレームあたり 16.67 ms の目標を達成できませんでした。初回のメモリ使用量の減少は再計測で再現しませんでした。再計測では最後のカメラの角度も異なり、この結果から全般的に高速化したとは言えません。

[バージョン間の比較方法](Comparison.md#2-回のテスト結果を比較する) · [バッテリー駆動時のテスト結果グラフ](#radeon-でのキャンペーンテスト)

## ミッション 1 のライティングテスト

**2026年12月15日 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · 内蔵 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · 描画倍率 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA レベル 2

最初のミッションの冒頭で毎回 240 フレームを計測しました。グラフィック設定と入力手順は同じです。描画呼び出しの回数は若干異なりました。2 組目は順番を逆にして更新後のビルドから計測しました。

| GPU フェンスのトレース | 平均 FPS | 平均フレーム時間 | フレーム時間の p95 | フレーム時間の p99 |
| --- | ---: | ---: | ---: | ---: |
| オン | 13.69 → 15.19 | 73.07 → 65.85 ms | 95.61 → 75.58 ms | 108.80 → 93.44 ms |
| オフ | 14.32 → 15.24 | 69.85 → 65.60 ms | 83.70 → 88.15 ms | 104.59 → 98.40 ms |

<strong>各行は基準ビルドから更新後のビルドの順に読みます。</strong>フレーム時間は短いほど良好です。平均値は 2 組とも改善しましたが、トレースをオフにすると 95 パーセンタイル値は 4.45 ms 増えました。更新後の 2 回の計測では、60 FPS の目標時間である 16.67 ms 以内に収まったフレームは 1 つもありませんでした。

<sub>トレースを無効にしたときの 15.24 FPS と、[バッテリー駆動での 10 ミッションの平均値](#radeon-でのキャンペーンテスト)は、丸めると同じ値になります。両者は別々のテストの結果です。</sub>

## 作戦 1

2026 年 12 月 6 日に実施した過去の <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows テストです。ビルドは 40124763、描画倍率は 2×、表示方式は FIFO、目標は 60 FPS でした。18 通りの設定の組み合わせで計 42 回テストし、毎回フレーム 2201–2800、合計 25,200 フレームを計測しました。以下では両端の 2 条件を比較します。記録上のテスト用ノート PC は <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS、<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU（VRAM 8 GB）、メモリ 16 GB、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro の構成です。

🔎 **[8 GB RAM](ROADMAP.md#4-メモリ-8-gb-の-pc-で性能を測定する)** · システムメモリ 8 GB での計測結果はありません。

2 列目は設定ごとの計測回数です。3 列目以降は、同じ設定で計測した各指標の中央値です。1% low は遅いフレームの傾向を示します。各回の p99 はサンプルの 99% がその値以下に収まったフレーム時間です。RSS はプロセスの常駐メモリを示します。システム全体の CPU 使用率には他のプロセスも含まれます。ここでの数値はゲーム内のシーンを計測したもので、ランチャー単体の数値とは異なります。

| シーンの設定 | 計測回数 | FPS | 1% low (FPS) | p99（ms） | システム全体の CPU 使用率 | GPU 3D | RSS MiB | 専用 GPU メモリ（MiB） |
|:---|---:|---:|---:|---:|---:|---:|---:|---:|
| 最高 | 5 | 60.00 | 52.38 | 17.90 | 10.38% | 36.62% | 921.16 | 794.18 |
| 最低 | 3 | 59.90 | 40.48 | 19.20 | 10.06% | 33.48% | 937.67 | 822.61 |

最高設定での 5 回の計測結果は 57.41 から 60.00 FPS で、1% low の最低値は 16.02 FPS でした。2 つのプリセットではサンプル数が異なり、どちらもフレームレートの上限を設定していました。高画質のほうが高速だとは判断できません。

## オーバーレイによる負荷

### タイトル画面での反復テスト

2026年12月15日 · PCSB00232 1.02 · 更新後の <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ビルド · 960 × 544 · FIFO · 音声はミュート · AC 電源に接続した <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS 搭載ノート PC で、タイトル画面とトロフィーパネルを交互に 2 回ずつ表示しました。各状態の値は約 12 秒間の計測 2 回の平均です。切り替え直後の 4 秒間は計測から除外しました。

| ゲームとコンソールの補助プロセス | CPU | GPU | ワーキングセット | プライベートコミット量 |
| --- | --- | --- | --- | --- |
| オーバーレイを閉じた状態 | 2.89% | 13.87% | 811.7 MiB | 1306.9 MiB |
| 「トロフィー」を開いた状態 | 3.05% | 13.93% | 813.3 MiB | 1308.2 MiB |

ここでの CPU 使用率は PC 全体の処理能力に対する割合です。丸めた表示値で計算すると、パネルを開いたときの増加量は CPU 使用率が 0.16 ポイント、GPU 使用率が 0.06 ポイント、常駐メモリが 1.6 MiB でした。丸める前の計測値ではそれぞれ 0.15 ポイント、0.06 ポイント、1.5 MiB です。静止したメニューでのテストのため、ミッション中の FPS やバッテリー駆動時間は予測できません。

### 以前の単発テスト

2026年12月15日 · 960×544、音声をミュートした状態で変更前後を 1 回ずつ比較しました。各状態を 5 秒間計測しました。パネルを開いたときは同じタイトル画面にトロフィーを表示しました。CPU 使用率は論理コア 1 つを 100% としてゲームプロセス全体を計測しました。先ほどのシーン別の計測ではシステム全体の CPU 使用率を使っています。

| 状態 | 変更前の CPU 使用率 | 変更後の CPU 使用率 | 変更前の RSS（MiB） | 変更後の RSS（MiB） |
| --- | --- | --- | --- | --- |
| 閉じた状態 | 29.1% | 35.6% | 822.2 | 814.5 |
| 開いた状態 | 46.9% | 34.4% | 862.0 | 817.7 |
| 再び閉じた状態 | 35.0% | 27.5% | 853.4 | 817.7 |

パネルを開いた状態では 2 回目の常駐メモリ使用量が減少しました。閉じた状態の CPU 使用率は最初の計測では上がり、最後の計測では下がりました。この短い 1 組の比較からは、通常時の CPU 負荷の軽減、フレームレートの変化、バッテリー駆動時間の改善を判断できません。

## ランチャーの性能測定

### ランチャーのリソース使用量

2026年12月29日 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 の内部テスト版を使い、AC 電源に接続した同じノート PC で更新前後のランチャーを短時間比較しました。<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 は内蔵 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon GPU と <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11 を使用しました。両ビルドとも表示領域は 785 × 569 <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS ピクセル、倍率は 140% でした。各値は 4 回の計測の中央値で、更新前 → 更新後の順に示します。

| ランチャーの状態 | CPU 使用率（論理プロセッサ 1 つに対する %） | プライベートコミット量（MiB） |
| --- | --- | --- |
| ホーム、音楽を再生中 | 42.22% → 15.61% | 291.5 → 285.3 |
| ホーム、音楽をミュート | 16.47% → 9.60% | 283.5 → 282.3 |
| 「情報」、2–10 秒 | 7.12% → 3.80% | 371.9 → 390.4 |
| 「情報」、12–20 秒 | 2.73% → 4.39% | 318.2 → 328.9 |
| リクエストの応答が遅れた後に最小化 | 1.64% → 0.31% | 294.9 → 261.2 |
| ホーム、音楽の再生を再開 | 41.67% → 16.62% | 332.0 → 344.9 |
| 「情報」を再度表示 | 1.48% → 1.48% | 340.7 → 314.1 |
| ホーム、再びミュート | 18.34% → 9.21% | 321.8 → 311.0 |

ホーム画面では 4 回中 4 回の比較で CPU 使用率の中央値が低下しました。プライベートコミット量の中央値は計測した 8 状態中 3 状態で増加しました。これらの件数は表の丸めた中央値に基づきます。「情報」を最初に開いたときと同じセッションで再び開いたときの両方を計測しています。

別のテストでは、メニューのプレイヤーをミュートしてから約 15.0 秒後にオーディオコンテキストが閉じました。再生位置は進み続け、ミュートを解除すると想定に近い位置から再生が再開されました。オーディオコンテキストを閉じても、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のメモリ使用量がすぐ減るとは限りません。処理中のリクエストが原因でブラウザーを一時停止できなかった場合は、ランチャーが再試行します。最初の最小化と復元の際にランチャーが <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 の一時停止を記録したのは、変更前は 4 回中 0 回、変更後は 4 回中 4 回でした。

<details>
<summary>計測値の範囲とテスト方法</summary>

| ランチャーの状態 | 指標 | 更新前の範囲 | 更新後の範囲 |
| --- | --- | --- | --- |
| ホーム、音楽を再生中 | CPU (%) | 35.73–43.33 | 14.98–16.69 |
| ホーム、音楽を再生中 | プライベートコミット量（MiB） | 290.4–292.3 | 283.9–286.4 |
| ホーム、音楽をミュート | CPU (%) | 14.83–17.64 | 9.05–10.45 |
| ホーム、音楽をミュート | プライベートコミット量（MiB） | 281.9–285.8 | 277.7–284.4 |
| 「情報」、2–10 秒 | CPU (%) | 5.07–8.58 | 2.73–5.46 |
| 「情報」、2–10 秒 | プライベートコミット量（MiB） | 309.8–427.4 | 356.9–423.5 |
| 「情報」、12–20 秒 | CPU (%) | 1.76–9.17 | 1.76–8.39 |
| 「情報」、12–20 秒 | プライベートコミット量（MiB） | 298.9–342.7 | 301.1–329.6 |
| リクエストの応答が遅れた後に最小化 | CPU (%) | 0.78–2.50 | 0.16–0.78 |
| リクエストの応答が遅れた後に最小化 | プライベートコミット量（MiB） | 290.1–297.2 | 253.0–269.5 |
| ホーム、音楽の再生を再開 | CPU (%) | 38.39–43.54 | 15.14–20.12 |
| ホーム、音楽の再生を再開 | プライベートコミット量（MiB） | 307.4–380.4 | 302.7–394.9 |
| 「情報」を再度表示 | CPU (%) | 1.09–4.53 | 0.78–3.28 |
| 「情報」を再度表示 | プライベートコミット量（MiB） | 326.8–391.4 | 312.9–316.9 |
| ホーム、再びミュート | CPU (%) | 15.29–20.76 | 7.34–10.14 |
| ホーム、再びミュート | プライベートコミット量（MiB） | 313.6–331.4 | 307.5–316.4 |

4 組の比較テストを行い、各ビルドを 2 回ずつ先に実行しました。毎回新しいローカルプロフィールを使用し、ホーム画面の各状態とウィンドウを最小化した状態をそれぞれ 10 秒間測定しました。「情報」を初めて開いたときは、表示後 2～10 秒と 12～20 秒の 2 回、各 8 秒間測定しました。最初のミュート時の測定は、プレーヤーの音を消してから 17 秒後に開始しました。最小化後の再試行をテストするため、スクリプトで 5.1 秒後に模擬応答を返すよう設定しました。ウィンドウを復元した後、模擬リクエストが 9 秒未満で完了したことを確認しました。最小化から 9 秒後に 10 秒間の測定を開始しました。

2 回目の最小化と復元の後、スクリプトでホーム画面での音楽再生中、「情報」の閲覧中、音楽をミュートしてホーム画面に戻った状態をそれぞれさらに 10 秒ずつ計測しました。いずれもセッション開始から 95 秒以上経過してからの計測です。最後の計測はミュートから 18 秒後に開始しました。

ホーム画面の初回計測は 16 秒のウォームアップ後に始めました。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のジョブ統計では、起動コマンドとその子孫プロセスを対象とし、計測の合間に起動・終了した短命なプロセスも含めました。テスト用プロセス自体の CPU 時間は差し引きました。プライベートコミット量は、起動コマンドの子プロセスとその子孫のプライベートバイト数を毎秒合計しました。コマンドのラッパーとテスト用プロセスは除外しました。各回の中央値を求め、さらに 4 回分の中央値を取りました。プライベートコミット量は常駐メモリとは異なります。この計測では短命なプロセスや瞬間的なピークを見逃すことがあります。丸めた CPU 使用率が 0.00% でも、短時間の処理があった可能性はあります。音声出力は常にミュートしました。プレイヤーをミュートした 2 回も含め、ホーム画面での各計測の前後にプレイヤーの状態と曲の再生位置を確認しました。

ポインター入力の影響を避けるため、ビルドごとに別の検証済みコピーを用意し、非アクティブな <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows デスクトップで実行しました。アクティブなデスクトップ上のウィンドウではリソース使用量が異なる可能性があります。バックグラウンド処理や電源の状態も計測に影響するため、特に値の範囲が重なる場合は注意が必要です。これらの結果からゲームのフレームレート、システム全体の CPU 使用率、バッテリー駆動時間は予測できません。

</details>


<details>
<summary>ページを切り替えた後のランチャーのメモリ使用量は？</summary>

別の負荷テストでは各ビルドを 2 回ずつ起動し、ランチャーのすべての言語でそれぞれ 9 ページを開きました。「情報」で全 113 項目を展開してからホーム画面に戻りました。両ビルドとも同じ PC でアニメーションを減らす設定を使いました。ガベージコレクションは強制実行していません。

| 計測時点 | 更新前のランチャー（MiB） | 更新後のランチャー（MiB） |
| --- | ---: | ---: |
| ページを 72 回開いた後 | 1,050.5–1,051.0 | 1,076.2–1,098.5 |
| ホーム画面に戻って 30 秒後 | 539.1–551.9 | 548.8–556.6 |
| さらに 30 秒間最小化した後 | 422.8–431.1 | 402.7–410.9 |
| ウィンドウを復元して 10 秒後 | 468.1–477.0 | 475.6–481.8 |

各範囲は、<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 を含むランチャーの各プロセスのプライベートコミット量を合計し、2 回計測した結果です。プライベートコミット量は物理メモリ（RAM）使用量ともビデオメモリ使用量とも異なります。両ビルドともホーム画面に戻るとメモリを解放しました。更新後はページ移動直後の使用量が多く、最小化中は少なくなりました。短時間の確認ではピーク時の使用量は分からず、メモリリークの可能性も否定できません。

</details>

### 「プレイ」を選んだ後も動作するもの

以前の <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ビルドで常駐メモリを計測しました。ランチャーの表示中はブラウザープロセスを含め、ゲームのプレイ中は残ったシェルを対象にしました。

| 状態 | 計測対象のプロセス | 常駐メモリ | CPU | GPU |
| --- | --- | --- | --- | --- |
| ホーム画面を表示中 | シェルと 6 個の <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 プロセス | 388.5 MiB | 0.36% | 0.07% |
| アニメーション付きのタブ切り替え | 同じ 7 個のプロセス | 486.0 MiB | 2.54% | 3.56% |
| ページ移動後に最小化 | 同じ 7 個のプロセス | 206.5 MiB | 0.03% | 0.00% |
| プレイ中 | シェルのみ、12 サンプル | 24.8–25.9 MiB | — | — |
| オフライン練習 | シェルのみ、11 サンプル | 16.4–17.6 MiB | — | — |

最初の 3 行はそれぞれ 1 区間ずつの計測です。ページ移動のテストでは「サウンド」「トロフィー」「操作」「画面」を切り替えました。別の起動テストではゲームの開始時にブラウザープロセスが終了しました。最後の 2 行にゲームと補助プロセスは含まれません。ダッシュは記録がないことを示します。ワーキングセットを合計すると共有ページを重複して数える場合があります。この数値から最低限必要な RAM 容量は判断できません。

### ヘルプの内容

以前のビルドではヘルプ画像 4 枚を必要なときに読み込むよう変更し、ランチャーの初期ドキュメントを 4,107,148 バイトから 3,489,252 バイトに縮小しました。同じ言語設定で <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 を個別に 7 回測定したところ、ヘルプの構築時間の中央値は 25.5 ms から 10.6 ms に短縮されました。画面の描画時間は含まず、ランチャー全体の起動時間を測ったものではありません。ライセンス全文の検索は引き続き利用できます。

別のビルドでは未使用のデモフレームを削除し、初期ドキュメントを 3,235,749 バイトに縮小しました。12 月 29 日のプレビュー版は 3,872,216 バイトで、拡充したガイド、翻訳の更新、開発者プロフィール、支援者一覧を含みます。これらの変更は以前の計測には含まれていません。

## ローカルストレージ

**インポートを予定していますか？** [まず一時ファイル用の空き容量を確認](Installation.md#アーカイブの展開に必要な空き容量を確認する)してください。以下は既存のライブラリで計測した値です。

12 月 15 日に開発用ライブラリの 1 つで計測したファイルの論理サイズ（MiB）です。作業データを含む行や、内容が重複する行があります。PCSB00232 の作業フォルダーが大きいのはこのライブラリ特有の事情です。ダウンロードサイズや必要なディスク容量の下限を示すものではありません。

| エディション | 本編 | 更新データ | 更新データを適用して準備済み |
|---|---|---|---|
| PCSB00213 | 2286.6 | 425.1 | 2425.8 |
| PCSB00232 | 3629.1 | 363.4 | 6410.3 |
| PCSE00097 | 2239.6 | 380.2 | 2378.6 |
| PCSG00135 | 2201.8 | 345.8 | 2341.5 |

12 月 29 日の内部プレビュー版には 1,141 個のファイルがあり、論理サイズの合計は約 2.28 GiB です。ゲーム用ランタイム 6 個と、主に必要に応じて読み込むランチャーの Web リソース約 1.42 GiB を含みます。元のゲームデータと <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita システムソフトウェアは別途用意してください。この合計はプレビュー版のフォルダーのみを対象としています。内部版のランチャーにはプロフィールの読み込みとゲームの準備に使うフォルダー外の補助ファイルも必要です。元のアーカイブ、一時展開、ファームウェア、シェーダーキャッシュ、バックアップのための空き容量も確保してください。ハードリンクを使うとディスク上の使用量が減る場合があります。

## ネットワーク接続とテストの再現性

準備済みのゲームは <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified 専用サーバーがなくてもお使いの PC でローカルプレイできます。ランチャーは <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony からシステムソフトウェアを、<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist から[支援者一覧](TECHNOLOGY.md#ローカルデータとネットワークアクセス)を取得できます。このビルドでは更新用リポジトリが設定されていません。外部ガイドはブラウザーで開きます。[マルチプレイは 2027 年に提供開始予定です。](ROADMAP.md#マルチプレイ)サーバーのリソース使用量の計測結果はありません。

タイトル ID、更新データ、ビルド、ドライバー、解像度、フレームレートの上限、垂直同期（VSync）、電源モードを記録します。シェーダーを準備し、同じ区間を 2 回プレイしてください。1 フレームに使える時間は 30 FPS で 33.3 ms、60 FPS で約 16.7 ms です。比較のたびに変更する設定は 1 つに絞ります。コミュニティガイドの報告フォームを使ってください。

---

[はじめに](../README.md#はじめに) · [グラフィック設定の比較](PLAYER.md#グラフィックとパフォーマンス) · [計測結果を共有する](Community.md)

---

<sub>[↑ テストに戻る](README.md#テスト) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
