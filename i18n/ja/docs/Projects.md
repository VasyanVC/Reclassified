# プロジェクトガイド

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Projects.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Projects.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Projects.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Projects.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Projects.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Projects.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Projects.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Projects.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#はじめに"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;ガイド一覧</a> › <a href="README.md#プロジェクト資料">🧩 プロジェクト資料</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [ソースコードとビルド手順](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>ランチャーの関連項目</strong></summary>

ランチャーの情報画面でセクションを選ぶか、下のリンクから同じ項目をこのページで確認できます。

- 📦 **<a href="../../../docs/guide/ja.md#03-セットアップと起動">03 セットアップと起動</a>** — <a href="../../../docs/guide/ja.md#作者への任意の支援">作者への任意の支援</a>
- 🛠️ **<a href="../../../docs/guide/ja.md#07-作者の担当作業">07 作者の担当作業</a>** — <a href="../../../docs/guide/ja.md#作者の担当作業">作者の担当作業</a>
- ⚙️ **<a href="../../../docs/guide/ja.md#08-技術とデータ">08 技術とデータ</a>** — <a href="../../../docs/guide/ja.md#調査したプロジェクトの比較">調査したプロジェクトの比較</a> · <a href="../../../docs/guide/ja.md#調査した再コンパイラと-sdk">調査した再コンパイラと SDK</a>

</details>

[🧩 各コンポーネントの権利表記](Notices.md) · [📜 ライセンス](Rights.md) · [👥 クレジット](#クレジット) · [AI による支援](AI.md)

## Reclassified が使用する技術

| プロジェクト | 役割 |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | 機械語の静的変換と、このゲームが利用する <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita のシステムサービスを提供するランタイム。 |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) と [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | 生成した C コードとホスト側のランタイムを <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 向けにコンパイルします。 |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | グラフィックメニューで設定できる [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR による映像の再構成](PLAYER.md#amd-fsr)と <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS によるシャープネス処理。 |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) と [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | 現在対象としている PC 環境でのウィンドウ、機器、描画処理の統合。 |

ライセンスの詳細は、[各コンポーネントの権利表記](../../../docs/NOTICES.txt)を参照してください。このプロジェクトは [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) が独立して管理しています。

## 他のプロジェクトでの取り組み

ここでは他のプロジェクトの実装例を紹介します。掲載はコードの共有、互換性、推奨、提携を意味しません。

| 質問 | 参考資料 |
| --- | --- |
| 静的再コンパイラは制御フローをどう扱いますか？ | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) と [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) の資料では、それぞれ異なるプロセッサ向けの命令の変換について説明しています。 |
| ゲームの移植にこれらのツールはどう使われていますか？ | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) は <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp を、[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) は <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK を使用しています。 |
| 変換後のプログラムになぜランタイムが必要ですか？ | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) と [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) が、ランタイムとプラットフォームの統合例です。 |
| GPU 用プログラムを別に扱うのはなぜですか？ | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) の資料では <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360 向けの描画コード変換ツールを紹介しています。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita の描画処理に対応しています。 |
| 特定の <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita タイトルを対象とするプロジェクトには、どんな資料がありますか？ | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta)、[<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata)、[<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) は、それぞれのセットアップ方法、操作、開発状況を紹介しています。このゲームには [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified のインストールガイド](Installation.md)をお使いください。 |
| 複数のタイトルに対応するエミュレーターは、互換性をどう報告していますか？ | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K)、[<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2)、[<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) は、それぞれの対象機種とゲームに応じて対応状況を整理しています。 |
| 解析ツールやゲーム保存プロジェクトはどこで探せますか？ | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) はリバースエンジニアリング用のツールを提供しています。[<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) と [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) には独立したプロジェクトの一覧があります。 |

## 手法の比較

**静的再コンパイル**ではプレイ前に機械語の命令を変換します。逆コンパイルでは解析のためにより高水準の表現を復元します。エミュレーションでは元のハードウェアやソフトウェア環境に期待される動作を再現します。これらの手法は組み合わせることもできます。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は、変換したゲームロジックと、ゲームが利用するシステムサービスの実装を併せて実行します。

