# 問題を報告する

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Reports.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Reports.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Reports.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Reports.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Reports.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Reports.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Reports.md) **[<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](Reports.md)**

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#はじめに) › [ガイド一覧](README.md) › [🛟 トラブルシューティング](README.md#トラブルシューティング)</sub>

**一度だけ起きても、バグが報告する価値があります。**進行が見つからない場合は、保存を上書きする前に止まり、バックアップをインポートしたり、プロファイルをリセットしたりします。必要に応じて別のプライベートコピーを保存します。バグを再現するためにデータを失うことは危険にさらないでください。

[不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [報告フォームを選ぶ](../SUPPORT.md#報告フォームを選ぶ) · [セキュリティ上の問題を非公開で報告する方法](../SECURITY.md)

[既知の制限を確認](Feedback.md#既知の制限と未検証の項目) · [誤ったテキストを報告する](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) · [変更を提案](Feedback.md#改善を提案)

[既存のセーブデータを保護](Profiles.md#進行状況が見つからない場合) · [質問する](Community.md#チャンネルを選択)

[報告された修正を検証する](#報告された修正を検証する) · [追加コメントをコピーする](#追加コメントをコピーする)

## 既存の報告を探す

影響を受けたメニューの特定の症状または名前を検索します。版のチェックリストでは、このバージョンは、あなたのタイトルIDとパッチを一緒に検索します。タイトルIDだけで検索するすべてのバージョンを選択します。両方の検索には、ラベルのないクローズドの問題と作業が含まれます。 · [エディション別のチェックリスト](Setup.md#手持ちのエディションを選ぶ)

<details><summary>地域別レポートの閲覧</summary>

最近更新された問題を最初に確認するためにエリアを選択します。これらのフィルターはラベルを使用します。ラベルのない古いレポートやリポジトリについては、代わりにsymptomですべての問題を検索します。

| エリア | 開いた状態 | 閉じた状態 |
| --- | --- | --- |
| セットアップと起動 | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Asetup+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Asetup+sort%3Aupdated-desc) |
| グラフィックとHUD | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Agraphics+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Agraphics+sort%3Aupdated-desc) |
| 操作 | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Ainput+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Ainput+sort%3Aupdated-desc) |
| セーブデータとプロフィール | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aprogress+sort%3Aupdated-desc) |
| 音声とムービー | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aaudio-video+sort%3Aupdated-desc) |
| 言語とテキスト | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Alanguage+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Alanguage+sort%3Aupdated-desc) |
| 退会について | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aregression+sort%3Aupdated-desc) |
| 性能比較 | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aperformance+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aperformance+sort%3Aupdated-desc) |
| 互換性テスト | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Acompatibility+sort%3Aupdated-desc) | [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Acompatibility+sort%3Aupdated-desc) |

</details>

