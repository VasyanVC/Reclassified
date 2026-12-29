# バグと改善

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Feedback.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Feedback.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Feedback.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Feedback.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Feedback.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Feedback.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Feedback.md) **[<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](Feedback.md)**

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#はじめに) › [ガイド一覧](README.md) › [🛟 トラブルシューティング](README.md#トラブルシューティング)</sub>

何かが壊れた?バグを報告する · [不具合を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [未解決の不具合を確認](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [専門家のフォームを見つける](../SUPPORT.md#報告フォームを選ぶ)

**何かがうまくいくか?**[改善を提案](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)する · [検討中の提案](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [議論の多い提案](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## 既知の制限と未検証の項目

[システムソフトウェアの互換性](Installation.md#4-システムソフトウェアを設定する) · <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 公式の未改変の PUP ファイルを使用してください。対応目標は 3.74 以降ですが、現行版で使用できるのは 3.74 のみです。

この表は、テストの現在の制限、計画された機能、およびギャップをカバーします。[試験履歴](../CHANGELOG.md#テスト結果)は12月を区別します 15 12月の試合結果 29 ランチャーチェック。一部のエントリは、対応する問題はありません。レポートの発行トラッカーを参照してください。 · [課題管理システム](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue)

| エリア | 知られているもの | 助けるべきこと |
| --- | --- | --- |
| 🖥️ プラットフォームの可用性 | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64のみが内部のテストです。 計画されたポートはリリース日がありません。 <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii Uは暫定的です。 · [他のプラットフォームへの移植計画](ROADMAP.md#プラットフォーム別の開発順序) | プラットホームの提案のために、あなたの使用例を記述して下さい。 · [使用例を記述する](#改善を提案) |
| 📊 フレーム率 | 統合<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeonは、ミッション7のリテストとミッション1照明テストで60 FPSターゲットを見逃しました。 · [ミッション 7 再テスト](Performance.md#ミッション-7-の測定結果の再現性) · [ミッション 1 のライティングテスト](Performance.md#ミッション-1-のライティングテスト) | GPU、電源、レンダースケール、シーンを比較できます。 · [比較比較](Comparison.md) |
| ゲームの言語 | あなたのエディションは、どの言語や映画が利用できるかを判断します。選択したゲーム言語は、対話にも影響します。ランチャー言語は、独自のインターフェイス、トロフィー通知、およびスキッププロンプトを制御します。 | IDのタイトルを確認してください。サポートされている選択が間違った言語を表示する場合は、誤ったテキストを報告してください。 · [タイトル ID を確認](Editions.md) · [誤ったテキストを報告する](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |
| オーバーレイのショートカット | トグルはキーボードキーまたはコントローラーボタンを受け入れます。 マウスボタンとスティック軸はそれを切り替えることができません。 | リクエストや別の入力タイプに失敗するバインディングをレポートします。 · [機能しないボタン割り当てを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [別の入力タイプ要求](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) |
| 統計データ | 記録されたカウンターなしで欠落したタイムスタンプか古い保存は空白値を残すことができます。 | 不足している統計量を確認します。 以前に記録された値が消えた場合、元の保存を保存します。 · [不足している統計情報を確認する](PLAYER.md#一部の統計が表示されない理由) |
| キャンペーン | 全8つの組み合わせが起動し、チェックを返します。 別のゲームプレイレコードは操作をカバーします 1 お問い合わせ PCSB00232 1.02 . · [起動とランチャーへの復帰の確認](Editions.md#起動テスト) | 試験結果をエディション、ミッション、最終チェックポイントで共有できます。 · [テスト結果を共有](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| マルチプレイ | 2つの可能な起動フェーズ。日付は設定されません。 | [ロードマップ](ROADMAP.md#マルチプレイ)を参照してください。現在のバージョンはローカルプレイをサポートしています。 |
| 物理コントローラー | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSenseの検出が確認されました。ソフトウェア入力テストは、物理的なデバイス上での振動やモーションサポートを確立しません。 | フィードバックを生成すべきデバイス、接続、アクションを記述します。 · [デバイスを記述する](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| オフライン練習 | 8つのテスト効果の7つは観察を支えました。味方の保護はunconfirmed残ります。 | テストレポートでシーンと観察された結果を記録します。 · [テスト報告](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| パフォーマンス | 公開されたノートPCの結果は、RAMの16 GBを使用します。同等の8 GB測定は記録されません。 | 同じルート、運転者、スケールおよび帽子と2つの操業を比較して下さい。 · [2 回のテスト結果を比較する](Comparison.md) |

### 確認したい 2 つの点

内部試験中に発生した各々は、フォローアップチェックで再発しませんでした。再現できない場合でも、いずれかの報告ができます。

| 連絡方法 | 報告に含める情報 |
| --- | --- |
| ゲーム設定→データベースでタブを押すとフォーカスアウトラインが消えます。 · [ゲームの準備 → データベース](Profiles.md#データベース内のファイルを見つける) | ドイツのテストは意図された版に達したが、ブラウザはキーボードの焦点を示しませんでした。最後の表示ボタン、インターフェイス言語、表示スケールを報告し、ウィンドウのサイズを変更したり、アプリを切り替えたかどうかをレポートします。 · [最後の表示ボタンを報告する](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| メニューの音楽の位置は、ミュート中にジャンプまたはストールします。 · [メニュー音楽](PLAYER.md#メニューの音楽) | 1つのタイミングの点検は外で落ちました 160 あらゆる接触の入力の前にmsの許容。どうしても教えてもらっていません。ウィンドウが見えるかどうか、トラックがループされたかどうか、表示された時刻を報告します。 · [表示される時刻をレポートする](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |

## 最近の改善点の確認

特定の問題を追跡するすでに? 元のレポートで結果を比較します。 · [元のレポートで結果を比較する](Reports.md#報告された修正を検証する)

| 内部変更 | 確認方法 | 異なる場合 |
| --- | --- | --- |
| 入力ヒントは、新しいオーバーレイバインディングに従う | オーバーレイで異なるキーを割り当てます。ランチャーを再オープンし、同じプロファイルを確認します。 | [入力に関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| 新しいプロフィールは完全なマスターの容積で始まります | 再生のミュートで、スライダを新しいプロフィールで点検して下さい。バックアップを切り替えて、保存した値を元のプロファイルで確認します。 | [音声に関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| [メニュープレーヤー](PLAYER.md#メニューの音楽)は、ミュート中に時間を保持します | トラックを始動し、20秒の間それをミュートし、そしてunmuting前後の位置を点検して下さい。トラックループなので、先頭付近のポイントを使用します。 | [再生の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| [メニュープレーヤー](PLAYER.md#メニューの音楽)で探すタッチ | トラックをパユースします。1本の指で波形をドラッグし、それでも保持します。2番目の指で別のポイントをタッチします。プレビューは最初の指の下に留まるべきです。妊娠をキャンセルした場合は、前のポジションを復元する必要があります。 | [デバイス、ウィンドウサイズ、時刻をレポートする](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Launcherは再生中のブラウザプロセスを解放します | 実行中のセッションで表示されるランチャーを比較します。ゲームとランチャーを別々にカウントします。 | [プロセススコープと測定](Performance.md#ランチャーの性能測定) |
| ゲームアーカイブの選択 | フォルダ、ZIP、<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RARのいずれかのサポートされているエディションを選択します。何かを適用する前に、検出されたタイトルIDとバージョンを確認してください。インストールしたゲームが変更されていないことをキャンセルし、確認します。 | [アーカイブの要件](Installation.md#3-ゲームをインポートする) · [セットアップに関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| プロファイルは、再起動後にセットアップを再開することができます | 新しいテストプロファイルで、ワンステップを完了し、ランチャーを閉じて、それを再開します。ウィザードは、保存した最後のステップに戻ります。ファイル選択が失敗した場合は、ウィザードがそのステップを開いた状態に保つことを確認してください。 | [プロフィールの回復](Profiles.md#プロフィールの設定を再開する) |
| 言語変更後の名前 | テスト プロフィールで、色のプリセットの表示を名前を付けて下さい。スイッチ言語。プリセット名が同じままにしておくと、メニューラベルが変更されるはずです。プロフィールリストや[データベース](Profiles.md#データベース内のファイルを見つける)もチェックします。 · [プロフィール一覧](Profiles.md#プロフィールの設定を再開する) · `Display` | [インターフェイスまたはプロファイルのバグ](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| プリセットの変更を解除する | テストプロファイルでプリセットを保存します。ティントを変更し、プリセットの名前を変更し、Undoを選択します。前の名前は新しい小さな文字で戻るべきです。退去時にキャンセルを選択してください。同じプロファイルでディスプレイを再オープンし、元の保存された色合いが返されたことを確認します。 | [色調プリセット](PLAYER.md#色調プリセット) · [問題を報告する](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| ホーム画面に戻る言語変更 | プロフィールメニューでグラフィックやすぐに言語を切り替えます。メニューと同じプロファイルは、再起動後にその言語を使用する必要があります。 | [言語の問題を報告](#言語に関する問題を報告する) |
| 小規模なウィンドウでライセンスを探す | 情報では、`zlib` を検索し、`vgmstream` を検索します。選択した見出しが検索バーの下にあることを確認します。クエリをクリアし、以前に開いたトピックがまだ開いていることを確認してください。 | [ガイド検索とショートカット](PLAYER.md#ランチャーのガイド内を検索する) |
| オーディオ遅延フィールドに戻る | テストプロファイルでは、新しいオーディオ遅延をサウンドに入力します。カーソルがフィールドに残っている間、ランチャーを閉じてみてください。保存プロンプトでEscを押します。フィールドをもう一度クリックせずに同じ値を編集できるようにする必要があります。起動プログラムを閉じて、次のプロンプトでキャンセルを選択します。元の遅延とボリュームを再起動し、確認します。 | [保存、キャンセル、リセット](PLAYER.md#保存キャンセルリセット) |
| セットアップ中に戻って行きます | プロファイルを作成するときは、EscをGameセットアップとして起動します。インターフェイス(HUD)に戻ってきたら、次へ再度選択して下さい。ゲームのセットアップが開いていると、バックと次は表示され、バックはHUDに戻ります。 | [セットアップを再開](Profiles.md#プロフィールの設定を再開する) |
| プロフィールで確認されたゲーム言語は滞在します | ゲーム設定では、ハイライトされた言語を選択し、それを適用します。起動プログラムを2番目のエディションで再起動します。保存された版は選択されたままであるべきです。 · [保存版](Installation.md#5-ファイルを確認してプレイする) | [セットアップに関する報告](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| HUDプリセットは、再起動を生き残ります | テストプロファイルで、名前付きレイアウトを保存し、お気に入りをマークし、フローティングパネルを移動します。起動プログラムを再オープンし、同じプロファイルで3つすべてをチェックします。 | [保存されたレイアウトをチェックする](PLAYER.md#hudエディタお気に入りプリセット) |
| ファイルチェックとシェーダーの準備は別です | ゲームとシステムソフトウェアの準備ができて、シェーダーはまだ保留中、ゲームの設定でメッセージを確認してください。シェーダーのコンパイルを指すべきです。準備が完了したときにロック解除を再生します。 | [起動準備の状態を確認](Installation.md#5-ファイルを確認してプレイする) |
| データベースのナビゲーションは、短いウィンドウで表示されている | ゲーム設定→データベースでは、タブを押して最後のセクションリンクを集中させます。ウィンドウを絞り、フォルダーを移動します。選択したリンクはビューに滞在し、見出しは集中した行をカバーするべきではありません。 | [データベースのナビゲーション](Profiles.md#データベース内のファイルを見つける) |
| コントローラーは選択されたメニュー項目を開けます | ホーム画面では、サブメニューで設定を閉じ、クリックせずにプロファイルの上にカーソルを合わせます。トロフィーを選択するためにダウンを押します。コントローラーで確認し、戻ります。トロフィーはまだ選択する必要があります。. | [ホーム メニューとコントロール](PLAYER.md) |
| サポーターボードは、停電後に回復します | 開いた板によって、再接続して下さい。最後の有効なリストが空の場合、最初の利用可能な名前は、ボードを再開することなく表示されます。キャッシュされたリストは、停電時に表示することができます。 | [ボードのトラブルシューティング](../SUPPORT.md#サポーターボード) |
| デバイスの変更は、サウンドページに到達します | 別のページが開いている間、ヘッドセットを接続します。 サウンドに戻り、出力リストを確認します。 | [音声の問題を報告](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| テスト中にコントローラーが再接続されます | 制御では、一度テスト振動を試みて下さい。接続が変更された場合、現在のデバイスでテストが利用可能かどうかを確認します。ゲームのフィードバックとは別にテスト結果を記録します。 | [コントローラーの確認](../SUPPORT.md#コントローラーの確認) |
| ネイティブピッカーのタイトルは、インターフェイス言語に従う | 異なるインタフェース言語を選択し、ゲームまたはプロファイルピッカーを開き、キャンセルします。標準の<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsボタンとは別に、タイトルを確認してください。 | [翻訳レポート](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

開発バージョンで表示される変更は、あなたが持っているバージョンでは存在しません。以前に動作する動作が失敗した場合は、退会を報告します。既知の場合には両方の識別子を含んで下さい。 · [リグレッションを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)

## 改善を提案

1. 設定のインデックス、[ロードマップ](ROADMAP.md)、および以[前の提案](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement)を確認してください。設定は、既に別の名前の下に存在している可能性があります。 · [設定インデックス](Settings.csv)
2. マッチング提案が存在する場合は、反応を追加したり、スレッドがカバーされていないユースケースを説明したりします。更新を申し込むコメントカウントは、優先ではなく、議論を測定します。
3. それ以外の場合は、1つの機能リクエストを開きます。タスクを記述します。, それは困難になるし、解決策を検証するための一つの方法.医療履歴や個人データは必要ありません。 · [機能の要望を 1 件送信](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

<details><summary>♿ アクセシビリティの改善を提案する</summary>

プレイヤーが確認、聞いて、または何をする必要があるかという点でタスクを記述します。個人的または医療的詳細を残すことができます。

| 代わりに... | 実験可能な例を挙げる |
| --- | --- |
| 「より大きなテキストを追加」 | 「ミニマップをスケーリングせずに対話字幕を拡大しよう」 |
| 「ボタンプロンプトの改善」 | 「コントローラーを切り替えても、ホールドインジケータの横にある割り当てられたボタンを表示します。」 |

別のプロジェクトからのパブリックな例はオプションです。関連するセクションに直接リンクし、どの行動が役立つのかを説明し、変更されていないままにすべきかを言う。スクリーンショットやコピーされたアセットは必要ありません。

エリアフィールドでアクセシビリティを選択します。フォームは問題ボディでこの選択を記録します。メンテナーはアクセシビリティラベルを追加することもできます。

[エリアから探す](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [ラベル付きの報告を表示](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [変更を提案](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

導入事例 · 保存する前に長いHUDラベルをプレビュー

- **タスク** — 配置する HUD 2つのインターフェイス言語で動作するレイアウト。
- **バリア** — 短いラベルがフィットします。 長いバージョンを確認するには、言語を切り替えて同じレイアウトを再訪する必要があります。
- **成功チェック** — 保存されたレイアウトやアクティブな言語を変更することなく、長いラベルとキャンセルをプレビューできます。

この例ではリクエストを記述します。ロードマップのコミットメントではありません。

## 言語に関する問題を報告する

🌐 両方の選択を最初に点検して下さい。ランチャーおよびゲームの言語を比較して下さい · [ランチャーとゲームの言語を比較](Editions.md#どの言語設定を変更すればよいですか) · [言語に関する過去の報告を検索](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

言語やテキストの問題を使用して、誤った言葉遣い、予期しないフォールバックまたは欠落文字を使用できます。レポートを英語で書きます。影響を受けるアクションの短い説明は十分です。対話を貼り付けたり、言語ファイルをアップロードしたり、プロフィールを添付したりしないでください。 · [言語またはテキストの問題](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml)

- 正しい文言ではなく、テキストをトリミング — 解像度、UIスケール、および影響を受ける画面で[グラフィックフォーム](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)を使用してください。
- ゲーム版から流用する言語の不備 — 欠陥を出す前に、言語表を見直してください。 · [言語テーブル](Editions.md#ゲームの対応言語を調べる)
- 新しい言語 — リクエスト機能リクエストを使用して、ランチャー、オーバーレイ、ゲームコンテンツを指定します。 · [機能の要望](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[自分の報告を追跡](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [バグ報告ガイド](Reports.md) · [セキュリティポリシー](../SECURITY.md)

---

<sub>[↑ トラブルシューティングに戻る](README.md#トラブルシューティング) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