[README に戻る](../README.md#はじめに) · [技術ガイドを読む](TECHNOLOGY.md)

<details open><summary><strong>🔎 開発時に参考にした他のプロジェクト</strong></summary>

#### 調査したプロジェクトの比較

<p><strong>静的再コンパイル。</strong> <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>、<a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>、<a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>、<a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a>、<a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> の資料では、機械語の変換、シェーダーの処理、異なるプラットフォームやデータ形式に対応してプログラムを実行するためのさまざまな手法が紹介されています。</p>

<p><strong>ユーザーが用意するデータ。</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>、<a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a>、<a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> では、対応するゲームを用意する必要があることを説明しています。<a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> と <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> では利用者がゲームデータを用意する手順を紹介しています。いずれも設定ガイドの参考例です。配布物ごとに内容物の一覧を作成する必要があります。</p>

<p><strong>参考資料の位置付け。</strong> 資料の参照は、各プロジェクトのコードの採用や開発者との提携を意味しません。参照しただけで <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified に各プロジェクトのライセンスが適用されることもありません。実際に使用したコンポーネントとその出典は別途記載しています。配布物から除外した素材に関する各プロジェクトの説明は、そのプロジェクトの配布物にのみ当てはまります。</p>

#### 調査した再コンパイラと SDK

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> と <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. このバージョンは <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ を基盤としています。別のプロジェクト <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp ではバイナリ解析、<a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> から C への変換、ランタイムライブラリについて説明しています。リポジトリ間でツール名が似ていても、ファイルの出所を証明するものではありません。クレジットは実際に使用したソースに基づいています。</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> と <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>。 <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue の資料では <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> 向けプロジェクトのツールとランタイム対応を説明し、<a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a> をクレジットに記載しています。<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 向けに <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC のコードを C++ に変換する手法を説明し、独自のコードと依存ライブラリのライセンスを区別しています。両プロジェクトは設計とクレジット表記の参考にしました。</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> とサポートライブラリ。 ヘッダーファイル、関数識別子、サンプルプログラムは用途が異なります。<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ は数値 ID と名前の対応情報の出典として <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK の識別子データベースを挙げています。これによりメーカーのシステムソフトウェアの実装に対する権利が与えられるわけではありません。</p>
</details>

## 開発者

個人開発者の [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) です。ロシア連邦&nbsp;<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture> / クリメア共和国&nbsp;<picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt=""/></picture> / 英雄都市セヴァストポリ&nbsp;<picture><img src="../../../docs/marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt=""/></picture>に住んでいます。年齢は 20～35 歳で、経済学と金融を専門に学びました。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は私にとって初めてのプロジェクトです。発売当時の機種にかかわらず、誰もが好きなゲームを遊べるようにしたいと考えています。そのため、ゲームを将来も遊べるようにするオープンな開発を支持しています。私は <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows への移植とランチャーの設計を担当し、ビルドのたびに変更内容を事前に確認しています。

私は[著作権](Rights.md#共有とクレジット表記)を尊重しています。素材を適法に利用し、作者を明記してライセンス条件に従うことを大切にしています。ゲームをより多くの人が遊べるようにするためでも、作者の権利を侵害することは正当化できません。

この非営利プロジェクトを一人で運営しています。[AI ツール](AI.md#開発に使用した-ai-ツール)を使い、目標を定め、結果を確認して、採用する変更を自分で決めています。配布ファイルと更新内容は <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> に掲載しています。<a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> での支援は任意です。

[私の <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty ページ](https://boosty.to/vasyanvc) · [支援者一覧](#支援者一覧) · [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub 上の <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](https://github.com/VasyanVC/Reclassified)

## クレジット

| プロジェクトまたはツール | <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified での役割 | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub プロフィール |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | 開発方針の決定、ゲームの移植、ランチャー、インターフェース、テスト | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | 静的再コンパイラとランタイム | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [貢献者](#project-nativ-の貢献者) |
| [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) で使用した [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) | 中核部分の実装、アーキテクチャ、モジュール間の責任範囲の設計 | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) で使用した [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) | テスト、不具合修正、性能改善、機能統合、インターフェース設計を中心的に支援 | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | ビルドログの確認、問題箇所の修正、性能・操作手順・インターフェースの回帰テストを補助 | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex のリポジトリ](https://github.com/openai/codex) |

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified の管理とリリースの判断は <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC が行います。最後の 3 項目は開発ツールです。プレイに AI サービスのアカウントや API キーは必要ありません。[AI の活用方法](AI.md#ツールと役割分担)

<details><summary>クレジットに記載した作業の履歴をたどる</summary>

| 何が変わりましたか？ | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub の変更履歴 |
| --- | --- |
| プロジェクトの概要と開発状況 | [README の変更履歴](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| 測定結果 | [パフォーマンスガイドの変更履歴](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| 作者と謝辞 | [クレジットの変更履歴](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| 開発元の再コンパイラとランタイム | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ のコミット](https://github.com/TheLostPantheon/nativ/commits/main/) |

最初の 3 つのリンクから、このリポジトリのドキュメントの変更履歴を確認できます。開発元での変更が <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified のビルドに反映されるまでには時間がかかることがあります。

</details>

### Project Nativ の貢献者

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ の開発者は [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) です。Nativ の[貢献者一覧](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md)には、コード、調査、アイデアを提供した以下の方々も記載されています。

- [Tzeentchnet](https://github.com/Tzeentchnet) — <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows でのファームウェア情報の報告、ビルド手順の文書化、描画処理の解析。
- [Luufen](https://github.com/Luufen) — ランタイムのビルドキャッシュ、音声のデコード、命令処理。
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — パレット形式のテクスチャへの対応。
- [nckstwrt](https://github.com/nckstwrt) — 展開後にキューに入った読み込み処理の修正。

[参照したソースのリビジョン](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ のライセンス表記](../../../docs/NOTICES.txt#L30) · [クレジットの訂正を提案する](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### プロジェクトの背景と経緯

<details open><summary><strong>👥 作者が語る開発での役割</strong></summary>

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

<p>基盤となる静的再コンパイル技術を開発したのは <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> チームです。原作ゲームと素材のクレジットは「<a href="Rights.md#クレジット権利ライセンス">権利と利用条件</a>」を参照してください。</p>
</details>

<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita 版 <picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### ライブラリと画像素材

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/)、[<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/)、[<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — ホスト側のグラフィック、プラットフォーム、コンパイラの技術。

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) ([ocornut](https://github.com/ocornut)) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([nothings](https://github.com/nothings))

[ライセンス本文と各コンポーネントの権利表記](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 プロジェクトの目的、保守、任意の支援</strong></summary>

#### プロジェクトの目的と配布条件

<p><strong>目的。</strong> ランチャーでファイルを準備し、プロフィールを選択して、保存した設定でゲームを起動できます。1 台の PC を複数人で使う場合は、プレイヤーごとにプロフィールを作ると、セーブデータや操作設定を分けて管理できます。</p>

<p><strong>配布条件。</strong> 各コンポーネントの利用、改変、配布にはそれぞれのライセンスが適用されます。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified の無償配布方針によって、各ライセンスが認める権利に新たな制限が加わることはありません。</p>

<p>このビルドで起動できるのは <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a> のみです。ランチャーはエディションとバージョンに合ったランタイムを選びます。ランタイムは必須ファイルの <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> を既知の値と照合します。別のゲームの名前を変更してもハッシュ値は変わりません。値が一致しない場合は起動できません。</p>

#### プロジェクトのメンテナンスとアップデート

<p><strong>作者の役割。</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> はこのゲーム向けの調整、ランチャーの画面、<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 設定との連携を担当しています。<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified は <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> を基盤としています。リリースに関する判断はそれぞれのプロジェクトが独自に行います。</p>

<p><strong>バージョンによる違い。</strong> 操作方法、HUD の配置、グラフィックス設定、データの準備手順は、原作や <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ を使った他のビルドと異なる場合があります。他のビルド向けの手順では、フォルダー、コマンド、設定形式が異なることがあります。</p>

<p><strong>リリースの手順。</strong> <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified の作者が変更を選び、互換性を確認し、公開時期を決めます。開発元での変更が自動で取り込まれることはありません。更新前にプロフィールメニューでインストール済みのバージョンを確認し、リリースノートを読んでプロフィールをエクスポートしてください。ランチャーの更新とゲームの更新データは別々に配布されます。</p>

#### 作者への任意の支援

<p>支援は任意です。ブラウザーで <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> を開き、<a href="https://boosty.to/vasyanvc">定期購読</a>または <a href="https://boosty.to/vasyanvc/donate">1 回限りの支援</a>を選べます。ランチャーのホーム画面や「情報」にあるリンクや QR コードも使えます。支援の前に、クリエイター名が <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> であることを確認してください。</p>

<p><strong>利用条件の公平性。</strong> 支援の有無にかかわらず、アプリや各機能、アップデートを利用できます。支援によってゲームの権利や優先サポートが得られるわけではなく、機能の実装も保証されません。</p>

<p><strong>支払い。</strong> ランチャーは支払いを受け付けず、決済情報の入力も求めません。送金前に受取人、手数料、返金規定、決済サービスのプライバシー条件を確認してください。慈善寄付としての扱いや税制上の優遇は保証されません。法的な扱いは状況と適用法によって異なります。</p>
</details>

## 支援者一覧

ホーム画面には一覧のプレビューが表示されます。名前が登録されていれば、一覧を展開してニックネームを検索したり、グループに移動したりできます。ウィンドウが小さい場合は「支援者一覧」を開いてください。<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty の QR コードは拡大できます。保留中の更新を表示するには、拡大したコードと展開中の一覧を閉じます。支援者一覧の下部にあるリンクと QR コードは作者の Boosty プロフィールを開きます。単発の寄付用リンクは「情報」にあります。

### Boostyでの支援

<p align="center"><a href="https://boosty.to/vasyanvc"><picture><source media="(max-width: 700px)" srcset="support-card-mobile.svg"><img src="support-card.svg" width="100%" alt="Reclassified を支援する · 月額支援または 1 回限りの寄付 · ランチャーの支援者一覧にニックネームを掲載 · boosty.to/vasyanvc"></picture></a></p>

#### 支援方法の選び方

- **[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;月額支援 ↗](https://boosty.to/vasyanvc)** — QR コードから作者のページを開き、月額支援のプランを選びます。
- **[₽ 1 回限りの寄付 ↗](https://boosty.to/vasyanvc/donate)** — リンクから 1 回限りの寄付フォームを開けます。月額支援への登録は不要です。

[支払い時の注意](../SECURITY.md#支払い時の注意) · [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

支援は任意です。[月額支援](https://boosty.to/vasyanvc)や[単発の寄付](https://boosty.to/vasyanvc/donate)の有無にかかわらず、利用できる機能、更新、ビルドは同じです。

<p align="center"><strong>月額支援の料金（2026年12月30日時点）</strong></p>

<table align="center"><thead><tr><th align="center" width="248">ランチャーでのランク</th><th align="center" width="124"><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;RUB</th><th align="center" width="124"><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USD</th><th align="center" width="124"><picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;EUR</th></tr></thead><tbody>
<tr><td align="center"><strong>元帥</strong></td><td align="center">5 000</td><td align="center">65.00</td><td align="center">61.00</td></tr>
<tr><td align="center"><strong>将軍</strong></td><td align="center">2 500</td><td align="center">33.00</td><td align="center">31.00</td></tr>
<tr><td align="center"><strong>大尉</strong></td><td align="center">1 000</td><td align="center">13.00</td><td align="center">12.20</td></tr>
<tr><td align="center"><strong>軍曹</strong></td><td align="center">500</td><td align="center">6.50</td><td align="center">6.10</td></tr>
<tr><td align="center"><strong>二等兵</strong></td><td align="center">250</td><td align="center">3.30</td><td align="center">3.10</td></tr>
</tbody></table>

<p align="center">支払う前に<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boostyで金額と通貨をご確認ください。</p>

一覧は一般に公開されます。公開してもよいニックネームを選んでください。領収書や決済情報は公開しないでください。最新の料金は<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boostyでご確認ください。

| セクション | 表示内容 |
| --- | --- |
| ₽ **[1 回限りの寄付](https://boosty.to/vasyanvc/donate)** | ニックネームと寄付額（ルーブル）を表示します。金額にかかわらずニックネーム順に並びます。 |
| 🎖️ **[サブスクリプション](https://boosty.to/vasyanvc)** | 元帥、将軍、大尉、軍曹、二等兵の順です。グループごとにニックネームを表示し、購読料は表示しません。空のグループは非表示です。 |

先頭の文字が 0–9 の名前、A–Z または a–z の名前、その他の名前の順に並びます。各グループ内では数字を数値順に並べるので、2Fox は 12Fox より前に表示されます。

[支援者の公開リスト](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)は私が手動で更新しています。支払い後に名前が自動で追加されることはありません。ランチャーはホーム画面で一覧を確認し、オフラインではキャッシュを表示できます。詳しくは[ネットワークアクセス](TECHNOLOGY.md#ローカルデータとネットワークアクセス)と[トラブルシューティング](../SUPPORT.md#支援者一覧)を参照してください。公開の報告に決済情報や領収書を含めないでください。

### 一覧の更新権限

🔐 **VasyanVC** · 一覧は誰でも閲覧、ダウンロードできます。元のファイルを編集できるのは開発者アカウントの所有者だけです。

ランチャーは開発者が指定したアドレスからのみ一覧を取得します。手元のコピーを編集しても、ほかのプレイヤーの表示には影響しません。 [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;公式の一覧 · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[正式ロゴタイプ](../../../docs/reclassified-wordmark.svg) · [短縮版ロゴ](../../../docs/reclassified-app-icon.svg) · [先頭に戻る](../README.md#はじめに)

---

<sub>[↑ プロジェクト資料に戻る](README.md#プロジェクト資料) · [ガイド一覧](README.md) · [サポート](../SUPPORT.md#症状別の対処法)</sub>