| 何が見つけられるか | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues |
| --- | --- |
| クローズドワンを含むすべてのレポート | [すべての報告を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) |
| バグとしてマークされたレポート | [未解決の不具合報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [クローズ済みの不具合報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Abug) |
| 作者:エディション | [PCSB00232](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00232) · [PCSE00097](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSE00097) · [PCSB00213](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00213) · [PCSG00135](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSG00135) |
| タイトルによる回帰 | [開いた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+regression+in%3Atitle+sort%3Aupdated-desc) · [閉じた状態](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+regression+in%3Atitle+sort%3Aupdated-desc) · [バージョン間の比較方法](Comparison.md#以前のバージョンで動作していた機能に問題が生じた場合) |
| あなたが開いた問題 | 署名されたときの私のレポート · [自分の報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) |

- **同じ問題は、まだ開きます。**バージョン、エディション、および1つの詳細にコメントを追加 スレッドが欠けています。購読して最新情報を入手してください。
- **休館日のお知らせ**最後のコメントを読んでください。クロージャは、重複、決定、または修正を意味します。後ほどのバージョンが戻ってくると、回帰を報告し、以前の問題について参照してください。 · [リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)
- 一致しません。問題ごとの1つの問題を使用して下さい。クラッシュおよび別の可聴周波欠陥は別のレポートで属します。

<sub>欠陥を報告せずにバージョンをテストしますか?テスト段階から結果を検索するか、観察を共有します。 · [テスト段階別に結果を検索](Community.md#どのテスト段階を選べばよいですか) · [あなたの観察を共有する](Community.md#互換性テストの結果を共有する)</sub>

## 以前は動作していましたか？

- 1つのバージョンだけテスト — バグを報告します。 1つの発生は十分です。 · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)
- **以前のバージョンが機能しました**。 — 回帰を報告します。使用したバージョンに失敗する最後の動作と最も早いバージョンを与えます。ベンチマークは必要ありません。 · [リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)
- 設定のみ変更 — 比較可能な実行がある場合に測定値を比較します。好みについての議論のために、ショーを使用し、指示して下さい。 · [測定値の比較](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) · [成果の紹介](Community.md#チャンネルを選択)

症状につき1つの問題を保ちましょう。ドライバや設定の変更と更新が一致した場合、両方に言及します。レポートを完了するために、古いバージョンを単独で保存または再インストールするリスクは決してありません。

<details><summary>📆 試験のギャップによる回帰の例</summary>

| ビルド | 展望室 |
| --- | --- |
| とりあえず | 正しく読み込まれたHUDプリセット。 |
| ツイート | テストされていない。 |
| ツイート | 同じプリセットが欠けている要素で読み込まれます。 |

最終バージョンとして A を入力すると、C がテストした初期のバージョンに失敗します。変更は B または C で起こった可能性があります。日が分かっているだけなら、代わりにそれらを与えます。保存されたプリセットをプライベートに保ちます。

</details>

**オフラインで書く?**[エディションとバージョン](Setup.md#手持ちのエディションを選ぶ)を選択し、このバージョンのバグレポートをコピーし、ブロックをプライベートノートにコピーします。オンラインに戻ってから、送信する前に症状を検索します。アクションアクセスは必要ありません。

## 報告に含める情報

**設定を変更しましたか?**[設定インデックス](Settings.csv)を使用して、その名前を見つけ、プロフィールから値を報告します。たとえば、「レンダースケールは2×とVSyncが上にあった」という。デフォルトがわからない場合は、不明な値を選択してください。プロフィールをそのまま保って下さい。

パフォーマンスの問題については、テストシナリオを識別し、GPU、電源、シーン、サンプルの長さを言及します。問題が一度だけ起こったら、見たことを記述して下さい。ベンチマークはオプションです。 · [テストシナリオを識別する](Performance.md#テストの選択)

| シンプトム | ほとんどの有用な観察 |
| --- | --- |
| [コントローラーまたはキーボード](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | 入力を点検して下さい。関係、remapperおよび入力が働く場所を含んで下さい。 · [入力の確認](../SUPPORT.md#コントローラーの確認) |
| クラッシュまたは凍結 | 最後の目に見える画面、最後のアクションと音や入力が続くかどうか |
| ミッションは進行を停止します | ミッション、目的、チェックポイント、および最初の欠落イベント |
| 保存かトロフィーを欠くこと | 選択したローカルプレーヤーが変更されたかどうか、レコードが欠落しているか、フィルターがアクティブかどうか。プレイヤー名を省略します。 |
| [進行状況が見つからない場合](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | プレーヤーとフィルタをチェックします。 保存を添付せずに、最後の表示されたレコードを記述します。 · [プレイヤーとフィルターを確認](Profiles.md#進行状況が見つからない場合) |
| [セリフが聞こえない](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | ゲームプレイや映画、影響を受けた言語、音楽やエフェクトがまだ再生されているかどうか |
| オーバーレイ設定リセット | どの設定で変更したか、変更が再起動されたか |

**イラストレポート** · 下の例では、仮説の問題について説明します。

> [**バグ] ポーズメニューから戻った後に音声が止まります。**
>
> ミッション中には、スライダを変更することなく、音を開いたり再開したりしました。対話や音楽を一緒に再開するつもりです。音楽は再開しましたが、対話はサイレントにとどまりました。一度に起きました。繰り返してみました。

フォームに独自のバージョン、タイトルID、ゲームバージョンを追加します。起動プログラムが開かない場合は不明です。ゲームコンテンツ、ファームウェア、キー、保存、メモリダンプ、アカウントの詳細、または未編集ログを共有しないでください。

## 報告された修正を検証する

リンクされたプルショーでバグを開く 提案された変更。プルリクエストがマージされたかどうかを確認し、再試行する前にバージョンに含まれています。 · [プルリクエストが関連付けられた未解決の不具合報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug+linked%3Apr+sort%3Aupdated-desc)

レポートを閉じてから始めましょう。最後のコメントを読んで、どのバージョンが変更を含んでいるかを確認してください。クローズドの問題だけでは、修正があなたのコピーにあることを確立しません。 · [完了としてクローズされた報告](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+reason%3Acompleted+label%3Abug+sort%3Aupdated-desc)

1. タイトルID、ゲームバージョン、シーン、および関連する設定を一致させます。 あなたが避けることができない任意の違いを記録してください。
2. 必要に応じて別のプロファイルを使用します。 進捗を上書きしたり、プライベートデータを露出したりできる任意のステップをスキップします。
3. 影響を受けたバージョンと、両方のバージョンが利用可能な場合、同じアクションを比較します。 1つのバージョンしかない場合は、そうしてください。

| 何が起こったのか? | どこに書き込むか |
| --- | --- |
| 症状が再び起きた | まだ失敗する最初のステップで元のスレッドに返信します。 |
| 再現できない | バージョンと試行回数に応答します。 1つのクリーンランは、すべての人のための修正を確立することはできません。 |
| 問題が消えて、後に返された | 退会を提出し、以前の問題にリンクします。 · [リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) |
| 異なる症状が現れた | 別のレポートを開く前に、その症状を検索します。 · [その症状を検索する](#既存の報告を探す) |

### 追加コメントをコピーする

このブロックを既存の問題にコピーし、未使用の行を削除します。会話がロックされている場合は、新しいレポートを提出する前にリンクされた置換を確認してください。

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

問題番号を保ち、スレッドを購読します。新しいバージョンが利用可能な場合、別のレポートを提出する前に、報告された修正を確認してください。 · [報告された修正をチェックする](#報告された修正を検証する)

トラッカーが利用できなくなった場合は、ローカルレポートのドラフトを保持します。バージョン記述の「プライベート」という言葉は、問題の機密性を生じさせません。 · [ローカルに保存した報告の下書き](Community.md#報告用テンプレート)

[確認済みのテスト範囲](../CHANGELOG.md#テスト結果) · [プロフィールのバックアップ](Profiles.md#別の-pc-への移行) · [README に戻る](../README.md#はじめに)

---

<sub>[↑ トラブルシューティングに戻る](README.md#トラブルシューティング) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
