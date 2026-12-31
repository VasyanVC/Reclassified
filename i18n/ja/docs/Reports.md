# 問題を報告する

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Reports.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Reports.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Reports.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Reports.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Reports.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Reports.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Reports.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Reports.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#トラブルシューティング">🛟 トラブルシューティング</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🚀 **<a href="../../../docs/guide/ja.md#01-概要と使い方">01 概要と使い方</a>** — <a href="../../../docs/guide/ja.md#不具合の調査と報告">不具合の調査と報告</a>
- 🎮 **<a href="../../../docs/guide/ja.md#04-pcゲームの設定">04 PCゲームの設定</a>** — <a href="../../../docs/guide/ja.md#計測値の確認と読み方">計測値の確認と読み方</a>
- ⚙️ **<a href="../../../docs/guide/ja.md#08-技術とデータ">08 技術とデータ</a>** — <a href="../../../docs/guide/ja.md#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a>
- ⚖️ **<a href="../../../docs/guide/ja.md#09-権利と条件">09 権利と条件</a>** — <a href="../../../docs/guide/ja.md#報告動画追加コンテンツ">報告、動画、追加コンテンツ</a>

</details>

<strong>一度しか起きていない不具合でも、報告する価値があります。</strong>進行状況が見つからない場合は、セーブデータを上書きしたり、バックアップをインポートしたり、プロフィールをリセットしたりする前に中断してください。可能なら自分専用のコピーを別に保管します。再現のためにデータを失う危険を冒さないでください。

[不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [報告フォームを選ぶ](../SUPPORT.md#報告フォームを選ぶ) · [セキュリティ上の問題を非公開で報告する方法](../SECURITY.md)

[既知の制限を確認](Feedback.md#既知の制限と未検証の項目) · [誤ったテキストを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) · [変更を提案](Feedback.md#改善を提案)

[既存のセーブデータを保護](Profiles.md#進行状況が見つからない場合) · [質問する](Community.md#投稿先を選ぶ)

[報告された修正を検証する](#報告された修正を検証する) · [追加コメントをコピーする](#追加コメントをコピーする)

## 既存の報告を探す

特徴的な症状や、問題が起きたメニューの名前で検索します。[エディション別のチェックリスト](Setup.md#手持ちのエディションを選ぶ)で「このバージョン」を選ぶと、タイトル ID と更新データのバージョンを組み合わせて検索できます。タイトル ID だけで検索するには「すべてのバージョン」を選びます。どちらもクローズ済みの Issue を含み、ラベルがなくても検索できます。

<details><summary>分野別に報告を見る</summary>

分野を選ぶと、最近更新された Issue から順に表示されます。絞り込みにはラベルを使います。古い報告を探す場合やリポジトリにラベルがない場合は、全 Issue を対象に症状で検索してください。

| 項目 | 開いた状態 | 閉じた状態 |
| --- | --- | --- |
| セットアップと起動 | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Asetup+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Asetup+sort%3Aupdated-desc) |
| グラフィックと HUD | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Agraphics+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Agraphics+sort%3Aupdated-desc) |
| 操作 | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Ainput+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Ainput+sort%3Aupdated-desc) |
| セーブデータとプロフィール | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aprogress+sort%3Aupdated-desc) |
| 音声とムービー | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aaudio-video+sort%3Aupdated-desc) |
| 言語とテキスト | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Alanguage+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Alanguage+sort%3Aupdated-desc) |
| リグレッション | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aregression+sort%3Aupdated-desc) |
| 性能比較 | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aperformance+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aperformance+sort%3Aupdated-desc) |
| 互換性テスト | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Acompatibility+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Acompatibility+sort%3Aupdated-desc) |

</details>

