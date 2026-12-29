# プロジェクトガイド

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Projects.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Projects.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Projects.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Projects.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Projects.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Projects.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Projects.md) **[<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](Projects.md)**

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#はじめに) › [ガイド一覧](README.md) › [🧩 プロジェクト資料](README.md#プロジェクト資料)</sub>

[🧩 各コンポーネントの権利表記](Notices.md) · [📜 ライセンス](Rights.md) · [👥 クレジット](#クレジット) · [AI による支援](AI.md)

## Reclassified が使用する技術

| プロジェクト | プロフィール |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | 静的翻訳と実行時間は、このゲームで使用される<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaサービスを提供します。 |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) と [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | 生成されたCとホストランタイムを<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsにコンパイルします。 |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR再構築と<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CASはグラフィックメニューでシャープニングします。 · [FSR による映像の再構成](PLAYER.md#amd-fsr) |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL)と[<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | 現在のPCターゲットのウィンドウ、装置およびグラフィックの統合。 |

ライセンスの詳細については、コンポーネントの通知を参照してください。このプロジェクトは、[<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC)によって独立して維持されます。 · [各コンポーネントの権利表記](../../../docs/NOTICES.txt)

## 他のプロジェクトでの取り組み

これらの参照は他の実装を記述します。ここにプロジェクトをリストすることは、コード、互換性、終了、または所属を暗黙的に共有しません。

| 質問 | さらなる読書 |
| --- | --- |
| 静的なrecompilerのハンドル制御の流れはいかにしますか。 | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) と [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) は異なるプロセッサー用のドキュメント翻訳です。 |
| ゲームポートは、これらのツールを使用するにはどうすればよいですか? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp)は<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recompを使用しています。[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp)は<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDKを使用します。 |
| 翻訳されたプログラムがランタイムが必要なのはなぜですか? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime)と[<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk)はランタイムとプラットフォームの統合を示しています。 |
| GPUプログラムを別々に扱うのはなぜですか? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp)は<picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360用のグラフィック翻訳ツールを文書化します。 <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedは<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaグラフィックパスを使用します。 |
| ゲーム固有の<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vitaプロジェクト文書は何ですか? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta)、[<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata)、[<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp)は、独自のセットアップ、制御、ステータスを記述します。このゲームの[<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedインストールガイド](Installation.md)に従ってください。 |
| 複数のタイトルエミュレータレポートの互換性は? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K)、[<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2)、[<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3)は、さまざまなゲームやシステムに関するサポートを整理します。 |
| 分析ツールや保存プロジェクトを探索できる場所は? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra)はリバースエンジニアリングツールを提供しています。素晴らしいゲームデコンピレーションと素晴らしいデコンプゲームインデックス独立したプロジェクト。 · [素晴らしいゲーム解禁](https://github.com/CharlotteCross1998/awesome-game-decompilations) · [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) |

## 手法の比較

静的な recompilation は演劇の前に機械指示を翻訳します。Decompilationは分析のためのより高いレベルの表現を回復します。エミュレーションは、元のハードウェアまたはソフトウェア環境から期待される動作を提供します。プロジェクトは、これらの技術を組み合わせることができます。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedは、ゲームが使用するシステムサービスの実装と翻訳されたゲームロジックを実行します。

[README に戻る](../README.md#はじめに) · [テクニカルガイドを読む](TECHNOLOGY.md)

<details open><summary><strong>🔎 開発中のその他のプロジェクト</strong></summary>

#### 調査したプロジェクトの比較

<p><strong>静的再コンパイル。</strong> <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>、<a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>、<a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>、<a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a>、<a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> の資料では、機械語の変換、シェーダーの処理、異なるプラットフォームやデータ形式に対応してプログラムを実行するためのさまざまな手法が紹介されています。</p>

<p><strong>ユーザーが用意するデータ。</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>、<a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a>、<a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> では、対応するゲームを用意する必要があることを説明しています。<a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> と <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> では利用者がゲームデータを用意する手順を紹介しています。いずれも設定ガイドの参考例です。配布物ごとに内容物の一覧を作成する必要があります。</p>

<p><strong>これらの参照の意味。</strong> 資料を参照しても、コードの採用、提携、他のプロジェクトのライセンスの <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified への適用を意味するわけではありません。実際に使用した依存関係は別途記載しています。各プロジェクトの除外素材に関する説明は、その配布物だけに適用されます。</p>

#### 調査した再コンパイラと SDK

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> と <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. このバージョンは <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ を基盤としています。別のプロジェクト <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp ではバイナリ解析、<a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> から C への変換、ランタイムライブラリについて説明しています。リポジトリ間でツール名が似ていても、ファイルの出所を証明するものではありません。クレジットは実際に使用したソースに基づいています。</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> と <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>。 <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue の資料では <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> 向けプロジェクトのツールとランタイム対応を説明し、<a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a> をクレジットに記載しています。<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled は Windows x64 向けに <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC のコードを C++ に変換する手法を説明し、独自のコードと依存ライブラリのライセンスを区別しています。両プロジェクトは設計とクレジット表記の参考にしました。</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> とサポートライブラリ。 ヘッダーファイル、関数識別子、サンプルプログラムは用途が異なります。<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ は数値 ID と名前の対応情報の出典として <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK の識別子データベースを挙げています。これによりメーカーのシステムソフトウェアの実装に対する権利が与えられるわけではありません。</p>
</details>

## 開発者

独立した開発者である[<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC)です。私はロシア連邦/クリメア共和国/<picture><img src="../../../docs/marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt="Coat of arms of Sevastopol"/></picture>&nbsp;Sevastopolの英雄都市に住んでいます。20歳から35歳まで。エコノミスト・ファイナンススペシャリストとして訓練しました。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedは私の最初のプロジェクトです。元のプラットフォームに関係なく、自分が好きなゲームを再生できるようにしたいです。だからこそ、ゲームをアクセス可能に保つためのオープンな開発を支援しています。<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windowsポートで動作し、ランチャーを設計し、各バージョン前の変更を見直します。

[著作権](Rights.md#共有とクレジット表記)を尊重します。私にとっては、材料を合法的に使用し、作成者を信用し、ライセンス条件に従うことを意味します。ゲームは、クリエイターの権利を侵害しないように、よりアクセスしやすいようにします。

私は独立してこの非商用プロジェクトを実行します。私はAIツールを使用して、目標を設定し、結果を確認し、どのような変更が含まれているかを決定します。配布の準備ができたら、<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubにバージョンを公開する予定です。<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boostyのサポートは任意です。 · [AI ツール](AI.md#開発に使用した-ai-ツール)

[私の <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty ページ](https://boosty.to/vasyanvc) · [サポーターボード](#サポーターボード) · [GitHub 上の <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](https://github.com/VasyanVC/Reclassified)

## クレジット

| プロジェクトやツール | <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedでの役割 | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub プロフィール |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | プロジェクトの方向、ゲームの適応、ランチャー、インターフェイスおよびテスト | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | 静的なrecompilerおよびランタイム | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [貢献者](#project-nativ-の貢献者) |
| [ZCode](https://zcode.z.ai/en)による[<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) | コアの実装、アーキテクチャ、モジュールの境界 | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| [OpenCode](https://opencode.ai/docs/)による[<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) | テスト、バグ修正、パフォーマンス、機能の統合およびインターフェイスの設計による第一次援助 | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | バージョンログを見直し、ターゲティングされた修正とパフォーマンス、ワークフロー、およびレグレッションのためのインターフェイスをチェックする追加のヘルプ | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex のリポジトリ](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVCは<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedを維持し、リリース決定を行います。最後の3つのエントリは開発ツールです。再生にはAIアカウントやAPIキーは必要ありません。AIの使い方 · [AI の活用方法](AI.md#ツールと役割分担)

<details><summary>これらのクレジットの背後にある作業を探索する</summary>

| 変更点は? | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubの歴史 |
| --- | --- |
| プロジェクトの概要とステータス | [README の変更履歴](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| 測定結果 | [パフォーマンスガイドのリビジョン](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| 著書・著書 | [クレジットの変更履歴](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| アップストリームのrecompilerとランタイム | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ のコミット](https://github.com/TheLostPantheon/nativ/commits/main/) |

最初の3つのリンクは、このリポジトリのドキュメントを追跡します。アップストリームの変更は、<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassifiedバージョンに達するために時間がかかる場合があります。

</details>

### Project Nativ の貢献者

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon)は<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativを開発します。そのコントリビューターリストは、上流で使用されるコード、研究、またはアイデアのために、次の人々をクレジットします。 · [貢献者一覧](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md)

- [Tzeentchnet](https://github.com/Tzeentchnet) — <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ファームウェアのレポーティング、バージョンのドキュメンテーション、グラフィック分析。
- [Luufen](https://github.com/Luufen) — ランタイムバージョンキャッシュ、オーディオデコードおよび命令処理。
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — パレット化されたテクスチャのサポート。
- [nckstwrt](https://github.com/nckstwrt) — decompression の後のキュードの読み込みの修正。

[ソースのリビジョン](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ のライセンス表記](../../../docs/NOTICES.txt#L30) · [クレジット修正を提案する](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### プロジェクトの背景と経緯

<details open><summary><strong>👥 作者の単語における開発の役割</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — プロジェクトの方針を定め、原作のどの機能を PC 版に残すかを決めています。</p>

<p><strong>Game Producer</strong> — 開発の節目を定め、プレイヤーの意見に優先順位を付け、各アップデートに含める変更を決めています。</p>

<p><strong>Visual Designer</strong> — ビジュアルデザイン、ロゴ、文字のスタイル、ウィンドウのアニメーションを制作しています。</p>

<p><strong>UI/UX Designer</strong> — 画面の移動や検索の仕組みと、ウィンドウの大きさに合わせて変化する設定画面を設計しています。</p>

<p><strong>UI Programmer</strong> — パネルの切り替え、コントローラーでのフォーカス移動、次回の起動時にも設定を引き継ぐ仕組みを実装しています。</p>

<p><strong>Launcher Developer</strong> — 初期設定、エディションの確認、データベース、プロフィール移行機能を開発しています。</p>

<p><strong>Tools Engineer</strong> — フレームの比較、素材の確認、ビルドの問題の診断に使うツールを開発しています。</p>

<p><strong>HUD Programmer</strong> — HUD エディターを開発し、カウンター、操作ガイド、ボタンアイコンの大きさ、基準位置、整列方法を調整しています。</p>

<p><strong>PC Port Engineer</strong> — <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ のランタイムをランチャーに統合し、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 でゲームを起動できるよう調整しています。</p>

<p><strong>Graphics Programmer</strong> — 描画解像度と視野角の設定や、変更前後の画像を比較するプレビューを実装しています。</p>

<p><strong>Rendering Engineer</strong> — 解像度を変えて、<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan の描画結果、影の表示、HUD の合成を確認しています。</p>

<p><strong>Technical Artist</strong> — 原作のプレイ映像と照明、色、明るさを比較し、ガンマ値や影の細部を調整しています。</p>

<p><strong>Shader Programmer</strong> — シェーダーによる画像処理を調整し、動きのある場面でアンチエイリアシング、シャープネス、色補正の効果を確認しています。</p>

<p><strong>Performance Engineer</strong> — フレーム時間を分析し、シェーダーの準備処理を最適化して、パフォーマンスの監視機能を設定しています。</p>

<p><strong>Input Programmer</strong> — マウス、キーボード、コントローラーからの入力、操作の割り当て変更、振動機能を実装しています。</p>

<p><strong>Gameplay Programmer</strong> — キャラクターの姿勢を切り替える操作、トレーニング設定、ゲームプレイを変更する内蔵機能を実装しています。</p>

<p><strong>Systems Designer</strong> — 練習設定がゲームの進行に与える影響と、プレイヤーのプロフィールに保存する成績を決めています。</p>

<p><strong>Audio Programmer</strong> — セリフ、音楽、効果音の音量を個別に調整する機能と、メニューでの試聴機能を実装しています。</p>

<p><strong>Localization Specialist</strong> — ランチャーのテキストを翻訳し、メニューや操作ガイドの表示範囲に収まるか確認しています。</p>

<p><strong>Technical Writer</strong> — 初期設定やプロフィール復旧の手順、各設定の説明、ライセンスに関する注意事項を執筆しています。</p>

<p><strong>QA Tester</strong> — 「作戦」「タイムトライアル」「敵部隊」をテストしています。報告された問題を再現し、修正の効果を確認しています。</p>

<p><strong>QA Automation Engineer</strong> — 言語やウィンドウサイズを変えながらランチャーを自動テストし、記録したフレームを再生して回帰テストを行っています。</p>

<p><strong>Build Engineer</strong> — <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 用のランタイムとランチャーをビルドし、パッケージの内容とファイルのハッシュ値を確認しています。</p>

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>チームは、静的再生技術を開発しました。オリジナルゲームとアセットクレジットの<a href="Rights.md#クレジット権利ライセンス">権利と条件</a>を参照してください。</p>
</details>

PlayStation Vita のための<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified - 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### ライブラリと画像素材

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/)、[<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/)、[<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — ホストグラフィックス、プラットフォーム、コンパイラテクノロジー

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

親愛なるImGui(オコーン) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) · [ocornut](https://github.com/ocornut) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) は、 · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) (Thealexbarney), キプロス · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa)(イリク) · [iryoku](https://github.com/iryoku) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb)(ノス) · [nothings](https://github.com/nothings)

[ライセンステキストとコンポーネントの通知](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 プロジェクトのゴール、メンテナンス、自主サポート</strong></summary>

#### プロジェクトの目的と配布条件

<p><strong>目的。</strong> ランチャーでファイルを準備し、プロフィールを選択して、保存した設定でゲームを起動できます。1 台の PC を複数人で使う場合は、プレイヤーごとにプロフィールを作ると、セーブデータや操作設定を分けて管理できます。</p>

<p><strong>配布条件。</strong> 各コンポーネントの利用、改変、配布にはそれぞれのライセンスが適用されます。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified の無償配布方針によって、各ライセンスが認める権利に新たな制限が加わることはありません。</p>

<p>このビルドで起動できるのは <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a> のみです。ランチャーはエディションとバージョンに合ったランタイムを選びます。ランタイムは必須ファイルの <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> を既知の値と照合します。フォルダー名を変更しても内容は変わらず、不一致の場合は起動できません。</p>

#### プロジェクトのメンテナンスとアップデート

<p><strong>作者の役割。</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> はこのゲーム向けの調整、ランチャーの画面、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 設定との連携を担当しています。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> を基盤としています。リリースに関する判断はそれぞれのプロジェクトが独自に行います。</p>

<p><strong>バージョンによる違い。</strong> 操作方法、HUD の配置、グラフィックス設定、データの準備手順は、原作や <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ を使った他のビルドと異なる場合があります。他のビルド向けの手順では、フォルダー、コマンド、設定形式が異なることがあります。</p>

<p><strong>リリースの手順。</strong><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified 著者は変更を選択し、互換性をチェックし、公開するときに決定します。アップストリームの変更は自動的に組み込まれていません。アップグレード前に、インストールしたバージョンをプロファイルメニューで確認し、リリースノートを読み込み、プロファイルをエクスポートします。Launcherの更新とゲームパッチは別々に配布されます。</p>

#### 作者への任意の支援

<p>サポートは任意です。ブラウザで<a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>にアクセスして、一回限りのコントリビューションを購読または作成します。また、ランチャーのホーム画面や情報でリンクやQRコードを使うこともできます。貢献する前に、クリエイターが<a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>であることを確認してください。</p>

<p><strong>利用条件の公平性。</strong> 支援の有無にかかわらず、アプリや各機能、アップデートを利用できます。支援によってゲームの権利や優先サポートが得られるわけではなく、機能の実装も保証されません。</p>

<p><strong>支払い。</strong> ランチャーは支払いを受け付けず、決済情報の入力も求めません。送金前に受取人、手数料、返金規定、決済サービスのプライバシー条件を確認してください。慈善寄付としての扱いや税制上の優遇は保証されません。法的な扱いは状況と適用法によって異なります。</p>
</details>


## サポーターボード

ホーム画面はプレビューを表示します。名前が利用可能になると、ニックネームを検索したり、グループにジャンプしたりするためにリストを拡大します。コンパクトなウィンドウで、サポーターボードを開きます。<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty QRコードを拡大できます。更新が終了したら、拡大されたコードと拡張されたボードを閉じて表示します。

| セクション | 何が表示されるか |
| --- | --- |
| ₽ **ワンタイム寄付** | rublesのニックネームと量。 リストは、量に関係なく、ニックネームで注文されます。 |
| 🎖️ **サブスクリプション** | マーシャル、一般、船長、サージェント、プライベート、その順序で。各グループは、サブスクリプション価格なしでニックネームをリストします。空のグループが非表示に滞在します。 |

0〜9で始まる名前が最初に現れ、A–Zまたはa–zから始まる名前で、他のすべての名前が現れます。各グループ内では、自然に数字を並べ替えるので、2Foxは12Foxの前に来ます。

公開サポーターリストを手動で更新します。支払いは、自動的に名前を追加しません。ランチャーは、ホーム画面上のリストを確認し、キャッシュされたコピーをオフラインで表示できます。詳しくは、[ネットワークアクセス](TECHNOLOGY.md#ローカルデータとネットワークアクセス)と[トラブルシューティング](../SUPPORT.md#サポーターボード)を参照してください。公的なレポートから支払いの詳細と領収書を保管してください。 · [支援者の公開リスト](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[正式ロゴタイプ](../../../docs/reclassified-wordmark.svg) · [短縮版ロゴ](../../../docs/reclassified-app-icon.svg) · [先頭に戻る](../README.md#はじめに)

---

<sub>[↑ プロジェクト資料に戻る](README.md#プロジェクト資料) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
