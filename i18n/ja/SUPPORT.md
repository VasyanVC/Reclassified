# サポート

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../SUPPORT.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/SUPPORT.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/SUPPORT.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/SUPPORT.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/SUPPORT.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/SUPPORT.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/SUPPORT.md) **[<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](SUPPORT.md)**

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#はじめに) › [ガイド一覧](docs/README.md) › [🛟 トラブルシューティング](docs/README.md#トラブルシューティング)</sub>

[不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [既存の報告を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [自分の報告を追跡](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [報告に含める情報](docs/Reports.md#報告に含める情報)

[既知の制限と未検証の項目](docs/Feedback.md#既知の制限と未検証の項目) · [最近の改善](docs/Feedback.md#最近の改善点の確認) · [改善を提案](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[報告された修正を確認する](docs/Reports.md#報告された修正を検証する) · [よくある質問](#よくある質問) · [コミュニティディスカッション](docs/Community.md) · [報告フォームを選ぶ](#報告フォームを選ぶ) · [セキュリティ](SECURITY.md)

## 症状別の対処法

| 何が間違っていたのか? | はじめに |
| --- | --- |
| プレイを選択できません。 | [選べない理由を確認](#プレイを選べないのはなぜですか) · [インポートまたはファームウェアが失敗しました](#セットアップに関する報告) |
| ランチャーはブランクまたはゲームが開いていない | [最初のウィンドウを確認](#起動時の問題と画面の暗転) |
| 絵は間違っています | [Blur、明るい輪郭またはクリッピング](#表示の確認) · [不均等な動き](docs/PLAYER.md#グラフィックとパフォーマンス) |
| ボタンは予期せず振る舞います | [入力の二重認識や操作ガイドの切り替わり](#入力の二重認識と操作ガイドの切り替わり) · [コントローラーの検出](#入力の確認) |
| 音が欠落しているか、同期していない | [セリフ、ムービー、音切れ](#音声とムービー) · [音声の遅延補正](docs/PLAYER.md#音声の遅延補正) |
| 進捗が欠落しているようです | [再び保存する前にプロフィールをチェックする](docs/Profiles.md#進行状況が見つからない場合) |

## 回答を見つける

| 質問 | ガイドガイド |
| --- | --- |
| ダウンロードはありますか? | [可用性とFAQ](#よくある質問) |
| どのエディションが必要ですか? | [言語、タイトル ID、バージョンを調べる](docs/Editions.md#ゲームの対応言語を調べる) |
| なぜランチャーとゲームは異なる言語を使用するのですか? | [両方の言語設定をチェックする](docs/Editions.md#どの言語設定を変更すればよいですか) |
| なぜランチャーがシェーダーをコンパイルするのですか? | [ゲームコードとグラフィックの準備](docs/TECHNOLOGY.md#自分の-pc-でコンパイルされるのは何ですか) |
| コピーのインポート方法は? | [インストールとシステムソフトウェア](docs/Installation.md) |
| プレイヤーの作成中にセットアップが停止しました | [プロファイルのセットアップを再開またはキャンセルする](docs/Profiles.md#プロフィールの設定を再開する) |
| 私のニックネームが欠落しているか、名前が失敗している | [保存した名前とプロフィールの管理機能を確認](docs/Profiles.md#プロフィールの設定を再開する) · [プロフィールの問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) |
| 新しいバージョン、ゲームパッチ、ファームウェアが必要ですか? | [更新を識別し、保存を保護します](docs/Installation.md#更新) |
| サポーターリストが空であるか、または日付外ですか? | [ボードとその接続をチェックする](#サポーターボード) |
| セットアップ手順をオフラインで保つことはできますか? | [チェックリストと報告用のひな形を入手](docs/Setup.md#チェックリストを-1-つにまとめる) |
| 別のPCに移動するにはどうすればよいですか? | [プレイヤーを転送する](docs/Profiles.md#別の-pc-への移行) · [ZIPをチェックする](docs/Profiles.md#インポート前に-zip-を確認する) · [進行状況を確認](docs/Profiles.md#移行結果を確認する) |
| HUDレイアウトをリセットしますか? | [リセットオプションを比較する](docs/Profiles.md#リセットする前に) |
| 私の保存とトロフィーはどこにありますか? | [プロフィールとバックアップ](docs/Profiles.md) |
| オーバーレイバインディングを変更するにはどうすればよいですか? | [ゲーム内オーバーレイ](docs/PLAYER.md#ゲーム内オーバーレイ) |
| パフォーマンス番号はどういう意味ですか? | [性能テストの方法](docs/Performance.md) |
| 設定はどこですか? | [設定インデックスをフィルタリングする](docs/Settings.csv) |
| どの機能が計画されていますか? | [開発ロードマップ](docs/ROADMAP.md) |

## 報告フォームを選ぶ

symptomで最初に問題を検索します。あなたがそれらを知っている場合は、タイトルIDとゲームバージョンを追加します。新規案件を選択し、マッチングフォームを選択します。問題にアクセスできない場合は、ローカルの草案を保管してください。個人情報の取得

| 何が起こったのか? | フォーム | 最も役立つもの |
| --- | --- | --- |
| 保存、トロフィーまたはプロファイルが欠落している | [セーブデータとプロフィール](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | [新しいデータを書き込む前に確認](docs/Profiles.md#進行状況が見つからない場合) |
| クラッシュ、フリーズ、その他の障害 | [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) | [最初の症状と安全な報告](docs/Reports.md) |
| ガイドが間違っているか、リンクが壊れている | [ドキュメントへの意見](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) | ページ、見出し、提案された修正 |
| インポート、チェック、起動は終了できません | [ゲームの準備と初回起動](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) | 最初の成功しないステップとソース形式 · [最初の成功ステップ](#セットアップに関する報告) |
| 間違った言語、翻訳または欠落文字 | [言語またはテキストの問題](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) | [言語とエディションをチェックする](docs/Feedback.md#言語に関する問題を報告する) |
| 音が落ちるか、映画が同期から落ちる | [音声とムービーの再生](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | [シーンと出力を識別する](#音声とムービー) |
| デバイス、バインディング、またはプロンプトが誤って動作する | [操作と入力機器に関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | 入力ステージを確認し、最初の違いを記述する · [入力の各段階を確認](#入力の確認) |
| シーン、アイコン、メニューが間違っている | [グラフィックや HUD の不具合](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) | ビジュアルチェックと正確なシーン · [表示の確認](#表示の確認) |
| 2つの構成を測定しました | [性能比較](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) | [同じシーンとサンプリング条件](docs/Comparison.md) |
| 更新後に機能が機能停止 | [アップデート後に発生した不具合](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) | [最後の作業と最初の失敗バージョン](docs/Comparison.md#以前のバージョンで動作していた機能に問題が生じた場合) |
| 構造化されたテスト結果を共有しています | [非公開版のテスト報告](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) | ステップと期待される行動 |
| タスクが欠落しているか、困難である | [機能の要望](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | [プレーヤーの必要性および実行可能な結果](#機能の要望) |

グラフィックの欠陥がまた回帰である場合、ファイル1回回回帰報告書を提出し、ビジュアルチェックを含む。リポジトリアクセスを持つ誰でも、問題、コメント、添付ファイルを読むことができます。そのバージョンからファイルを共有することなく、問題を記述します。機密レポートについては、[セキュリティポリシー](SECURITY.md)に従います。

## セットアップに関する報告

法的に購入したゲームと公式、変更されていない<picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vitaシステムソフトウェアを使用してください。対象は3.74以降となります。本バージョンは3.74のみとなります。PUPが検証に失敗した場合は、バージョンを報告し、ファイルサイズと<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256が一致したかどうかを報告します。ファイルをプライベートに保ちます。 · [未改変の PS Vita 公式システムソフトウェア](docs/Installation.md#4-システムソフトウェアを設定する)

[あなたのエディションのチェックリスト](docs/Setup.md)から始めましょう。最後の症状が未利用可能なプレイボタンであっても、失敗した最初のステップを報告します。

### 「プレイ」を選べないのはなぜですか？

ランチャーがゲームとシステムソフトウェアの両方を認識し、シェーダーの準備を終了したときにロックはクリアです。順序で再生の下の2列をチェックしてください。

| 画面の表示 | 次の手順 | それでも失敗した場合 |
| --- | --- | --- |
| ゲームの設定は不完全です | [ベースゲームとオプションのパッチ](docs/Installation.md#3-ゲームをインポートする)と[システムソフトウェア](docs/Installation.md#4-システムソフトウェアを設定する)を別々にチェックします。ファイルを追加または言語を選択した後、チェックを選択して適用します。変更無しで、Check を使用します。 | 失敗したインジケータを名前付けます。 インポートには、フォーマット、タイトルID、および一時的およびライブラリドライブ上の空きスペースが含まれます。 |
| ランチャーは結果を確認できません | アクションを繰り返す前に、[アクティブなプロファイルと保存された選択](docs/Profiles.md#プロフィールの設定を再開する)をチェックしてください。 | 同じステップが再びブロックすると、最後のアクションと見たメッセージが報告されます。 |
| システムソフトウェアフォルダは存在しますが、設定はまだPUPを要求します | 再インストールから [<picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony](docs/Installation.md#4-システムソフトウェアを設定する) または元の選択 3.74 PUP .ランチャーは、インストール中の3つの必要なファイルをチェックします。 | 既存のフォルダーを保持します。ランチャーのバージョンを報告します。使用方法と画面上のメッセージ。ローカルパスを省略します。 |
| セットアップは完了し、シェーダーの準備は利用できます | シェーダーの準備を始めて下さい。運転者か版の変更は別のパスを要求できます。 · [ドライバーまたはエディションの変更](docs/Installation.md#更新) | GPU、ドライバー、および最終可視進捗状況に注意して下さい。 |
| シェーダーの準備が実行され、ボタンが無効になっています | 現在のパスフィニッシュをしましょう。作業中にボタンが無効になっています。 | 進行が止まる場合は、表示が変更されていない期間と、ランチャーが応答したかどうかを含めます。 |
| <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsは準備の間にエラー183を報告します | 最近移動したライブラリや外部ドライブが利用できるか確認してください。既存のファイルとフォルダのリンクを保存します。オプションのキャプチャフォルダの欠落したターゲットはPlayをブロックしなくなるはずです。 | シェーダーの準備の下でセットアップの問題を報告します。エラーコードと作業した最後のステップを含める。Redact の個人パス。 · [セットアップの問題を報告する](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 両列は完了しますが、ロックは残っています | 設定を変更する前に、アクティブなエディションとバージョンを確認してください。 | 両方の行の状態と再生の近くの任意のメッセージを報告します。 |
| 再生はロック解除されますが、ゲームは表示されません | 窓が開き、音が聞こえるかどうかに注意して下さい。 | マッチングスタートアップのsymptomを見つけます。 · [起動時の症状を探す](#起動時の問題と画面の暗転) |

問題 → 新規の問題 → ゲームの設定と問題が利用可能な場合は、最初に起動します。インポートが検出される前に停止した場合、不明なものを選択してください。ファイル、フルパス、アカウント、ログを送信しないでください。チェックリスト自体のエラーについては、ドキュメントのフィードバックを選択します。

### 起動時の問題と画面の暗転

**どのウィンドウが最後に見えましたか?**ゲームがクラッシュしたかどうかは、黒い画面だけではわかりません。一番近いマッチを下で使います。以前のバージョンが同じ条件下で働いた場合は、2つの問題を開く代わりに、退会を報告してください。 · [リグレッションを報告](docs/Reports.md#以前は動作していましたか)

| 観察した内容 | チェックまたは含めるもの | 報告する場所 |
| --- | --- | --- |
| 🪟 ランチャーは開いていますが、そのメニューは決して現れません | [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](docs/Installation.md#動作環境)の要件を確認してください。ランチャーコントロールが現れているかどうかの言及。 | [セットアップ](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)→ランチャーウィンドウまたはメニュー |
| 📂 <picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativは、ファイルが不足しているか、移動後にプロファイルがロードを停止する報告 | 最初から始めて下さい、完全な取付け。プレビューフォルダは、プレイヤーをロードできません。プロフィールとバックアップをそのまま保持します。個人的なパスを共有することなく、移動したフォルダをメンションします。 | [セットアップ](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)→ランチャーウィンドウまたはメニュー |
| ▶️ プレイができましたが、ゲームウィンドウが現れない | プレイ中の最後のメッセージと、ランチャーが開いているか、または返されたかに注意して下さい。 | [セットアップ](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → 再生または最初のウィンドウ |
| 🔊 ゲームウィンドウは黒にとどまりますが、音かメニューのフィードバックは続きます | 映像を見たり、 GPU を表示したり、使用中のモードを見たりするかどうか、聞き取れる内容に注意して下さい。 | [グラフィック](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) → 音または入力のフィードバックの黒いスクリーン |
| ⏳ 最初のウィンドウは、進行の明確な兆候無しで空白にとどまります | 待たせた時を近づけます。音声が変わっていれば、そう言ってください。 | [セットアップ](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → 再生または最初のウィンドウ |
| 🚪 ゲームウィンドウは予期せず閉鎖 | あなたが見た最後の画面とランチャーが返したかどうかを識別します。 ショートカット、赤字エラーメッセージを含める。 | バグ → クラッシュまたは予期しない出口 · [ツイート](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |

<sub>[画面が真っ暗になる問題の過去の報告を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22black+screen%22+sort%3Aupdated-desc) · [ムービー再生中の問題を確認](#音声とムービー) · [レポートをオフラインに保存する](docs/Community.md#報告用テンプレート)</sub>

*例* · 「プレイを選択しました。」ゲームウィンドウは、約30秒間ブラックに滞在しました。選択を移動したときにメニューの音楽と音が聞こえる。ウィンドウが開きます。

1つの観察は十分です。メニューを盲目に移動し、プロファイルをリセットしたり、保存を削除して問題を再現しないでください。

## 入力の確認

作業セットアップを変更する必要がある場合は、別のテストプロファイルを使用します。バージョンを記録し、既知の場合、タイトルIDとゲームバージョン。検出が失敗した場合、ゲームを選択しなかったか不明な場合は、該当なしを選択してください。フォームが両方のオプションを持っている場合は、それを選択し、停止する場所を説明してください。

| ステージ | 確認項目 | 報告に含める情報 |
| --- | --- | --- |
| 探知機 | ランチャーは、再生前にデバイスが表示されますか? | モデル、接続、および任意の入力マッピングレイヤー。 Omit デバイス ID。 |
| 業務内容 | 保存されたアクションは入力にマッチしますか? | アクティブモード、割り当てられたアクション、または再起動を生き残るかどうか。 |
| プロンプト | 間違ったシンボルが表示されている間にアクションは機能しますか? | シンボルレイアウト、言語、最終アクティブデバイスを選択します。 |
| オーバーレイ | ヒントは割り当てられたショートカットにマッチしますか? | アクティブなプロファイルを確認し、キーまたはコントローラーボタンを使用します。 マウスボタンとスティックの軸は、オーバーレイを切り替えることができません。 |
| フィードバック | アクションは期待される物理的反応なしで動作しますか? | 振動や動きを別々に記述します。検出だけでは確認しません。 |

作業アクションで間違ったシンボルのために、コントロールとデバイスレポートを使用します。間違った場所にクリップまたは描画される正しい選択されたアイコンのために、グラフィックまたはHUDの欠陥を使用します。以前のバージョンが機能している場合は、更新レポートの後に1回レグレッションを使用し、入力内容を含めます。

[制御設定](docs/PLAYER.md#操作) · [検証済みデバイス](docs/PLAYER.md#テスト版の操作方法) · [設定インデックス](docs/Settings.csv)

### 入力の二重認識と操作ガイドの切り替わり

複数の行を持つメニューで、一度方向をタップし、それを解放します。ウィンドウをフォーカスし、マウスを静止させます。選択およびボタンのシンボルを別に見て下さい。

| 画面の表示 | 次へ チェック |
| --- | --- |
| 選択は2回動きます | 同じメニューで1つのキーボードタップで繰り返します。どのデバイスがリピートし、ランチャー、ゲーム、または両方で起こるかに注意して下さい。 |
| 1つの出版物は2つの異なった行為を誘発します | コントロールでは、2つの割り当てをアクティブなプロファイルで比較します。remapper を使用する場合は、キーボードキーを送るかどうかを確認してください。 · [操作](docs/PLAYER.md#操作) |
| 選択は一度動くが、記号は転換します | 自動で、キーボードおよびコントローラーを回転させて下さい。装置を切り替えた後の変更が予想されます。他のデバイスがアイドルしている間、シンボルが戻ってくるかどうかに注意しましょう。 |
| アクションは機能しますが、シンボルは間違っています | 選択したシンボルレイアウトをプロンプトで比較します。 作業バインディングを所定の位置に残します。 |

[入力に関する報告を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Ainput+sort%3Aupdated-desc) · [入力の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

<details><summary>問題やフォローアップに短い比較をコピーする</summary>

```text
ビルドとメニューまたはシーン：
機器、接続方法、ボタン割り当て用ソフト：
コントローラーのボタンを 1 回押したときの反応：
キーボードのキーを 1 回押したときの反応：
押す前と後の表示記号：
```

プロフィール名とデバイス ID を省略して、自分が作らない比較のために "untested" を使用します。

</details>

### コントローラーの確認

**1つのボタン、3つの観察。**安全に使用できるメニューでは、物理的なボタン、コントロールに割り当てられたアクション、実際に何が起こったのかに注意しましょう。アクションが正しいが、アイコンが異なる場合は、シンボルのレイアウトを記録します。シングルプレスが2回動く場合は、ダブル入力を最初にチェックします。 · [操作](docs/PLAYER.md#操作) · [二重入力](#入力の二重認識と操作ガイドの切り替わり)

**過去のレポートを探す** · [<picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22DualSense%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Steam Input](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Steam+Input%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Bluetooth%22+sort%3Aupdated-desc) · [振動](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Vibration%22+sort%3Aupdated-desc)

これらの検索には、クローズドの問題が含まれます。 レポートのデバイスの説明は、公式のサポートについて何も言わないと述べています。

<details><summary>私のコントローラーは検出されますが、1つの特徴は失敗します</summary>

既に使用しているボタンから始めます。ランチャーやプレイ中に反応するかどうかを確認します。プロンプトだけが間違っている場合は、それを変更する前にアクティブなシンボルのレイアウトを記録します。

| シンプトム | 1つの有用な比較 |
| --- | --- |
| シングルプレスが2回動く | 再マッパーを使用し、安全に一時停止できる場合は、同じメニューアクションと1つの入力パスをアクティブに比較します。その後、元の設定を復元します。 |
| 振動なし | 進路プログラムを焦点を合わせれば、ゼロの上の低い強さで一度テスト振動を試みて下さい。ボタンが不足していたり、無効になったり、利用できなくなったりしましたか?接続タイプをレポートし、ゲーム内イベントを別々に記述します。効果が不快な場合停止して下さい。 · [振動をテストして下さい](docs/PLAYER.md#コントローラースティックモーション振動) |
| 動きは欠落しています | 通常のボタンとは別に運動を報告する。センサーを露出することなく、マッピングレイヤーでボタンを露出できます。 |
| 1つのコネクション作品のみ | USBと<picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetoothの両方を既に使用している場合は、同じバージョンとプロファイルで同じアクションを比較します。ノートにテストされていない接続を空白のままにします。 |

**例** · USBで<picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSenseを上回る。同じボタンは、ランチャーとゲーム内で動作します。窓が集中し、アクションが機能しますが、振動は感じません。私は<picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetoothをテストしていません。

</details>

[入力の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [成功したテストの結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)

## 音声とムービー

快適に再生してください。 気づいた最初の変更を記述してください。 録音は必要ありません。

<details><summary>🎧 デバイスを切り替えた後に消える音</summary>

選択した <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows の出力を確認します。他のアプリケーションがまだそれを介して再生し、再生前後の変更が起こったかどうかに注意して下さい。起動プログラムのプレビューとゲームが異なる出力を使用する場合は、それぞれ別々に記述します。

**接続後、またはヘッドホンを解凍**した後、オーバーレイでオーディオを開きます。丸矢印でリストをリフレッシュします。自動は演劇の間にデフォルト出力に続きます。デバイスを名前で選択して使用してください。ボリュームミキサーでは、ゲームの出力、ボリューム、ミュート状態をデバイスにチェックします。[出力およびタイミングについての詳細](docs/PLAYER.md#音声の試聴と同期)

*例* · 「映画中にスピーカーから<picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetoothヘッドセットに切り替えました。他のアプリはヘッドセットを使用しました。映画はサイレントに行ってきましたが、次のメニューはサウンドでした。

[音声の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) · [オーディオ設定をチェックする](docs/PLAYER.md#サウンドと同期)

</details>

| 展望室 | 報告の前にチェックする |
| --- | --- |
| ダイアローグはサイレントですが、音楽は再生します | マスターと対話レベルを別々にチェックします。選択したゲーム言語とタイトルIDを識別します。 |
| ミッションとは異なるメニューサンプル | 音声サンプルは、ロシアインタフェースと英語のロシア語です。ゲーム内対話は、エディションと選択したゲーム言語によって異なります。テキストを誤った場合は、[言語のフィードバック](docs/Feedback.md#言語に関する問題を報告する)を使用します。 |
| ホーム画面音楽はサイレントです | [メニュープレーヤー](docs/PLAYER.md#メニューの音楽)のレコード、スピーカー、ボリュームを確認してください。プレーヤーが隠されている場合は、プロファイルメニューを閉じ、ウィンドウを拡大します。ダッシュがボリュームのパーセンテージを交換する場合、再試行するレコードを選択します。 |
| 映画だけが異なる音を鳴らす | サウンドトラックはプレミックスできます。ゲームプレイの音声がムービーの前後に正常であるかどうかに注意して下さい。 |
| 音は、常に初期または後半 | 音声遅延補正をお試しください。 出力を切り替えた後に起動したら、出力タイプと元の値をmsで記録します。 · [音声の遅延補正](docs/PLAYER.md#音声の遅延補正) |
| 映画は同期とドリフトで始まります | 同じ映画の開始と終了を比較します。ゲームプレイが再開したときに、ギャップが最初に明らかになり、それが主張するかどうかに注意して下さい。 |
| 健全なクラックまたは切り抜き | 変更されていない遅延を保ちましょう。スピーチ、音楽、エフェクトが一緒にブレイクアップするかどうかに注意しましょう。フレームのパッシングビューを使って、その瞬間に画像も散らばるかどうかを確認してください。 · [フレームの pacing の眺め](docs/PLAYER.md#グラフィックとパフォーマンス) |

[再生に関する未解決の報告を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) · [オーディオ設定](docs/PLAYER.md#サウンドと同期) · [再生の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

以前のバージョンが機能している場合は、もう一度[回帰フォーム](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)を使用して、そこにオーディオの詳細が含まれます。

## 表示の確認

テストプロファイルで同じビューを再訪します。カメラを静かに保ち、一度に1つの設定を変更します。元の値を記録して復元できます。

| 画面の表示 | 作ることの1つの比較 |
| --- | --- |
| シーンはやわらかく見えますが、オーバーレイはシャープです | 窓のサイズを固定保って下さい。2つの隣接するレンダリングの解像度設定を遠いエッジで比較します。詳細な変更やフレームの時間をチェックするかどうかに注意しましょう。 · [フレーム時間](docs/PLAYER.md#グラフィックとパフォーマンス) |
| 明るい輪郭のサラウンドオブジェクト | <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSRオフで、<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CASをゼロにし、同じエッジを比較します。 変更されていないアンチエイリアスを保ちます。 |
| <picture><img src="../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA または削ることは締められます | これらの制御を調整するために[<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](docs/PLAYER.md#amd-fsr)をオフにします。 |
| 移動オブジェクトはトレイルを離れます | 品質、ネイティブAA、<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSRオフで同じカメラの動きを比較します。 出力サイズとフレームキャップを固定してください。 |
| ランチャーは<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSRバージョンを要求します | 3.1.6 または 2.3.4 を <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR がオフであっても、グラフィックスで選択します。シェーダーの読み込みを保存し、チェックします。 |
| ワンポイント HUD ラベルはスクリーンを離れて動かします | [HUDエディタ](docs/PLAYER.md#hudエディタ)で、マッチングモードとシーンを選択します。プレイ中の同じイベントでプレビューを比較します。クリップされた端、言語および記号のレイアウトに注意して下さい。 |
| オーバーレイのみ切断されます。 | [オーバーレイの右端](docs/PLAYER.md#ゲーム内オーバーレイ)をダブルクリックして、幅を100%に復元します。 パフォーマンスモニターには、独自のサイズ設定があります。 |
| 全体画像は切り取られます | レンダリングの解像度を固定し、ウィンドウとフルスクリーンのビューを比較します。出力解像度を記録し、各ビューでエッジが欠落しています。 |

グラフィックを報告するか HUD バージョン、ゲームバージョン、 GPU 、運転者および比較される2つの価値。ボタンが機能するが、間違ったシンボルが表示された場合は、[入力チェック](#入力の確認)に従ってください。 · [グラフィックや HUD の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)

## サポーターボード

ホーム画面のサポーターボードを開きます。大きいウィンドウでは、ボードは既に表示されています。<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boostyアカウントやコントリビューションなしでプレイできます。

| 画面の表示 | 操作手順 |
| --- | --- |
| ローディングサポーターズ... | ローンチはまだ最初のリストを待っています。使用を続けることができます。 |
| ボードに名前がない | 空のリストが有効です。名前が現れたら、ボードを拡張して検索するか、ティアを選択します。 |
| リストは利用できません。 | 接続を確認し、ホーム画面に戻ります。ランチャーは自動的にリトリートします。ローカルプレイはまだ機能します。 · [自動的にretries](docs/TECHNOLOGY.md#ローカルデータとネットワークアクセス) |
| 古いリストが表示される | 拡大したQRコードを閉じて、拡張されたボードを閉じて、任意の保留更新を確認します。比較する必要がある場合は、公開リストをチェックしてください。 · [パブリックリスト](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) |
| ニックネームが欠落しているようです | 検索をクリアし、適切なグループを確認します。 <picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVCは手動でエントリを追加します。 支払いだけでボードを更新しません。 |

<sub>[リストが整理される方法](docs/Projects.md#サポーターボード) · [ランチャーがダウンロードするもの](docs/TECHNOLOGY.md#ローカルデータとネットワークアクセス)</sub>

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubの報告書から領収書、支払いの詳細、および個人連絡先情報を保管してください。

## 機能の要望

[ロードマップ](docs/ROADMAP.md)と現在のコントロールを最初に読みます。タスクを記述し、成功を確認するための1つの方法。有用なアクセシビリティ要求は、医療情報を開示することなく障壁を記述することができます。 · [現在の制御](docs/PLAYER.md#操作)

例 — 遠いディスプレイを使用したプレイヤーは、1つのメニューで大きなテキストを必要とします。便利なテストは、新しいスケールを適用した後に最長のラベルが表示され、そのメニューを再オープンするかどうかです。この例では、計画された機能には適用されません。

## チャンネルを選択

質問やアイデアのための[ディスカッション](docs/Community.md#チャンネルを選択)を利用します。ガイド内のエラーについては、ページを識別し、見出し、および提案された修正。名前付きバージョンへのアクセスを持つテスターのみがバージョンレポートを提出する必要があります。

英語で書きます。個人情報、ゲームファイル、キー、ファームウェアを除外します。機密レポートの[セキュリティポリシー](SECURITY.md)に従ってください。

[貢献のガイドライン](CONTRIBUTING.md) · [README に戻る](README.md#はじめに)

## よくある質問

[口座とプライバシー](#アカウントプライバシーローカルデータ) · [アップデートとファイル検証](#アップデート署名リリースファイル)

**ソースからダウンロードやバージョンをダウンロードできますか?**
このリポジトリには、ドキュメントとプロジェクトリソースが含まれています。再生可能なバージョン、インストーラ、または完全なソースコードは含まれません。<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedは独立した非商業プロジェクトです。リリース予定日は発表しておりません。

<details><summary>📦 ZIPファイルを持っています。 含まれているものは何ですか?</summary>

| どこから来たのか | 含まれているもの | それをどうするか |
| --- | --- | --- |
| **コード → ZIP をダウンロード** | このリポジトリのスナップショット | ガイドのインデックスを開きます。ゲームインストーラはありません。 · [ガイド一覧](docs/README.md) |
| Reclassified-setup-という名前の**アクション**アーティファクト... | オフラインチェックリスト、設定インデックス、レポートドラフト、チェックサムマニフェスト | それらを編集する前にチェックリストファイルを確認します。 · [チェックリストファイルを確認する](docs/Setup.md#チェックリストを-1-つにまとめる) |
| ランチャーのプロファイルエクスポート | パーソナルプレーヤーのデータ | プロフィールを転送する方法を参照してください。 · [プロファイルを転送する方法](docs/Profiles.md#別の-pc-への移行) |

これらのアーカイブのどれも再生可能なリリースです。ZIPを識別できない場合は、ゲームやプロフィールとしてインポートしないでください。

</details>

**デバイス上で実行できますか?**<br>
内部版は<picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64で動きます。計画されたポートは、<picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux と <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android を mods と一緒に始まり、<picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS と Vita Sync の後に元の <picture><img src="../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch で始まる。<picture><img src="../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii Uポートは暫定的に残っています。開発シーケンスを参照してください。録画テストでPCを比較するには、ハードウェアと電源モードから始めます。 · [計画された港](docs/Installation.md#プラットフォーム) · [開発シーケンスを見る](docs/ROADMAP.md#プラットフォーム別の開発順序) · [ハードウェアおよび電源モード](docs/Installation.md#お使いの-pc-とテスト環境を比較する)

**別のPS Vitaゲームで<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedを使うことはできますか?**<br>
<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedは<picture><img src="../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassifiedのみで動作します。サポートされているエディションをこのゲームで確認します。他のタイトルについては、[<picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ)を参照してください。 · [サポート版](docs/Editions.md)

**アカウントまたは一定の接続が必要ですか?**
ランチャーはローカルプロファイルを使用します。セットアップが完了したら、プロジェクトアカウントなしでオフラインで再生できます。サポートボード、構成されたリリースチェック、システムソフトウェアのダウンロード、外部ページはネットワークを使用します。 · [サポーターボード](#サポーターボード)

**音声を変更せずにメニュー言語を切り替えることはできますか?**
はい。ボイスプレビューは、他の7つの言語でロシア語インターフェイスと英語のロシア語を使用します。選択したゲーム版とゲーム言語は、あなたがプレイ中に聞こえる対話を決定します。ゲーム設定でゲーム言語を適用すると、ランチャーとオーバーレイ言語も設定できます。共有ランチャーとオーバーレイ言語を、ゲーム言語を変更することなく、プロファイルメニューで変更することができます。

**8つの組み合わせで6つのバージョンがあるのはなぜですか?**
4つの4 1.00 各エディションは、別の実行可能を使用します。1.02では<picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US版が実行可能になっています。他の3つは、それぞれの地域のデータと共有された実行可能を使用します。

**HUDの変更は私の保存に影響を与えますか?**
プリセットはレイアウトを変更します。エディタで別のシーンを選択すると、ミッションがロックされていないミッションや変更が開始されません。

**2人が同じインストールを共有できますか?**
はい。各プレイヤーに別のプロフィールを与えます。ゲームや他のプレイヤーの設定をエクスポートすることなく、1つのプロファイルをエクスポートできます。

**なぜ練習の進行が消えたのか?**

1.02の[オフライン練習](docs/Profiles.md#オフライン練習とローカル記録)は一時的な保存と別のトロフィーを使用します。セッションを終了し、すべての戦闘修飾子を無効にし、再び起動してメインセーブに戻ります。プロファイル結果の永続化を直接編集します。通常の進捗が見つからない場合は、バックアップをインポートする前にアクティブなプロファイルとフィルタを確認してください。 · [アクティブなプロファイルとフィルタをチェックする](docs/Profiles.md#進行状況が見つからない場合)

## アカウント、プライバシー、ローカルデータ

[アカウント](#インターネット接続アカウント登録サブスクリプション) · [データ転送](#データプライバシーネットワーク通信) · [ローカルアクセス](#データの処理場所とアクセス権)

### インターネット接続、アカウント登録、サブスクリプション

**ローカルでの利用。**ゲームと必要なコンポーネントがセットアップされると、シングルプレイヤーのゲームプレイとローカルデータの閲覧には、継続的な接続は必要ありません。システムソフトウェアをダウンロードし、サポーターボードをリフレッシュし、リリースの確認と外部ページにアクセスすると、インターネット接続が使用されます。準備したファイルをサイト外に引き続き利用することができます。

**アカウント。** <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified の利用に登録、メールアドレス、電話認証、サブスクリプション、決済用カードは不要です。ランチャーはメーリングリストを管理せず、メールアドレスも収集しません。ローカルプロフィールの名前は自分で選べます。スクリーンショットを共有する場合は、名前に連絡先を含めないでください。

### データ、プライバシー、ネットワーク通信

**PC 上での処理。** ランチャーは選択したファイルとデバイス情報を読み取ります。設定、ニックネーム、アバター、進行状況、トロフィー、プレイ時間、ゲーム内の各種カウンターは PC に保存されます。モニタリングには性能の測定値を使用します。診断ログにはファイルのパス、バージョン、エラーが含まれる場合があります。

**データ転送。**ランチャーは、ゲームの統計情報、保存、またはプロフィールのアーカイブを著者に送信しません。ローカルプレイでは、ゲームをプロジェクトサーバーにアップロードする必要はありません。外部リクエストの詳細については、[更新、ダウンロード、外部サイト](#更新ダウンロード外部サイト)を参照してください。

**ゲームのオンラインサービス。**マルチプレイはまだ利用できません。<picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux 版、<picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android 版、Mod の開発中か、<picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植中に提供を開始する可能性があります。開始日は未定です。[マルチプレイの計画](docs/ROADMAP.md#マルチプレイ)

現在のバージョンは、公式ゲームサーバーに接続せず、オンラインアカウントにサインインするか、<picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationトロフィーを同期しません。トロフィーと結果は、ローカルプレイを反映しています。

録画を公開する前に、オーバーレイのヘッダーや通知にニックネーム、アバター、獲得したトロフィーが映っていないか確認してください。不具合を報告するときは、関係する部分だけを切り取ってください。

### データの処理場所とアクセス権

**メタデータ。** ファイルの確認にはローカルのパス、エディション ID、ファイルサイズ、更新日時、チェックサムを使います。操作入力、センサーの測定値、フレーム時間はプレイヤーの PC 上で処理されます。

**データへのアクセスと保存。** ファイルへのアクセスは <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows のアクセス許可に従います。プレイヤーのプロフィールはアプリの設定を分けますが、パスワード保護や暗号化の機能ではありません。ネットワーク上の保存先やクラウド同期フォルダーでは、ランチャーとは別に各サービスがファイルのコピーを転送する場合があります。

## アップデート、署名、リリースファイル

[ネットワークリクエスト](#更新ダウンロード外部サイト) · [ファイルを検証](#証明書デジタル署名ファイル検証) · [リリースファイル](#リリースソースコードおよびサードパーティのランチャー)

### 更新、ダウンロード、外部サイト

**シェル。**[<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](https://developer.microsoft.com/microsoft-edge/webview2/) は、ローカル `LauncherWeb` ディレクトリに仮想アドレス `reclassified.local` をマップします。助けを読んで、ロゴを表示し、テキストを検索することはウェブサイトのダウンロードを必要としません。QRコードをスキャンすると、デバイス上で対応する<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubまたは<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boostyページを開くことができます。

**サポーターボード。**ランチャーは、ホーム画面に到達したときに <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist の公開リストをチェックします。この画面が表示されている間、ランチャーは、接続が戻ってくると、約1時間後に再び確認します。チェックが失敗すると、1分後には、徐々に遅延が増加します。 15 交通アクセスこれは、ローカルで最後の有効なリストをキャッシュし、リクエストでプロファイル、保存、または支払いデータを送信しません。[ボードのトラブルシューティング](#サポーターボード)を参照してください。

**新しいバージョンの確認。** パッケージにリリース用リポジトリが指定されている場合は、起動時に [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;api.github.com](https://docs.github.com/en/rest) に最新版を問い合わせることがあります。バージョンの比較は PC 上で行います。リクエストにはプロフィールのファイル、ゲームのアーカイブ、プレイ統計は含まれません。リポジトリが未設定の場合はローカルのリリース情報を使用します。

**必要に応じたダウンロード。**<picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SonyのWebサイトおよび更新サーバーの連絡先をダウンロードします。インストーラは、インストール前にダウンロードしたアップデート3.74の完全なサイズと[<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final)をチェックし、不一致を拒否します。独自の互換性のあるPUPをオフラインで確認できます。

**サードパーティのサービス。** 外部の攻略ガイドやプロジェクトのページは、選択するとブラウザーで開きます。接続先にはネットワークアドレスやリクエストヘッダーの技術情報が伝わることがあります。この通信には接続先のポリシーが適用されます。これらの情報は PC 上の戦闘統計とは別です。

プロファイルメニューには、インストールされたバージョンが表示されます。このバージョンでは、設定済みのアップデートソースはありません。[プロジェクトリポジトリ](https://github.com/VasyanVC/Reclassified)には、ドキュメントとサポートリソースが含まれています。開くには、このプライベートリポジトリにアクセスして、<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubアカウントにサインインします。ZIPには再生可能なバージョンはありません。[GitHub Releases](https://github.com/VasyanVC/Reclassified/releases)にリンクされているバージョンでは、バージョンの横にあるアップデートのチェックを選択します。新しいリリースが利用可能になったら、What's new? ノートを表示し、ダウンロードはGitHubでリリースを開きます。何も自動的にインストールされません。

### 証明書、デジタル署名、ファイル検証

**発行元の署名。**検査されたバージョンの`Launcher.exe`、`LauncherShell.exe`、`game_cascade.exe`はAuthorodeの署名がなかった。Windowsは、未知のパブリッシャーを表示することができます。ファイル名、ロゴ、またはバージョンのみが、実証済みの設定は出来ません。 · [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;認証](https://learn.microsoft.com/en-us/windows-hardware/drivers/install/authenticode)

**今後のリリース。** 今後のリリースに電子署名が付いている場合は、<picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows でファイルのプロパティを開き、「デジタル署名」タブで署名者と署名の有効性を確認してください。そのリリースの [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) ハッシュ値が公開されている場合は、ダウンロードしたファイルのハッシュ値と照合してください。一致しない場合はインストールを中止してください。

**接続の安全性。** [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTTPS](https://developer.mozilla.org/en-US/docs/Glossary/HTTPS) 証明書は接続先のダウンロードサイトを認証しますが、ファイルの作成者を保証しません。証明書の警告が表示された場合は <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows の時計とサイトのアドレスを確認してください。ランチャーの利用に作者の個人証明書のインストールや証明書検証の無効化は不要です。

### リリース、ソースコードおよびサードパーティのランチャー

**ファイルの選択。**バージョンが公開されると、[<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](https://github.com/VasyanVC/Reclassified/releases) リリースページにあるタグ、メモ、アセットをチェックします。ソース アーカイブはリポジトリタグに対応しています。ツイート <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 作者が1つを提供した場合、バージョンは別のダウンロードです。<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubリストだけでは、実証的または再配布の権利を確立しません。 · [ソースアーカイブ](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases)

**ダウンロードしたファイルの検証。** ダウンロードしたファイルの [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) ハッシュ値を、作者のリリースノートなど、ミラーとは独立した信頼できる情報源の値と照合してください。[<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity) の検証機能に対応した変更不可のリリースでは、リンク先の手順に従ってください。ハッシュ値の一致で確認できるのはファイルの同一性だけで、安全性や適法性は保証されません。

**カタログとランチャー。** 外部ランチャーから作者のリリースページを開くことができます。ファイルの再配布には各ライセンスが適用されます。更新とサポートの提供元を明記し、追加コンポーネント、ネットワーク通信、データの取り扱いについては別途説明してください。<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified のプライバシーに関する説明はアプリ本体のみが対象です。

**改変版。** コードを再利用する前に、リポジトリのライセンスと各ファイルの条件を確認し、変更内容、日付、作者を明記してください。[<picture><img src="../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL v2](https://choosealicense.com/licenses/gpl-2.0/) の対象となるバイナリについては、対応するソースコードに関する第3条の要件を満たしてください。変更内容を含まない元のプロジェクトのアーカイブだけでは不十分な場合があります。改変版を [<picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) のリリースとして表示しないでください。 · [リポジトリライセンス](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository)