| 探すもの | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues |
| --- | --- |
| クローズ済みを含むすべての報告 | [すべての報告を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) |
| 不具合のラベルが付いた報告 | [未解決の不具合報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [クローズ済みの不具合報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Abug) |
| エディション別 | [PCSB00232](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00232) · [PCSE00097](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSE00097) · [PCSB00213](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00213) · [PCSG00135](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSG00135) |
| タイトル別のリグレッション | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+regression+in%3Atitle+sort%3Aupdated-desc) · [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+regression+in%3Atitle+sort%3Aupdated-desc) · [バージョン間の比較方法](Comparison.md#以前のバージョンで動作していた機能に問題が生じた場合) |
| 自分が作成した Issue | [自分の報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me)（サインイン時） |

- <strong>同じ問題が未解決の場合。</strong>ビルド、エディション、スレッドにまだない情報を 1 つコメントに追加します。更新通知を受け取るには「Subscribe」を選びます。
- <strong>クローズ済みの場合。</strong>終了時のコメントを読んでください。重複、対応方針の決定、修正などの理由でクローズされることがあります。後のビルドで再発した場合は[リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)し、以前の Issue を参照してください。
- <strong>該当する報告がない場合。</strong>問題ごとに 1 件の Issue を作成します。クラッシュとそれとは別の音声の不具合は、別々に報告してください。

<sub>不具合の報告ではなくビルドのテストをしていますか？ [テスト段階別に結果を検索](Community.md#どのテスト段階を選べばよいですか)したり、[確認したことを共有](Community.md#互換性テストの結果を共有する)したりできます。</sub>

## 以前は動作していましたか？

- **テストしたビルドが 1 つだけ** → [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)します。発生が 1 回だけでも構いません。
- **以前のビルドでは動作した** → [リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)します。試した中で最後に動作したビルドと最初に失敗したビルドを記載してください。ベンチマークは不要です。
- **変更したのは設定だけ** → 比較できる条件で計測した場合は[結果を比較](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml)してください。好みの設定について話し合うには「[Show and tell](Community.md#投稿先を選ぶ)」を使います。

症状ごとに 1 件の Issue を作成してください。更新と同時にドライバーや設定も変えた場合は、両方を記載します。報告を完成させるためだけにセーブデータを危険にさらしたり、古いビルドを再インストールしたりしないでください。

<details><summary>📆 途中に未検証のビルドがあるリグレッションの例</summary>

| ビルド | 確認した症状 |
| --- | --- |
| A | HUD プリセットが正常に読み込まれた。 |
| B | 未検証。 |
| C | 同じプリセットを読み込むと要素が 1 つ欠けていた。 |

テストした中で最後に正常動作したビルドに A、最初に失敗したビルドに C を記入します。変化が起きたのは B か C です。日付しか分からなければ日付を記載してください。保存済みのプリセットは公開しないでください。

</details>

**オフラインで下書きしますか？** [エディションとバージョン](Setup.md#手持ちのエディションを選ぶ)を選び、「このバージョンの不具合報告をコピー」を展開して、内容を自分専用のメモにコピーします。接続が戻ったら、送信前に症状を検索してください。Actions の利用権限は不要です。

## 報告に含める情報

**設定を変更しましたか？** [設定一覧](Settings.csv)で項目名を確認し、プロフィールに保存されている値を報告してください。例えば「描画倍率は 2×、垂直同期（VSync）はオンでした」と記載します。初期値が分からない場合は「Unknown」を選びます。プロフィールは変更しないでください。

**パフォーマンスの問題**では、[テスト条件を特定](Performance.md#テストの選択)し、GPU、電源、シーン、計測時間を記載します。一度しか起きていない場合は、確認した現象を説明してください。ベンチマークは任意です。

| 症状 | 特に役立つ情報 |
| --- | --- |
| [コントローラーまたはキーボード](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | [入力の確認](../SUPPORT.md#コントローラーの確認)。接続方法、使用中のキー割り当て変更ツール、入力が機能する場所を記載します。 |
| クラッシュまたはフリーズ | 最後に表示された画面、最後の操作、音声や入力が続いたかどうか |
| ミッションが進まない | ミッション、目標、チェックポイント、最初に発生しなかったイベント |
| セーブデータやトロフィーが見つからない | 選択中のローカルプレイヤーが変わったか、どの記録が見つからないか、フィルターが有効かを記載します。プレイヤー名は載せないでください。 |
| [進行状況が見つからない場合](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | [プレイヤーとフィルターを確認](Profiles.md#進行状況が見つからない場合)します。セーブデータは添付せず、最後に表示された記録を説明してください。 |
| [セリフが聞こえない](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | プレイ中かムービー中か、問題が起きる言語、音楽や効果音が引き続き聞こえるかどうか |
| オーバーレイの設定が元に戻る | どの設定をどこで変更したか、再起動後も変更が残ったか |

**報告例** · 以下は架空の問題を使った例です。

> **[Bug] ポーズメニューから戻ると音声が止まる**
>
> ミッション中に一時停止し、「サウンド」を開いてスライダーを変えずに再開しました。セリフと音楽が一緒に再開すると予想しましたが、音楽だけが再開し、セリフは聞こえないままでした。発生は 1 回で、再現は試していません。

フォームにお使いのビルド、タイトル ID、ゲームのバージョンを記入してください。ランチャーが開かない場合は「Unknown」を使います。ゲームの内容、ファームウェア、キー、セーブデータ、メモリダンプ、アカウント情報、未編集のログは絶対に共有しないでください。

## 報告された修正を検証する

[プルリクエストが関連付けられた未解決の不具合報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug+linked%3Apr+sort%3Aupdated-desc)では、提案中の変更を確認できます。再テストする前に、プルリクエストがマージされたか、どのビルドに含まれるかを確認してください。

[完了としてクローズされた報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+reason%3Acompleted+label%3Abug+sort%3Aupdated-desc)から調べます。終了時のコメントを読み、どのビルドに変更が含まれているか確認してください。Issue がクローズされただけでは、お使いのビルドに修正が含まれているかは分かりません。

1. タイトル ID、ゲームのバージョン、シーン、関連設定をそろえ、避けられない違いを記録します。
2. 必要に応じて別のプロフィールを使います。進行状況を上書きしたり個人情報が漏れたりするおそれのある手順は省いてください。
3. 問題が起きたビルドと新しいビルドの両方がある場合は、同じ操作を比較します。1 つしかない場合はその旨を記載してください。

| 何が起きましたか？ | 報告先 |
| --- | --- |
| 症状が再び起きた | 元のスレッドに、引き続き失敗する最初の手順を返信します。 |
| 再現できない | ビルドと試行回数を返信してください。1 回正常に動いたことだけでは、すべての環境で修正されたとは言えません。 |
| 一度解消した問題が再発した | [リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)し、以前の Issue へのリンクを添えます。 |
| 異なる症状が現れた | 別の報告を作成する前に、[その症状を検索](#既存の報告を探す)してください。 |

### 追加コメントをコピーする

この内容を既存の Issue にコピーし、不要な行を削除してください。スレッドがロックされている場合は、新たに報告する前に後継の Issue へのリンクがないか確認します。

```text
結果：再発した / 再発しなかった / 安全にテストできなかった
テストしたビルド：
以前に問題が発生したビルド（分かる場合）：
タイトル ID とゲームのバージョン：
シーンと実行した操作：
発生回数 __ 回 / 試行回数 __ 回：
元のテスト環境との違い：
```

[自分の報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me+sort%3Aupdated-desc) · [私が参加したスレッド](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+involves%3A%40me+sort%3Aupdated-desc) · [テスト履歴](../CHANGELOG.md)

## 報告の送信後

Issue 番号を控え、スレッドを購読します。新しいビルドが利用できるようになったら、別の報告を作成する前に[修正結果を確認](#報告された修正を検証する)してください。

Issue トラッカーが利用できない場合は、[ローカルに保存した報告の下書き](Community.md#報告用テンプレート)を残してください。ビルドの説明に「private」とあっても、Issue の内容が機密扱いになるわけではありません。

[確認済みのテスト範囲](../CHANGELOG.md#テスト結果) · [プロフィールのバックアップ](Profiles.md#別の-pc-への移行) · [README に戻る](../README.md#はじめに)

---

<sub>[↑ トラブルシューティングに戻る](README.md#トラブルシューティング) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
