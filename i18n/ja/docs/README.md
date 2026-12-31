# 🧭 Reclassified ガイド

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/README.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/README.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/README.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/README.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/README.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/README.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/README.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="README.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › 🧭&nbsp;ガイド</sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · ファイルとビルド手順</summary>

src にはランチャー、再コンパイラー、ランタイムのソースがあります。完全なビルドには別途依存関係とローカルファイルが必要です。ゲーム、システムソフトウェア、鍵は含まれません。

開発版 0.0.2 のビルドには、リソースとコンパイル済みの実行ファイルを含む Windows 版 0.0.1 のオリジナル ZIP も必要です。

[RecompLauncher](https://recomplauncher.com/sdk) で Reclassified 0.0.2 の **Easy Setup** を開き、ゲーム本編のフォルダーを選びます。同じ地域のアップデート 1.02 のフォルダーと、PS Vita の公式システムソフトウェア 3.74 も任意で指定できます。システムソフトウェアには、未変更の PUP ファイルか検証済みのシステムフォルダーを使います。

インポートの完了を確認してください。RecompLauncher は準備時に選択したファイルを一度だけ取り込みます。**Play** を選ぶと Reclassified が開きます。システムソフトウェアを省略した場合は、ここで追加します。シェーダーを準備してからゲームを開始します。

RecompLauncher をインストールしなくても Reclassified.exe を直接起動できます。直接起動した場合や **Skip Easy Setup** を選んだ場合は、ゲームのセットアップでファイルを手動で取り込みます。Reclassified で RecompLauncher のインストール先を指定する必要はありません。

インポートの完了を確認したら、ゲームはライブラリに保存されています。起動に元のコピーは不要です。インストール先の外にある元のゲームファイルやゲームイメージは削除できます。再インストール用のバックアップは保管してください。

Reclassified のインストールフォルダーはデータを含めて丸ごと保管してください。直接起動では `Data`、[RecompLauncher](https://recomplauncher.com/sdk) 経由では `recompdata` にデータが保存されます。プロフィールは自動で移行されません。

[RecompLauncher](https://recomplauncher.com/sdk) のカタログへの掲載は未確認です。

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

> [!NOTE]
> **2026年12月31日、<a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 向けの初版となる <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1 をリリースしました。** ゲームがなくてもプロフィールは作成できます。プレイするには、お持ちのゲーム、システムソフトウェア、シェーダーの準備が必要です。 · [リリース](https://github.com/VasyanVC/Reclassified/releases) · [最初の起動](Installation.md)<br>リポジトリのアーカイブにはソースコードとドキュメントが含まれます。実行可能なランチャーは [Releases](https://github.com/VasyanVC/Reclassified/releases) からダウンロードしてください。

| どこから始めますか？ | 次の手順 |
| --- | --- |
| 🗺️ いつプレイできるか知りたい | [各プラットフォームの対応状況](Installation.md#プラットフォーム) · [移植の順序](ROADMAP.md#プラットフォーム別の開発順序) · [テスト履歴](../CHANGELOG.md) |
| 🎮 <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 | [動作要件を確認する](Installation.md#動作環境) · [お持ちのエディションを確認する](Editions.md#ゲームの対応言語を調べる) · [チェックリストを開く](Setup.md#手持ちのエディションを選ぶ) |
| 🐞 問題が起きた | [症状を探す](../SUPPORT.md#症状別の対処法) · [既存の報告を確認](Reports.md#既存の報告を探す) · [フォームを選択](../SUPPORT.md#報告フォームを選ぶ) |

[📖 ランチャーのヘルプ](Information.md) · [🎮 セットアップ](#初回起動) · [🎛️ プレイ](#プレイヤー設定) · [🛟 ヘルプ](#トラブルシューティング) · [📊 テスト](#テスト) · [🧩 プロジェクト](#プロジェクト資料)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

| ランチャーのセクション | 関連ガイド |
| --- | --- |
| 🚀 <a href="../../../docs/guide/ja.md#01-概要と使い方">01 概要と使い方</a> | <a href="Installation.md">手持ちの <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 版の準備から初回起動まで</a> · <a href="../SUPPORT.md">サポート</a> |
| 🖥️ <a href="../../../docs/guide/ja.md#02-互換性とパフォーマンス">02 互換性とパフォーマンス</a> | <a href="Performance.md">パフォーマンスとリソース使用量</a> · <a href="ROADMAP.md">開発ロードマップ</a> |
| 📦 <a href="../../../docs/guide/ja.md#03-セットアップと起動">03 セットアップと起動</a> | <a href="Editions.md">エディションガイド</a> · <a href="Setup.md">エディション別の初回起動</a> |
| 🎮 <a href="../../../docs/guide/ja.md#04-pcゲームの設定">04 PCゲームの設定</a> | <a href="PLAYER.md">プレイヤーガイド</a> · <a href="Comparison.md">性能テストと回帰テスト</a> |
| 🎛️ <a href="../../../docs/guide/ja.md#05-ゲーム内のオーバーレイと設定">05 ゲーム内のオーバーレイと設定</a> | <a href="PLAYER.md">プレイヤーガイド</a> · <a href="../SUPPORT.md">サポート</a> |
| 👤 <a href="../../../docs/guide/ja.md#06-プロフィールと進行状況">06 プロフィールと進行状況</a> | <a href="Profiles.md">プロフィール、セーブデータ、トロフィー</a> · <a href="Reports.md">問題を報告する</a> |
| 🛠️ <a href="../../../docs/guide/ja.md#07-作者の担当作業">07 作者の担当作業</a> | <a href="Projects.md">プロジェクトガイド</a> · <a href="AI.md">AI の使用</a> |
| ⚙️ <a href="../../../docs/guide/ja.md#08-技術とデータ">08 技術とデータ</a> | <a href="TECHNOLOGY.md"><picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita から <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows へ</a> · <a href="../SECURITY.md">セキュリティポリシー</a> |
| ⚖️ <a href="../../../docs/guide/ja.md#09-権利と条件">09 権利と条件</a> | <a href="Rights.md">権利と配布</a> · <a href="../CONTRIBUTING.md">ドキュメントへの意見</a> |
| 📜 <a href="../../../docs/guide/ja.md#10-ライセンス本文と注意事項">10 ライセンス本文と注意事項</a> | <a href="Notices.md">各コンポーネントの権利表記</a> · <a href="Rights.md">権利と配布</a> |

</details>

## 初回起動

**ポータブル版 0.0.1** · 書き込み可能なフォルダーにアーカイブをすべて展開し、<code>App</code> フォルダーと同じ階層にある <code>Reclassified.exe</code> を起動します。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> のソースコードの ZIP ファイルにはランチャーは含まれていません。

📦 [インストール手順](Installation.md) · 👤 [プロフィールの移行](Profiles.md) · 🛟 [起動時のトラブル対処](../SUPPORT.md) · [動作環境](Installation.md#動作環境) · [「プレイ」を選べない場合](../SUPPORT.md#プレイを選べないのはなぜですか)

| 手元にあるもの | はじめに | 次に確認すること |
| --- | --- | --- |
| **<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 版のゲーム** | [動作環境](Installation.md#動作環境) · [タイトル ID を確認する](Installation.md#1-手持ちのゲームのエディションを確認する) | [ゲームの言語](Editions.md#ゲームの対応言語を調べる) |
| **フォルダー、PKG、アーカイブ** | [インポート方法を選択](Setup.md#インポート方法) | [エディション・バージョン別のチェックリスト](Setup.md#手持ちのエディションを選ぶ) |
| **更新ファイル** | [ゲームの更新データとシステムソフトウェアのどちらですか？](Installation.md#更新) | [システムソフトウェア](Installation.md#4-システムソフトウェアを設定する) |
| **既存のプロフィール** | [別の PC への移行](Profiles.md#別の-pc-への移行) | [ZIP ファイルを比較する](Profiles.md#インポート前に-zip-を確認する) · [進行状況を確認](Profiles.md#移行結果を確認する) |

<sub>オフラインで作業する場合は、接続中に[自分用のチェックリストを用意](Setup.md#チェックリストを-1-つにまとめる)してください。ワークフローでは選択内容だけを使い、ゲームファイルは必要ありません。</sub>

## プレイヤー設定

**設定項目を探す** · [設定一覧を検索](Settings.csv)するか、[プレイヤーガイド](PLAYER.md)を開きます。選択した言語でヘルプを読むには[ランチャー内を検索](PLAYER.md#ランチャーのガイド内を検索する)してください。

🔎 [ランチャー内の検索](PLAYER.md#ランチャーのガイド内を検索する) · [画面](PLAYER.md#画面フレームレート視野角) · [音声](PLAYER.md#音声の試聴と同期) · [操作](PLAYER.md#操作)

| 項目 | 調整する項目 | 問題がある場合 |
| --- | --- | --- |
| 🎮 入力 | [操作](PLAYER.md#操作) · [オーバーレイのショートカット](PLAYER.md#ゲーム内オーバーレイ) | [二重入力やボタン表示の誤り](../SUPPORT.md#入力の二重認識と操作ガイドの切り替わり) |
| 🖥️ 映像 | [グラフィック](PLAYER.md#グラフィックとパフォーマンス) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [HUDエディタ](PLAYER.md#hudエディタ) | [ぼやけや画面端の見切れ](../SUPPORT.md#表示の確認) |
| 🔊 サウンド | [音量](PLAYER.md#サウンドと同期) · [メニューの音楽](PLAYER.md#メニューの音楽) · [遅延補正](PLAYER.md#音声遅延の補正) | [セリフ、ムービー、音切れ](../SUPPORT.md#音声とムービー) |
| 🏆 進行状況 | [ローカルトロフィー](Profiles.md#ローカルトロフィー) · [統計データ](PLAYER.md#一部の統計が表示されない理由) | [進行状況が見つからない場合](Profiles.md#進行状況が見つからない場合) |

## トラブルシューティング

> [!IMPORTANT]
> **セーブデータが見つかりませんか？** 最後に正常に使えたバックアップはそのまま残してください。インポートやリセット、新しいゲームの開始前に、[プレイヤーとエディションを確認](Profiles.md#進行状況が見つからない場合)してください。

- **「プレイ」が選べない** → [2 つの準備項目を確認](../SUPPORT.md#プレイを選べないのはなぜですか)してください。
- **ランチャーが空白、または画面が真っ黒ですか？** → [最後に表示されたウィンドウを選んでください](../SUPPORT.md#起動時の問題と画面の暗転)。
- **問題が起きた** → [症状を選ぶ](../SUPPORT.md#症状別の対処法) · [既知の制限](Feedback.md#既知の制限と未検証の項目) · [既存の報告を探す](Reports.md#既存の報告を探す)。
- **報告の準備ができましたか？** → [報告フォームを選ぶ](../SUPPORT.md#報告フォームを選ぶ) · [修正結果を確認する](Reports.md#報告された修正を検証する)。
- **質問や提案がありますか？** → [ディスカッションを選ぶ](Community.md#投稿先を選ぶ) · [変更を提案します](Feedback.md#改善を提案)。

## テスト

*パッケージの検証、[起動テスト](Editions.md#起動テスト)、ミッション中の短時間の計測、全編の通しプレイでは、それぞれ確認できることが異なります。*

| 質問 | 根拠 | 自分で試してみる |
| --- | --- | --- |
| **どのエディションを検証しましたか？** | [互換性の検証記録](Compatibility.csv) · [記録の見方](Editions.md#結果の読み方) | [テスト結果を共有](Community.md#互換性テストの結果を共有する) |
| **どの程度の速度で動作しましたか？** | [条件別のテスト結果](Performance.md#テストの選択) · [フレームデータ](Campaign.csv) · [フレーム時間のグラフ](Campaign.svg) | [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub で 2 回のテスト結果を比較](Comparison.md#github-で計算する) |
| **何が変わりましたか？** | [テスト履歴](../CHANGELOG.md) · [確認すべき変更点](Feedback.md#最近の改善点の確認) | [リグレッションの有無を確認](Comparison.md#以前のバージョンで動作していた機能に問題が生じた場合) |

## プロジェクト資料

- **開発** · [ロードマップ](ROADMAP.md) · [貢献する方法](../CONTRIBUTING.md) · [セキュリティポリシー](../SECURITY.md)
- **テクノロジー** · [起動の流れ](TECHNOLOGY.md#起動の流れ) · [ランタイムとグラフィック](TECHNOLOGY.md#プレイ中) · [用語集](TECHNOLOGY.md#用語集)
- **開発者とツール** · [開発者](Projects.md#開発者) · [クレジット](Projects.md#クレジット) · [支援者一覧](Projects.md#支援者一覧) · [関連プロジェクト](Projects.md#他のプロジェクトでの取り組み) · [AI の使用](AI.md)
- **配布** · [権利とライセンス](Rights.md) · [各コンポーネントの権利表記](Notices.md) · [ローカルデータとネットワークアクセス](TECHNOLOGY.md#ローカルデータとネットワークアクセス)
- **プライバシーとアップデート** · [アカウントとローカルデータ](../SUPPORT.md#アカウントプライバシーローカルデータ) · [外部への通信](../SUPPORT.md#更新ダウンロード外部サイト) · [ファイルを検証](../SUPPORT.md#証明書デジタル署名ファイル検証)

<sub>[↑ 初回起動に戻る](#初回起動) · [ドキュメントの誤りを報告](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [リポジトリの概要](../README.md#はじめに)</sub>
