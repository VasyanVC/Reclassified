# AI の使用

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/AI.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/AI.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/AI.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/AI.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/AI.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/AI.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/AI.md) **[<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](AI.md)**

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#はじめに) › [ガイド一覧](README.md) › [🧩 プロジェクト資料](README.md#プロジェクト資料)</sub>

[<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC)はAIの援助と<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedを開発します。<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM(<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode)は、技術基盤の確立を支援しました。<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek(<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode)は、テストと改善に関する最も継続的なサポートを提供しました。<picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT(<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex)は、個々のタスクにも役立ちます。開発者は、変更をレビューし、リリース決定を下します。

## ツールと役割分担

| ツール | 使い方 | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubの開発者 |
| --- | --- | --- |
| [ZCode](https://zcode.z.ai/en)による[<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) | アーキテクチャを設計し、モジュールがどのように相互作用するかを定義し、コアコードを書くのを助けました。 | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai · @zai-org](https://github.com/zai-org) |
| [OpenCode](https://opencode.ai/docs/)による[<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) | バグの再現と修正、変更のテスト、パフォーマンスの改善、機能の統合、インターフェイスの改良を支援しました。 | [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek · @deepseek-ai](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | バージョンログ解析、対象となるコード修正、統合、パフォーマンスチェック、およびレグレッションのインターフェイスをテストする追加のヘルプを提供します。 | [<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex 代理店](https://github.com/codex) · [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex のリポジトリ](https://github.com/openai/codex) |

表は、ランチャーの情報パネルで文書化されたツールを識別します。<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLMと<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeekの正確なバージョンは、すべてのタスクのために記録されていない。リンクはプロバイダと<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codexプロジェクトを識別します。これらは、パートナーシップや決裁を阻害しません。

## 貢献内容の確認方法

| 募集職種 | はじめに |
| --- | --- |
| 特定の変更を書いた人 | [コミット履歴](https://github.com/VasyanVC/Reclassified/commits/main/)を開き、変更を選択して、その作成者とリンクされた共著者を確認します。 |
| 誰がrecompilerを開発したのか | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](Projects.md#project-nativ-の貢献者)とポートの背後にある上流作業のためのその貢献者を参照してください。 |
| どのツールが変更に役立ちましたか | プルリクエストのソースとAIのヘルプセクションをチェックして、ツール、影響を受けたファイル、検証手順を確認します。 |

プロバイダープロファイルは、ツールの背後にある組織を識別します。コミットクレジットは特定の変更で作業を識別します。[完全なクレジット](Projects.md#クレジット)は、このリポジトリの外に起こった研究と上流の作業もカバーします。

## PC で動作するもの

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativツールチェーン](TECHNOLOGY.md)は、ゲームの指示を前もって翻訳します。ネイティブコンパイラバージョンの<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows実行可能。起動時に、<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は、お使いのエディションのランタイムを選択し、ローカルプロファイルをロードします。AIアカウント、モデルダウンロード、サブスクリプション、APIキーは再生する必要はありません。

ランチャーは、これらのAIプロバイダに入力、プロファイル、保存、またはトロフィーレコードを送信しません。サポーターリスト、ファームウェアのダウンロード、リリースチェック、外部トロフィーガイドは、[ネットワークの動作](TECHNOLOGY.md#ローカルデータとネットワークアクセス)を分離しています。

## テストに関する記述の読み方

[📦 パッケージチェック](Editions.md#結果の読み方) · [🎮 ゲームプレイマイルストーン](Community.md#どのテスト段階を選べばよいですか) · [📊 測定された性能](Performance.md#テストの選択)

モデルからの提案は変更のための開始点です。プロジェクトは異なる質問のための別の証拠を記録します。

| 質問 | 根拠 |
| --- | --- |
| パッケージには、意図したランタイムが含まれていますか? | [エディションチェック](Editions.md#結果の読み方) |
| ゲームはミッションに達しましたか? | [記録されたゲームプレイテスト](../CHANGELOG.md#テスト結果) |
| CPUまたはメモリ使用で何が変更されるか? | [測定条件と制限](Performance.md#オーバーレイによる負荷) |
| まだ検証されていないものはありますか? | [開発ロードマップ](ROADMAP.md) |

## AI を活用してプロジェクトに貢献する

ツールを材料的に貢献していれば、ツール、影響を受けたファイル、および実行したチェックを記述してください。再使用材料のための上流の源を識別して下さい。パブリックレポートやプロンプトからゲームファイル、ファームウェア、キー、プライベートログ、個人情報を保持します。

バージョンが不明な場合は、ツールの名前をつけて、バージョンを未指定のままにします。変更が紙にのみレビューされている場合は、そう言ってください。プルテンプレートのリクエストには、この情報のためのスペースが含まれます。 · [プル テンプレート リクエスト](../../../.github/PULL_REQUEST_TEMPLATE.md)

[権利と配布](Rights.md) · [開発者のクレジット](Projects.md#クレジット) · [はじめに](../README.md#はじめに)

<details open><summary><strong>📝 ランチャーからの開発ノート</strong></summary>

#### 開発に使用した AI ツール

<p><a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> ( <a href="https://zcode.z.ai/en"><picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a>).<a href="https://z.ai/">Z.ai</a>の<a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM</a>を<a href="https://zcode.z.ai/en"><picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a>で使用し、<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>のアーキテクチャを設計し、プロジェクトのコアコードを書きます。各モジュールが何をするか、モジュールのやりとり方法、データがその間に流れているかを定義しました。</p>

<p><a href="https://www.deepseek.com/"><picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> ( <a href="https://opencode.ai/docs/"><picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a>).<a href="https://opencode.ai/docs/">OpenCode</a>の<a href="https://www.deepseek.com/"><picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a>は<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>のテストおよび精製のための私の主要な用具でした。バグを再現したり、原因を特定したり、修正したり、パフォーマンスを改善したり、新機能を統合したりするために使用しました。また、ランチャーのレイアウト、ナビゲーション、制御を改良するために使用しました。</p>

<p><a href="https://chatgpt.com/"><picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT</a> ( <a href="https://openai.com/codex/"><picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex</a>).<a href="https://openai.com/"><picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI</a> の <a href="https://openai.com/codex/"><picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex</a> はほかのツールほど頻繁には使わず、ビルドログの確認、コードの部分的な修正、新機能が従来の操作手順や画面に与える影響の確認といった個別の作業に活用しました。</p>

<p>これらの役割は重複します。 彼らは私のワークフローを記述し、個々のコードの行の権限を割り当てません。</p>

<p><strong>データおよびアクセス。</strong> プレイには AI モデル、API キー、これらのサービスのアカウントは不要です。ランチャーはコントローラー入力、プロフィール、セーブデータ、統計を各サービスに送信しません。作者による開発ツールの利用には各提供元の規約が適用されます。提供元の名前の記載は、プロジェクトの公開への関与や推奨を意味しません。</p>
</details>

---

<sub>[↑ プロジェクト資料に戻る](README.md#プロジェクト資料) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
