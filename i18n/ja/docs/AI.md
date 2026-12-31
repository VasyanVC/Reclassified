# AI の使用

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/AI.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/AI.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/AI.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/AI.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/AI.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/AI.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/AI.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="AI.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#プロジェクト資料">🧩 プロジェクト資料</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 🛠️ **<a href="../../../docs/guide/ja.md#07-作者の担当作業">07 作者の担当作業</a>** — <a href="../../../docs/guide/ja.md#作者の担当作業">作者の担当作業</a>
- ⚙️ **<a href="../../../docs/guide/ja.md#08-技術とデータ">08 技術とデータ</a>** — <a href="../../../docs/guide/ja.md#コードの出所と開発ツール">コードの出所と開発ツール</a>
- ⚖️ **<a href="../../../docs/guide/ja.md#09-権利と条件">09 権利と条件</a>** — <a href="../../../docs/guide/ja.md#開発に使用した-ai-ツール">開発に使用した AI ツール</a>

</details>

[<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) は AI の支援を受けて <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified を開発しています。技術基盤の構築には <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM（<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode）を使い、その後のテストと改良には主に <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek（<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode）を活用しました。個別の作業には <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT（<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex）も使いました。変更内容を確認し、リリースを判断するのは開発者です。

## ツールと役割分担

| ツール | 用途 | 開発元の <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) で使用した [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) | アーキテクチャの設計、モジュール間の連携方法の決定、中核となるコードの作成を支援しました。 | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai · @zai-org](https://github.com/zai-org) |
| [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) で使用した [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) | 不具合の再現と修正、変更のテスト、性能の向上、機能の統合、インターフェースの改良を支援しました。 | [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek · @deepseek-ai](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | ビルドログの分析、コードの部分的な修正、統合、性能の確認、インターフェースの回帰テストを補助しました。 | [<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex エージェント](https://github.com/codex) · [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex のリポジトリ](https://github.com/openai/codex) |

この表にはランチャーの「情報」に記載されたツールを掲載しています。<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM と <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek の正確なバージョンは、すべての作業について記録しているわけではありません。リンク先は各ツールの提供元と <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex プロジェクトです。提携や推奨を意味するものではありません。

## 貢献内容の確認方法

| 調べたいこと | はじめに |
| --- | --- |
| 特定の変更を行った人 | [コミット履歴](https://github.com/VasyanVC/Reclassified/commits/main/)で該当する変更を選ぶと、作成者と、登録されていれば共同作成者を確認できます。 |
| 再コンパイラの開発者 | 移植の基盤となった作業については [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ とその貢献者](Projects.md#project-nativ-の貢献者)をご覧ください。 |
| 変更に利用したツール | プルリクエストの「Sources and AI assistance」で使用ツール、対象ファイル、検証手順を確認します。 |

提供元のプロフィールではツールを提供する組織を、コミットのクレジットでは特定の変更に関わった人を確認できます。[クレジット一覧](Projects.md#クレジット)には、このリポジトリの外で行われた調査や、基盤となるプロジェクトでの作業も含まれます。

## PC で動作するもの

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ のツールチェーン](TECHNOLOGY.md)がゲームの命令を事前に変換し、ネイティブコンパイラが <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 用実行ファイルを生成します。起動時に <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified はエディションに合うランタイムを選び、ローカルプロフィールを読み込みます。プレイに AI サービスのアカウント、モデルのダウンロード、サブスクリプション、API キーは不要です。

ランチャーは操作入力、プロフィール、セーブデータ、トロフィーの記録をこれらの AI サービスに送信しません。支援者一覧、ファームウェアのダウンロード、リリース確認、外部トロフィーガイドの[ネットワーク通信](TECHNOLOGY.md#ローカルデータとネットワークアクセス)については別途説明しています。

## テストに関する記述の読み方

[📦 パッケージの検証](Editions.md#結果の読み方) · [🎮 ゲーム内の到達地点](Community.md#どのテスト段階を選べばよいですか) · [📊 性能の実測値](Performance.md#テストの選択)

AI モデルの提案は変更を検討する際の出発点です。このプロジェクトでは、確認したい項目ごとに検証結果を記録しています。

| 質問 | 根拠 |
| --- | --- |
| パッケージに予定どおりのランタイムが含まれていますか？ | [エディション別の検証](Editions.md#結果の読み方) |
| ミッションまで進めましたか？ | [プレイテストの記録](../CHANGELOG.md#テスト結果) |
| CPU 使用率やメモリ使用量はどう変わりましたか？ | [測定条件と制限](Performance.md#オーバーレイによる負荷) |
| 未検証の項目は何ですか？ | [開発ロードマップ](ROADMAP.md) |

## AI を活用してプロジェクトに貢献する

作業にツールが大きく役立った場合は、ツール名、対象ファイル、実施した確認内容を説明してください。再利用した素材は出典を明記します。公開する報告やプロンプトには、ゲームファイル、ファームウェア、キー、非公開のログ、個人情報を含めないでください。

バージョンが不明な場合はツール名だけを記載し、バージョン欄は空白にしてください。実行せずに内容を確認しただけの場合は、その旨を明記してください。[プルリクエストのテンプレート](../../../.github/PULL_REQUEST_TEMPLATE.md)に記入欄があります。

[権利と配布](Rights.md) · [開発者のクレジット](Projects.md#クレジット) · [はじめに](../README.md#はじめに)

<details open><summary><strong>📝 ランチャーに掲載された開発メモ</strong></summary>

#### 開発に使用した AI ツール

<p><a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> ( <a href="https://zcode.z.ai/en"><picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a>). <a href="https://zcode.z.ai/en"><picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a> で <a href="https://z.ai/">Z.ai</a> の <a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> を使い、<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> のアーキテクチャを設計し、プロジェクトの中核となるコードを書きました。各モジュールの役割や連携方法、データの流れを定めました。</p>

<p><a href="https://www.deepseek.com/"><picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> ( <a href="https://opencode.ai/docs/"><picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a>). <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> のテストと改良には主に <a href="https://opencode.ai/docs/"><picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a> で <a href="https://www.deepseek.com/"><picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> を使いました。不具合の再現、原因の特定と修正、パフォーマンスの改善、新機能の統合に活用しました。ランチャーのデザインや画面遷移、操作部の動作も見直しました。</p>

<p><a href="https://chatgpt.com/"><picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT</a> ( <a href="https://openai.com/codex/"><picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex</a>). <a href="https://openai.com/"><picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI</a> の <a href="https://openai.com/codex/"><picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex</a> はほかのツールほど頻繁には使わず、ビルドログの確認、コードの部分的な修正、新機能が従来の操作手順や画面に与える影響の確認といった個別の作業に活用しました。</p>

<p>各ツールの役割には重なる部分があります。これは私の作業方法の説明であり、コードの各行の著作者を示すものではありません。</p>

<p><strong>データおよびアクセス。</strong> プレイには AI モデル、API キー、これらのサービスのアカウントは不要です。ランチャーはコントローラー入力、プロフィール、セーブデータ、統計を各サービスに送信しません。作者による開発ツールの利用には各提供元の規約が適用されます。提供元の名前を記載していても、その提供元がプロジェクトの公開に関与したり、プロジェクトを推奨したりしているわけではありません。</p>
</details>

---

<sub>[↑ プロジェクト資料に戻る](README.md#プロジェクト資料) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
