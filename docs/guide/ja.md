# Reclassified · 情報

<table align="center"><thead><tr><th colspan="8" align="center">🌐 言語を選択</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="ru.md"><img src="../marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="en.md"><img src="../marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="de.md"><img src="../marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="fr.md"><img src="../marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="es.md"><img src="../marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="it.md"><img src="../marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="pl.md"><img src="../marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="ja.md"><img src="../marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../../i18n/ja/README.md">🏠&nbsp;プロジェクト</a> · <a href="#目次">📑&nbsp;目次</a> · <a href="../../i18n/ja/docs/ROADMAP.md#プラットフォーム別の開発順序">🗺️&nbsp;ロードマップ</a> · <a href="../../i18n/ja/docs/README.md">🧭&nbsp;ガイド一覧</a></sub></p>

**バージョン 0.0.2 は開発中です。現在ダウンロードできる Windows x64 版の最新版は 0.0.1 です。**<br>
🛠️ [ソースコードとビルド手順](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher · ファイルとビルド手順</summary>

src にはランチャー、再コンパイラー、ランタイムのソースがあります。完全なビルドには別途依存関係とローカルファイルが必要です。ゲーム、システムソフトウェア、鍵は含まれません。

開発版 0.0.2 のビルドには、リソースとコンパイル済みの実行ファイルを含む Windows 版 0.0.1 のオリジナル ZIP も必要です。

バージョン 0.0.2 では、[RecompLauncher](https://recomplauncher.com/sdk) の Developer tools → Add a build から展開済みの Reclassified フォルダーを追加します。ゲームのフォルダーを選び、必要に応じて同じ地域のアップデート 1.02 と PS Vita の公式システムソフトウェア 3.74 を指定します。ゲームのセットアップで RecompLauncher を選択して確定し、シェーダーを準備してからプレイを選択します。

プレイには公式システムソフトウェアが必要です。ここで指定しない場合は、ゲームの起動前に Reclassified で追加してください。

直接起動すると `Data` に、[RecompLauncher](https://recomplauncher.com/sdk) から起動すると `recompdata` にデータが保存されます。プロフィールは自動的に移行されません。

[RecompLauncher](https://recomplauncher.com/sdk) のカタログへの掲載は未確認です。

Reclassified 独自のコードとドキュメントの自動化ツールには [GPL-3.0-only](../../LICENSE) が適用されます。第三者のコンポーネントにはそれぞれのライセンスが適用されます。ゲーム、システムソフトウェア、画像、商標に関する権利は付与されません。

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

</details>

<details>
<summary>📚 他の言語で章を開く</summary>

| 章 | 🌐 |
| --- | --- |
| 🚀 01 概要と使い方 | [RU](ru.md#01-обзор-и-первые-шаги) · [EN](en.md#01-overview-and-first-steps) · [DE](de.md#01-überblick-und-einstieg) · [FR](fr.md#01-vue-densemble-et-premiers-pas) · [ES](es.md#01-resumen-y-primeros-pasos) · [IT](it.md#01-panoramica-e-primi-passi) · [PL](pl.md#01-przegląd-i-pierwsze-kroki) · [JA](ja.md#01-概要と使い方) |
| 🖥️ 02 互換性とパフォーマンス | [RU](ru.md#02-совместимость-и-производительность) · [EN](en.md#02-compatibility-and-performance) · [DE](de.md#02-kompatibilität-und-leistung) · [FR](fr.md#02-compatibilité-et-performances) · [ES](es.md#02-compatibilidad-y-rendimiento) · [IT](it.md#02-compatibilità-e-prestazioni) · [PL](pl.md#02-zgodność-i-wydajność) · [JA](ja.md#02-互換性とパフォーマンス) |
| 📦 03 セットアップと起動 | [RU](ru.md#03-подготовка-и-запуск) · [EN](en.md#03-setup-and-launch) · [DE](de.md#03-einrichtung-und-start) · [FR](fr.md#03-configuration-et-lancement) · [ES](es.md#03-configuración-e-inicio) · [IT](it.md#03-configurazione-e-avvio) · [PL](pl.md#03-konfiguracja-i-uruchomienie) · [JA](ja.md#03-セットアップと起動) |
| 🎮 04 PCゲームの設定 | [RU](ru.md#04-настройки-игры-на-пк) · [EN](en.md#04-pc-game-settings) · [DE](de.md#04-spieleinstellungen-auf-dem-pc) · [FR](fr.md#04-paramètres-de-jeu-sur-pc) · [ES](es.md#04-ajustes-del-juego-en-pc) · [IT](it.md#04-impostazioni-di-gioco-su-pc) · [PL](pl.md#04-ustawienia-gry-na-pc) · [JA](ja.md#04-pcゲームの設定) |
| 🎛️ 05 ゲーム内のオーバーレイと設定 | [RU](ru.md#05-оверлей-и-настройки-во-время-игры) · [EN](en.md#05-in-game-overlay-and-settings) · [DE](de.md#05-overlay-und-einstellungen-im-spiel) · [FR](fr.md#05-superposition-et-réglages-en-jeu) · [ES](es.md#05-interfaz-y-ajustes-en-el-juego) · [IT](it.md#05-pannello-e-impostazioni-in-gioco) · [PL](pl.md#05-nakładka-i-ustawienia-w-grze) · [JA](ja.md#05-ゲーム内のオーバーレイと設定) |
| 👤 06 プロフィールと進行状況 | [RU](ru.md#06-профиль-и-прогресс) · [EN](en.md#06-profile-and-progress) · [DE](de.md#06-profil-und-spielfortschritt) · [FR](fr.md#06-profil-et-progression) · [ES](es.md#06-perfil-y-progreso) · [IT](it.md#06-profilo-e-progressi) · [PL](pl.md#06-profil-i-postępy) · [JA](ja.md#06-プロフィールと進行状況) |
| 🛠️ 07 作者の担当作業 | [RU](ru.md#07-моя-работа-над-проектом) · [EN](en.md#07-my-work-on-the-project) · [DE](de.md#07-meine-arbeit-am-projekt) · [FR](fr.md#07-mon-travail-sur-le-projet) · [ES](es.md#07-mi-trabajo-en-el-proyecto) · [IT](it.md#07-il-mio-lavoro-sul-progetto) · [PL](pl.md#07-moja-praca-nad-projektem) · [JA](ja.md#07-作者の担当作業) |
| ⚙️ 08 技術とデータ | [RU](ru.md#08-технологии-и-данные) · [EN](en.md#08-technology-and-data) · [DE](de.md#08-technologie-und-daten) · [FR](fr.md#08-technologie-et-données) · [ES](es.md#08-tecnología-y-datos) · [IT](it.md#08-tecnologia-e-dati) · [PL](pl.md#08-technologia-i-dane) · [JA](ja.md#08-技術とデータ) |
| ⚖️ 09 権利と条件 | [RU](ru.md#09-права-и-условия) · [EN](en.md#09-rights-and-terms) · [DE](de.md#09-rechte-und-bedingungen) · [FR](fr.md#09-droits-et-conditions) · [ES](es.md#09-derechos-y-condiciones) · [IT](it.md#09-diritti-e-condizioni) · [PL](pl.md#09-prawa-i-warunki) · [JA](ja.md#09-権利と条件) |
| 📜 10 ライセンス本文と注意事項 | [RU](ru.md#10-тексты-лицензий-и-уведомления) · [EN](en.md#10-license-texts-and-notices) · [DE](de.md#10-lizenztexte-und-hinweise) · [FR](fr.md#10-textes-de-licence-et-mentions-légales) · [ES](es.md#10-textos-y-avisos-de-licencia) · [IT](it.md#10-testi-di-licenza-e-avvisi) · [PL](pl.md#10-teksty-licencji-i-wymagane-informacje) · [JA](ja.md#10-ライセンス本文と注意事項) |

</details>

<sub>ロシアより愛をこめて · <a href="https://boosty.to/vasyanvc"><picture><img src="../marks/boosty.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Boosty でプロジェクトを支援</a> · <a href="https://boosty.to/vasyanvc/donate">₽ 1 回限りの寄付 ↗</a></sub>

<p><a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> は <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> を基盤とする非公式の非営利プロジェクトです。静的再コンパイルにより、<a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation® Vita</a> 版『<a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../marks/game.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>』をほかのプラットフォームに移植します。2026年12月31日に <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows®</a> x64 版のバージョン 0.0.1 をリリースしました。ランチャーではゲームの準備、プロフィールの作成、グラフィック、サウンド、操作方法、HUD の設定ができます。</p>

<p><a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> · 居住地 ロシア連邦&nbsp;<img src="../marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/> / クリメア共和国&nbsp;<img src="../marks/crimea.svg" width="19" height="21" align="absmiddle" alt=""/> / 英雄都市セヴァストポリ&nbsp;<img src="../marks/sevastopol.svg" width="18" height="21" align="absmiddle" alt=""/></p>

<p>私は 20～35 歳の個人開発者です。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> は私にとって初めてのプロジェクトです。</p>

<p>経済学と金融を専門に学びました。発売当時の機種にかかわらず、誰もが好きなゲームを楽しめるようにしたいと考えています。そこで、将来もゲームを楽しめる環境を守るためのオープンな開発を支持しています。</p>

<p>私は著作権を尊重し、常に守るべきだと考えています。素材を適法に利用し、作者を明記してライセンス条件に従うことを大切にしています。ゲームをより多くの人が遊べるようにするためでも、作者の権利を侵害することは正当化できません。</p>

<p>この非営利プロジェクトを一人で運営しています。配布ファイルと更新内容は <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> に掲載しています。<a href="https://boosty.to/vasyanvc"><picture><img src="../marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> での支援は任意です。</p>

<p><a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の開発には AI を活用しています。作業内容を決め、結果を確認し、どの変更を採用するかは私が判断しています。</p>

<p>AI ツール <a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../glm-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> (<a href="https://zcode.z.ai/en"><picture><img src="../zcode-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a>) · <a href="https://www.deepseek.com/"><picture><img src="../deepseek-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> (<a href="https://opencode.ai/docs/"><picture><img src="../opencode-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a>) · <a href="https://chatgpt.com/"><picture><img src="../chatgpt-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT</a> (<a href="https://openai.com/codex/"><picture><img src="../codex-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Codex</a>)</p>

<p>ゲームは付属しません。ご自身で正規に購入したゲームのファイルと、<a href="https://www.sony.com/en/"><picture><img src="../marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> が提供する未改変の <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 公式システムソフトウェアが必要です。現在対応しているのはバージョン 3.74 のみです。通常のプレイにはゲーム本編（1.00）で十分ですが、練習には同じ地域のアップデート 1.02 が必要です。ほかのゲームには対応していません。</p>

<p>オリジナルの <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation® Vita</a> 版 © 2012 <a href="https://www.activision.com/"><picture><img src="../marks/activision.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.</a></p>

## 目次

<p><strong>ランチャー内の検索</strong> · 複数の単語をまとめて検索できます。Enter で次の結果に、Shift + Enter で前の結果に移動します。</p>

[🚀&nbsp;概要と使い方](#01-概要と使い方) · [🖥️&nbsp;互換性とパフォーマンス](#02-互換性とパフォーマンス) · [📦&nbsp;セットアップと起動](#03-セットアップと起動) · [🎮&nbsp;PCゲームの設定](#04-pcゲームの設定) · [🎛️&nbsp;ゲーム内のオーバーレイと設定](#05-ゲーム内のオーバーレイと設定)

[👤&nbsp;プロフィールと進行状況](#06-プロフィールと進行状況) · [🛠️&nbsp;作者の担当作業](#07-作者の担当作業) · [⚙️&nbsp;技術とデータ](#08-技術とデータ) · [⚖️&nbsp;権利と条件](#09-権利と条件) · [📜&nbsp;ライセンス本文と注意事項](#10-ライセンス本文と注意事項)

<p><strong>バージョン 0.0.1</strong> · <a href="#pc-版とオリジナルの-ps-vita-版の違い">PC 版の特徴</a> · <a href="#リリースソースコードおよびサードパーティのランチャー">ZIP の選び方</a> · <a href="#証明書デジタル署名ファイル検証">SHA-256 の確認</a></p>

<p><strong>はじめに</strong> · <a href="#対応環境と動作要件">動作環境</a> · <a href="#windows-のハードウェア">ハードウェア</a> · <a href="#初回設定とカスタマイズ">初回設定</a> · <a href="#システムソフトウェアのダウンロードとインストール">システムソフトウェア</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#zip7zrarpkg-のインポート">アーカイブ</a> · <a href="#ランチャー言語ゲーム言語地域">言語と地域</a> · <a href="#データベース作業ファイルバックアップ">データベース</a> · <a href="#シェーダーキャッシュ起動準備">シェーダー</a></p>

<p><strong>映像・音声・操作</strong> · <a href="#画面フレームレート視野角">画面</a> · <a href="#グラフィックフィルタリングシャープネス">グラフィック</a> · <a href="#計測値の確認と読み方">モニタリング</a> · <a href="#音声の試聴と同期">音声</a> · <a href="#キーボードマウス操作ガイド">操作</a> · <a href="#hudエディタお気に入りプリセット">HUDエディタ</a></p>

<p><strong>ゲームとプロジェクト</strong> · <a href="#オーバーレイの開閉とサイズ">オーバーレイ</a> · <a href="#プロフィールアーカイブリセット">プロフィール</a> · <a href="#トロフィーコレクションとステータス">トロフィー</a> · <a href="#チートトレーニング進行状況の変化">チート</a> · <a href="#更新ダウンロード外部サイト">更新</a> · <a href="#作者の担当作業">作者</a></p>

<p><strong>トラブルシューティング</strong> · <a href="#メインメニューと起動の流れ">「プレイ」が選べない</a> · <a href="#インポートの制限と一時ファイル">インポートの失敗</a> · <a href="#ランチャー言語ゲーム言語地域">言語が見つからない</a> · <a href="#オーバーレイの開閉ボタンと入力機器">オーバーレイが開かない</a> · <a href="#パフォーマンスとフレーム時間">映像がカクつく</a> · <a href="#不具合の調査と報告">不具合の報告</a></p>

## 01 概要と使い方

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/Installation.md">手持ちの <picture><img src="../marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 版の準備から初回起動まで</a> · <a href="../../i18n/ja/SUPPORT.md">サポート</a></sub>

### PC 版とオリジナルの PS Vita 版の違い

<p><strong>オリジナル版。</strong> <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> では、2 本のスティックとタッチスクリーン、背面タッチパッドで操作します。PC 版でもミッションとトロフィーの獲得条件は同じです。マルチプレイは今後対応する予定で、現在は利用できません。</p>

<p><strong>ランチャー。</strong> プロフィールごとにセーブデータと設定を分けられます。ガイドの検索、BGM の操作、支援者一覧の閲覧もできます。更新の確認には配信元の設定が必要です。27 種類のアバターから好きなものを選び、プレイ時間を確認できます。プロフィールは設定や進行状況と一緒に ZIP ファイルで移行できます。最初のプロフィールでは、画面、グラフィック、サウンド、操作、HUD があらかじめ設定されています。</p>

<p><strong>ゲームの準備。</strong> お持ちのゲームファイルを取り込み、エディションに合った更新データと、その地域で使える言語を選びます。「データベース」でゲームファイル、セーブデータ、ログの保存場所を確認できます。</p>

<p><strong>シェーダー。</strong> 起動前に、使用する GPU に合わせて登録済みのシェーダーを準備します。一部のエフェクトは初めて表示するときにドライバー側で追加の処理が必要になる場合があります。</p>

<p><strong>音声。</strong> <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> が認識した有線または <picture><img src="../marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth の音声出力機器を選べます。チャンネルのテストや音声の遅延調整のほか、全体、効果音、ボイス、音楽の音量を個別に設定できます。</p>

<p><strong>画面。</strong> モニター、ウィンドウモード、垂直同期、視野角を設定できます。PC 版の初期設定は上限 60 FPS です。オリジナル版と同じ 30 FPS にも切り替えられます。さらに高い上限も検討中です。</p>

<p><strong>色調。</strong> 同じフレームで調整前後の映像を比較できます。明るさ、コントラスト、ガンマ、彩度、色温度、色合い、シャドウ、ハイライトを調整できます。</p>

<p><strong>グラフィック。</strong> GPU と描画解像度を選び、影、テクスチャフィルタリング、物体表面の光沢、光の輪、ブルームを調整できます。バージョン 1.02 ではテクスチャとモデルの精細度も変更できます。</p>

<p><strong>画質。</strong> <a href="https://gpuopen.com/fidelityfx-super-resolution-3/"><picture><img src="../marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a> でフレーム生成を使わずにアンチエイリアスやアップスケーリングを適用できます。FSR をオフにすると、<a href="https://github.com/iryoku/smaa">SMAA</a> と <a href="https://gpuopen.com/fidelityfx-cas/">CAS</a> のシャープネスを個別に設定できます。</p>

<p><strong>モニタリング。</strong> ゲーム中に FPS、フレーム時間、CPU 負荷、音声の再生状況を確認できます。ランチャーのプレビューにはサンプルデータを使用しています。</p>

<p><strong>操作。</strong> キーボード、マウス、コントローラーの割り当てを変更できます。タッチ操作の代わりに、キーやボタンで手榴弾を投げたり息を止めたりできます。操作ガイドには選んだレイアウトと割り当てが反映されます。</p>

<p><strong>コントローラー。</strong> コントローラーのレイアウトを選ぶか、ボタンを自由に割り当てられます。マウスとコントローラーを自動で切り替えられます。スティックの動作をテストし、デッドゾーンを調整できます。対応機種ではジャイロ照準や振動も使えます。</p>

<p><strong>HUD とオーバーレイ。</strong> 各モードでの配置をプレビューし、各要素の位置、サイズ、表示の有無を変更してプリセットに保存できます。オーバーレイにショートカットを割り当てると、ゲームを一時停止せずに設定を変更できます。バージョン 1.02 では、一瞬の赤い点滅が敵を倒した合図です。「姿勢表示」では、立ち、しゃがみ、伏せのどの姿勢かを確認できます。</p>

<p><strong>トロフィー。</strong> オリジナル版の 34 個のトロフィーをグレードや獲得状態で絞り込めます。対応するトロフィーでは進捗を確認でき、攻略ガイドも開けます。獲得記録はプロフィールに保存され、<a href="https://www.playstation.com/en-us/legal/copyright-and-trademark-notice/"><picture><img src="../marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network</a> とは同期されません。</p>

<p><strong>練習とチート。</strong> 作戦のムービーをスキップできます。バージョン 1.02 では弾薬無限など 8 種類の戦闘用チートも試せます。ムービーをスキップするだけでは練習になりません。練習中の進行状況やトロフィーは通常プレイには引き継がれません。</p>

<p><strong>保存される内容。</strong> 練習を正常に終了すると、自動ダッシュと字幕の設定が保存されます。チートで直接変更したスコアや解除したトロフィーは、選択中のプロフィールに保存されます。</p>

<p><strong>オフラインプレイ。</strong>オフラインの 3 つのモードすべてでプレイできます。「作戦」「タイムトライアル」「敵部隊」から選べます。全 4 エディションのバージョン 1.00 と 1.02 のどちらでも、最初の作戦から最後の作戦までキャンペーンをクリアできます。開発者は全ミッションをクリアし、再プレイでも進行を妨げる問題がないことを確認しました。</p>

<p><strong>ボタン配置。</strong>Gaming Station (<picture><img src="../marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation), Play Box (<picture><img src="../marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox), Portable Console (<picture><img src="../marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo)。プレイ前にボタンの割り当てとスティックの反応を確認してください。ジャイロ照準と振動の対応状況はコントローラーとドライバーによって異なります。開発者がテストしたコントローラーでは振動が正常に作動しました。</p>

<p><strong>不具合の報告。</strong><a href="https://github.com/VasyanVC/Reclassified/issues/new/choose"><picture><img src="../marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> で内容に合ったフォームを選び、ランチャーのバージョン、タイトル ID、ゲームのバージョン、再現手順を記入してください。ログを共有するときは個人情報を削除し、該当箇所だけを抜粋してください。ログの抜粋が許可されている場合は、個人情報を削除し、該当する行だけを記載してください。</p>

<p><strong>プロジェクトの支援方法。</strong>リンクまたは QR コードから <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> の <a href="https://boosty.to/vasyanvc"><picture><img src="../marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> ページを開きます。<a href="https://boosty.to/vasyanvc">月額支援</a>と <a href="https://boosty.to/vasyanvc/donate">1 回限りの寄付</a>を選べます。支援者一覧には<a href="https://boosty.to/vasyanvc">月額支援</a>者のニックネームがランク別に表示されます。<a href="https://boosty.to/vasyanvc/donate">1 回限りの寄付</a>はニックネームと金額（ルーブル）が表示されます。</p>

<sub>関連項目 · <a href="#pcゲームの設定">PCゲームの設定</a> · <a href="#オーバーレイの開閉とサイズ">オーバーレイの開閉とサイズ</a> · <a href="#プロフィールアーカイブリセット">プロフィール</a> · <a href="#静的再コンパイルの手順">静的再コンパイルの手順</a> · <a href="#作者への任意の支援">作者への任意の支援</a></sub>

### 起動前の確認

<p>プロフィールを作成してメニューの言語を確認し、「ゲームの準備」を開きます。複数のエディションがある場合は、ゲームの言語を選ぶ前に、お持ちのゲームと地域コードが一致するか確認してください。</p>

<p>ゲームファイルとシステムソフトウェアを別々に確認します。検証に失敗した場合は、該当するカードで正しいファイルを選び直し、再度検証してください。最後にシェーダーの準備状況を確認します。</p>

<sub>関連項目 · <a href="#初回設定とカスタマイズ">初回設定とカスタマイズ</a> · <a href="#お手持ちのゲームとシステムソフトウェア">お手持ちのゲームとシステムソフトウェア</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#シェーダーキャッシュ起動準備">シェーダー</a> · <a href="#不具合の調査と報告">不具合の調査と報告</a></sub>

### 変更の確認

<p>ゲーム内で落ち着いて操作できる場面を選んでください。オーバーレイを開いてもゲームは一時停止しません。設定を一つだけ変更し、割り当てたキーまたはボタンでオーバーレイを閉じて、同じ場面で結果を比較します。</p>

<p>セリフと音楽が流れる場面で全体音量を確認し、次に各チャンネルの音量を調整します。視野角を固定し、暗部と明部の細部を比較してください。</p>

<p>ランチャーで同じプロフィールを開き、値が違う場合は設定を保存したか、バックアップから以前の設定を復元していないか確認してください。</p>

<sub>関連項目 · <a href="#ゲーム中の画面音声モニタリング">ゲーム中の画面、音声、モニタリング</a> · <a href="#音声の試聴と同期">音声の試聴と同期</a> · <a href="#画面フレームレート視野角">画面、フレームレート、視野角</a> · <a href="#計測値の確認と読み方">計測値の確認と読み方</a> · <a href="#保存キャンセルリセット">保存、キャンセル、リセット</a></sub>

### 不具合の調査と報告

<p>キーの割り当てやトロフィーが見つからない場合は、ニックネーム、ゲームの地域、現在のボタン配置を確認してください。インポートやリセットの前に、使用中のプロフィールを別途バックアップします。リセットすると原因の特定に必要なデータが変わる場合があります。</p>

<p>映像がカクつく場合は、シェーダーの準備後に同じ場面をもう一度プレイします。解像度、FPS 上限、カクつきが発生したタイミングを記録し、初回だけか、毎回発生するかを確認してください。</p>

<p>不具合の報告にはランチャーのバージョン、タイトル ID、ゲームのバージョンを記載してください。操作手順、期待した結果、実際の動作を説明してください。データが失われるおそれがなければ、再起動後も不具合が再現するか確認してください。セーブデータ、プロフィールのアーカイブ、ゲームファイルは添付しないでください。</p>

<sub>関連項目 · <a href="#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a> · <a href="#計測値の確認と読み方">計測値の確認と読み方</a> · <a href="#プロフィールのアーカイブに含まれるデータ">プロフィールのアーカイブに含まれるデータ</a> · <a href="#報告動画追加コンテンツ">報告、動画、追加コンテンツ</a> · <a href="#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a></sub>

↑ [目次](#目次)

## 02 互換性とパフォーマンス

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/Performance.md">パフォーマンスとリソース使用量</a> · <a href="../../i18n/ja/docs/ROADMAP.md">開発ロードマップ</a></sub>

<sub><b>動作環境</b></sub>

### 対応環境と動作要件

<p><strong>2026年12月31日、<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 向けの初版となる <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1 をリリースしました。</strong>このバージョンではオフラインでプレイできます。今後も性能、安定性、ランチャーの使いやすさを改善していきます。</p>

<p>最初の段階では、<picture><img src="../linux-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 版と <picture><img src="../android-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Android 版の開発と並行して MOD を制作する予定です。</p>

<p>次の段階では、<picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植と <picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync との連携を進める予定です。続いて初代 <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../nintendoswitch-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> への移植を計画しています。その後、<picture><img src="../wiiu-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Wii U 版を開発する可能性もありますが、まだ未定です。</p>

<p>マルチプレイはまだ利用できません。<picture><img src="../linux-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Linux 版、<picture><img src="../android-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Android 版、MOD の開発中か、<picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植中に提供を開始する可能性があります。開始日は未定です。</p>

<p><a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> の「Assets」で <code>Reclassified-0.0.1-Windows-x64.zip</code> を選んでください。「Source code」のアーカイブにはランチャーが含まれていません。</p>

<p>今後のバージョン向けに示した構成はテストの目安です。最低要件、フレームレート、公開日は未確定です。この目安だけで機器を購入しないでください。</p>

<p><strong>第1段階。</strong><picture><img src="../linux-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Linux ではシェーダーのコンパイル、サウンド、操作を確認し、同じミッションで <picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows とのフレーム時間の差を調べます。<picture><img src="../android-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Android ではまず起動と長時間プレイ時の安定性を確認します。対応機種は未定です。</p>

<p><strong>第2段階。</strong><picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS ではユニファイドメモリが 8 GB と 16 GB の環境で <picture><img src="../marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Metal の性能を比較します。<picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync では、端末間で進行状況を引き継げるか、セーブデータが競合したときにどう動作するかを検証する予定です。</p>

<p><strong>第3段階。</strong>初代 <picture><img src="../nintendoswitch-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch で携帯モードと TV モードを比較します。メモリ使用量、画質、操作への応答を確認します。<picture><img src="../wiiu-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Wii U 版に取り組むかどうかは、この段階が終わってから判断します。</p>

<sub>関連項目 · <a href="#windows-のハードウェア">Windows のハードウェア</a> · <a href="#linux-試験計画">Linux 試験計画</a> · <a href="#macos-と-apple-silicon">macOS と Apple Silicon</a> · <a href="#初代-nintendo-switch">初代 Nintendo Switch</a> · <a href="#mod-と最適化">Mod</a></sub>

### Windows のハードウェア

**現行版**

<p><a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 11 x64 を推奨します。<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 では 22H2 x64 を対象としています。ランチャーを開いただけでは、ゲームが正常に描画されるかどうかは確認できません。 ZIP には <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a>、<a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>、<a href="https://www.python.org/"><picture><img src="../marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a>、<a href="https://www.7-zip.org/"><picture><img src="../marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> が同梱されており、個別のインストールは不要です。<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 と <a href="https://www.vulkan.org/"><picture><img src="../marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> 対応のドライバーが必要です。動作確認は一部の構成で行っています。</p>

<p>開発者は構成の異なる複数の PC でゲームの動作を確認しました。システムメモリが 8 GB の PC ではまだテストしていません。ビデオメモリは別に扱います。</p>

<p>テスト用ノート PC の構成は <a href="https://www.microsoft.com/windows/windows-11">Windows 11</a> Pro、<picture><img src="../marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS、メモリ 16 GB、<picture><img src="../marks/nvidia.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU（VRAM 8 GB）です。</p>

<p>性能の低い PC でのテストには、4 コア 8 スレッド、メモリ 8 GB、VRAM 4 GB の構成を想定しています。この構成で 30 FPS または 60 FPS を安定して維持できるかは未確認です。</p>

<p>展開後のゲーム、更新データ、システムソフトウェア、シェーダーキャッシュ、プロフィールを保存するための空き容量を確保してください。インポート中はアーカイブと展開後のファイルが同時に存在することがあるため、展開前に空き容量を確認します。</p>

<sub>関連項目 · <a href="#windows-11windows-10pc-の設定">Windows 11、Windows 10、PC の設定</a> · <a href="#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a></sub>

<sub><b>測定</b></sub>

### パフォーマンスとフレーム時間

<p>描画解像度を低めに設定し、30 FPS から始めます。1 フレームに使える時間は 30 FPS で約 33.3 ms、60 FPS で約 16.7 ms です。平均 FPS だけでは瞬間的なカクつきを見落とすことがあります。</p>

<p>「モニタリング」で「フレーム間隔」を選び、シェーダー準備後に電源設定、解像度、垂直同期をそろえて同じ区間を 2 回プレイします。</p>

<p>フレームレートが下がる場合は描画解像度を 1 段階下げます。アンチエイリアスは別に試してください。改善しなければ画質を元に戻し、バックグラウンド処理と電源設定を確認します。</p>

<sub>関連項目 · <a href="#不具合の調査と報告">不具合の調査と報告</a> · <a href="#グラフィックフィルタリングシャープネス">グラフィック、フィルタリング、シャープネス</a> · <a href="#計測値の確認と読み方">計測値の確認と読み方</a> · <a href="#シェーダーキャッシュ起動準備">シェーダー</a></sub>

<sub><b>今後の予定</b></sub>

### Linux 試験計画

**計画中**

<p>最初のテストでは、<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> との比較用に <a href="https://ubuntu.com/about/release-cycle">Ubuntu 24.04 LTS</a> x86‑64、メモリ 16 GB、<a href="https://www.vulkan.org/"><picture><img src="../marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> ドライバーを備えた GPU を想定しています。他のディストリビューションは個別に検証します。</p>

<p><a href="https://github.com/libsdl-org/SDL"><picture><img src="../marks/libsdl-org.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> と <a href="https://www.vulkan.org/"><picture><img src="../marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> を引き続き使用する予定です。<a href="https://docs.mesa3d.org/">Mesa</a> とメーカー製ドライバーでそれぞれシェーダーのコンパイル、音声、入力、フレーム間隔の安定性を検証します。</p>

<p>ランチャーのウィンドウ、プロフィールの保存先、ファイルロックの処理を移植する必要があります。Wine と Proton は未検証です。</p>

<sub>関連項目 · <a href="#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a> · <a href="#reclassified-の仕組み">仕組み</a> · <a href="#移植と配布の権利">移植と配布の権利</a></sub>

### macOS と Apple Silicon

**計画中**

<p>最初のテストには <a href="https://support.apple.com/en-sg/120282">macOS Sequoia 15</a> を搭載した <a href="https://support.apple.com/en-us/111883">MacBook Air (M1, 2020)</a> を使う予定です。ユニファイドメモリが 8 GB と 16 GB のモデルを比較し、まず 16 GB のモデルで検証します。必要な <picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS の最低バージョンは未定です。</p>

<p><picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon でネイティブ実行するには <picture><img src="../marks/arm.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;ARM64 版が必要です。<a href="https://developer.apple.com/metal/"><picture><img src="../marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> を使い、<a href="https://www.khronos.org/spirv/">SPIR-V</a> シェーダーを <a href="https://developer.apple.com/metal/">Metal</a> Shading Language に変換する予定です。<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> のシェーダーキャッシュは移行しないでください。</p>

<p>CPU と GPU がメモリを共有します。テクスチャの読み込み、メモリ使用量、ノート PC が温まった後の映像の滑らかさを検証します。<picture><img src="../marks/intel.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Intel Mac は現在の計画外です。</p>

<p><picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植と並行して、<picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync を使った同期機能を追加する予定です。現在、この機能は利用できません。</p>

<sub>関連項目 · <a href="#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a> · <a href="#リバースエンジニアリングと静的再コンパイル">リバースエンジニアリングと静的再コンパイル</a> · <a href="#移植と配布の権利">移植と配布の権利</a></sub>

### 初代 Nintendo Switch

**計画中**

<p><picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植後、初代 <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../nintendoswitch-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> への移植を予定しています。現時点でコンソール版はありません。必要なシステムソフトウェアのバージョン、空き容量、目標 FPS はテスト後に決定します。</p>

<p>まずメモリの制約、描画、入力を評価し、次に携帯モードとテレビモードでの動作を比較します。互換性は未確認です。</p>

<p>Portable Console は PC のボタン表示設定です。PC に <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../marks/controller.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> や Pro Controller を接続した場合は PC 版を使用します。</p>

<sub>関連項目 · <a href="#コントローラースティックモーション振動">ゲームパッド</a> · <a href="#操作割り当てアイコン">操作、割り当て、アイコン</a> · <a href="#移植と配布の権利">移植と配布の権利</a></sub>

↑ [目次](#目次)

## 03 セットアップと起動

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/Editions.md">エディションガイド</a> · <a href="../../i18n/ja/docs/Setup.md">エディション別の初回起動</a></sub>

<sub><b>はじめに</b></sub>

### 初回設定とカスタマイズ

<p><strong>ポータブル版 0.0.1</strong> 書き込み可能なフォルダーにアーカイブをすべて展開し、<code>App</code> フォルダーと同じ階層にある <code>Reclassified.exe</code> を起動します。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> のソースコードの ZIP ファイルにはランチャーは含まれていません。</p>

<p>既定では、プロフィール、セーブデータ、設定、ゲームライブラリ、シェーダーキャッシュは <code>Data</code> フォルダーに保存されます。移動する前にゲームとランチャーを終了し、Reclassified フォルダーを丸ごとコピーしてください。移動先で進行状況を確認するまで、元のフォルダーは残しておいてください。</p>

<p><strong>1 · プロフィール作成</strong> 初回起動時やプロフィールの作成時に、アバターとメニューの言語を選んでください。鉛筆のアイコンからアバターを変更できます。ニックネームはスペースを入れずに 10～24 文字で入力します。使えるのは半角の英字（A–Z、a–z）、数字（0–9）、記号（! ? . _ -）のみです。英大文字、数字、記号をそれぞれ 1 文字以上含めてください。まだ使われていないニックネームを選んでください。重複の確認では英字の大文字と小文字を区別しません。</p>

<p>「<strong>ゲームの準備に進む</strong>」は最初のプロフィールの作成時にのみ表示され、初期状態ではチェックが入っていません。「次へ」を選ぶと、ステップ 2～6 で設定を確認、変更できます。同じ設定のままステップ 7 に進むには、先にチェックを入れてください。</p>

<p><strong>初期設定</strong> · フルスクリーンで起動し、垂直同期はオン、フレームレートの上限は 60 FPS、視野角は 90°、レンダリング倍率は 2 倍です。4 項目の音量はすべて 100% です。入力デバイスは自動で選択されます。HUD の字幕の表示倍率は 65% です。</p>

<p><strong>2–6 · 画面 → グラフィック → サウンド → 操作 → インターフェース (HUD)</strong> 「戻る」と「次へ」でステップを移動できます。保存の確認が表示されたら、残したい変更を保存してください。ニックネームの保存後はランチャーを閉じても、最後に保存したステップから再開できます。</p>

<p><strong>7 · ゲームの準備</strong> まだファイルが手元にない場合は、各欄を変更せずに「次へ」を選んでください。ファイルを選択済みの場合は「次へ」で選択内容が適用されます。メインメニューの「プレイ」の下にある「ゲームの準備」から、いつでもこの画面を開けます。</p>

<p><strong>8–9 · チート → 情報</strong> チートの使用は任意です。「情報」画面で「作成」を選ぶと、メインメニューが開きます。</p>

<p>ランチャーがお手持ちのゲームの地域とバージョンを判別し、対応するコンパイル済みの <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 用実行ファイルを自動で選択します。お使いの PC でゲームのコードをコンパイルする必要はありません。 インポートが完了するまでお待ちください。案内が表示されたら、GPU 用のシェーダーを準備してからプレイを開始してください。</p>

<p>最初のプロフィールは必須です。追加のプロフィールの作成を取り消すには、進行状況バーの下の「キャンセル」を選び、2秒後に「中断」を選んでください。その後、どのプロフィールが選択されているか確認してください。</p>

<sub>関連項目 · <a href="#起動前の確認">起動前の確認</a> · <a href="#対応環境と動作要件">対応環境と動作要件</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#保存キャンセルリセット">保存、キャンセル、リセット</a> · <a href="#プロフィールアーカイブリセット">プロフィール</a></sub>

### プロジェクトの目的と配布条件

<p>目的。 ランチャーでファイルを準備し、プロフィールを選択して、保存した設定でゲームを起動できます。1 台の PC を複数人で使う場合は、プレイヤーごとにプロフィールを作ると、セーブデータや操作設定を分けて管理できます。</p>

<p>配布条件。 各コンポーネントの利用、改変、配布にはそれぞれのライセンスが適用されます。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の無償配布方針によって、各ライセンスが認める権利に新たな制限が加わることはありません。</p>

<p>このビルドで起動できるのは <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../marks/game.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a> のみです。ランチャーはエディションとバージョンに合ったランタイムを選びます。ランタイムは必須ファイルの <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final">SHA-256</a> を既知の値と照合します。別のゲームの名前を変更してもハッシュ値は変わりません。値が一致しない場合は起動できません。</p>

<sub>関連項目 · <a href="#お手持ちのゲームとシステムソフトウェア">お手持ちのゲームとシステムソフトウェア</a> · <a href="#リバースエンジニアリングと静的再コンパイル">リバースエンジニアリングと静的再コンパイル</a> · <a href="#相互運用性とコードの利用範囲">相互運用性とコードの利用範囲</a></sub>

### 作者への任意の支援

<p><a href="https://boosty.to/vasyanvc"><picture><img src="../marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> で <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の開発やテストを支援できます。作者名が <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> であることをご確認ください。支援は任意です。</p>

<p>利用条件の公平性。 支援の有無にかかわらず、アプリや各機能、アップデートを利用できます。支援によってゲームの権利や優先サポートが得られるわけではなく、機能の実装も保証されません。</p>

<p>月額支援は、このプロジェクトと今後の開発に役立てます。選んだランクの欄に私がニックネームを掲載します。月額支援の料金（2026年12月30日時点）。</p>

<p><strong>元帥</strong> — 5 000 ₽ · 65.00 USD · 61.00 EUR</p>

<p><strong>将軍</strong> — 2 500 ₽ · 33.00 USD · 31.00 EUR</p>

<p><strong>大尉</strong> — 1 000 ₽ · 13.00 USD · 12.20 EUR</p>

<p><strong>軍曹</strong> — 500 ₽ · 6.50 USD · 6.10 EUR</p>

<p><strong>二等兵</strong> — 250 ₽ · 3.30 USD · 3.10 EUR</p>

<p>支援者一覧には、<a href="https://boosty.to/vasyanvc/donate">単発の寄付</a>と金額（ルーブル）、続いて<a href="https://boosty.to/vasyanvc">月額支援</a>の上位ランクから順にニックネームが表示されます。パネルを広げると名前の検索やランクへの移動ができます。一覧は <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> が手動で更新します。支払い後に名前が自動で追加されることはありません。一覧は誰でも閲覧、ダウンロードできます。元のファイルを編集できるのは開発者アカウントの所有者だけです。</p>

<p>一覧は一般に公開されます。公開してもよいニックネームを選んでください。領収書や決済情報は公開しないでください。最新の料金は<a href="https://boosty.to/vasyanvc"><picture><img src="../marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>でご確認ください。</p>

<p>支援者一覧が空の場合は、まだ表示する名前がありません。一覧を取得できない場合は、インターネット接続を確認してホーム画面に戻ってください。更新後の一覧を見るには、拡大表示した QR コードを閉じ、一覧を折りたたんでください。プロジェクトへの支援は任意です。</p>

<p>支払い。 ランチャーは支払いを受け付けず、決済情報の入力も求めません。送金前に受取人、手数料、返金規定、決済サービスのプライバシー条件を確認してください。慈善寄付としての扱いや税制上の優遇は保証されません。法的な扱いは状況と適用法によって異なります。</p>

<sub>関連項目 · <a href="#費用をかけずに協力する方法と金銭的な支援">費用をかけずに協力する方法と金銭的な支援</a> · <a href="#プロジェクトの目的と配布条件">起動制限</a> · <a href="#インターネット接続アカウント登録サブスクリプション">インターネット接続、アカウント登録、サブスクリプション</a> · <a href="#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a> · <a href="#メインメニューと起動の流れ">メインメニューと起動の流れ</a></sub>

### Windows 11、Windows 10、PC の設定

<p>推奨システム。 最新の更新プログラムを適用し、正規のライセンスで認証した <a href="https://www.microsoft.com/windows/windows-11">Windows 11</a> x64 を使用してください。個人用 PC には Home または Pro が適しています。ランチャーに <a href="https://www.microsoft.com/microsoft-365">Microsoft 365</a> の契約は不要です。<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> のプロダクトキーを求めたり、ライセンス認証を管理したりすることもありません。</p>

<p><a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025">Windows 10</a> との互換性。 <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025">Windows 10</a> Home と Pro の標準サポートは 2025 年 10 月 14 日に終了しました。LTSC 版と拡張セキュリティ更新プログラムには別の日程が適用されます。互換性は OS のビルド、ドライバー、システムコンポーネントによって異なります。<a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025">Windows 10</a> のすべてのバージョンを検証したわけではありません。</p>

<p>ポータブル版には <a href="https://dotnet.microsoft.com/"><picture><img src="../marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> と <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> が含まれています。画面が真っ白な場合は、<code>App</code> フォルダーがあるか確認し、別のフォルダーにアーカイブを展開し直してください。ゲームには、グラフィックカードまたは PC のメーカーが提供する <a href="https://www.vulkan.org/"><picture><img src="../marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> 対応ドライバーが必要です。</p>

<sub>関連項目 · <a href="#windows-のハードウェア">Windows のハードウェア</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#証明書デジタル署名ファイル検証">証明書、デジタル署名、ファイル検証</a></sub>

### プロジェクトのメンテナンスとアップデート

<p>作者の役割。 <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> はこのゲーム向けの調整、ランチャーの画面、<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 設定との連携を担当しています。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> は <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> を基盤としています。リリースに関する判断はそれぞれのプロジェクトが独自に行います。</p>

<p>バージョンによる違い。 操作方法、HUD の配置、グラフィックス設定、データの準備手順は、原作や <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> を使った他のビルドと異なる場合があります。他のビルド向けの手順では、フォルダー、コマンド、設定形式が異なることがあります。</p>

<p>リリースの手順。 <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> が <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> に取り込む変更を選び、互換性を確認します。<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> の更新は自動では適用されません。更新前にプロフィールメニューでバージョンを確認し、リリースノートを読んでからプロフィールをエクスポートしてください。ランチャーの更新とゲームのパッチは別々に配布されます。</p>

<sub>関連項目 · <a href="#更新ダウンロード外部サイト">更新</a> · <a href="#リリースソースコードおよびサードパーティのランチャー">リリース、ソースコードおよびサードパーティのランチャー</a> · <a href="#証明書デジタル署名ファイル検証">証明書、デジタル署名、ファイル検証</a> · <a href="#対応環境と動作要件">対応環境と動作要件</a></sub>

<sub><b>インストールと地域</b></sub>

### お手持ちのゲームとシステムソフトウェア

<p>元のファイル。 ゲームの準備画面で、お手持ちのゲームから取得したフォルダーまたはパッケージを選びます。法令とライセンスで認められている場合は、手元のゲームのイメージをローカルに作成できます。地域と更新バージョンを合わせてください。異なるエディションのパッケージは互換性がない場合があります。</p>

<p>システムソフトウェア。 システムソフトウェアは別途用意してください。入手と使用の際は提供元の利用条件に従ってください。PUP ファイルのインストール手順はシステムソフトウェアの項目を参照してください。</p>

<p>検証。 「確認」を選ぶと、インストール済みのファイルの状態が更新されます。準備完了の表示は技術的なチェックに合格したことを示します。ゲームの入手元を証明したり、使用する権利を与えたりするものではありません。元のファイルと準備済みのファイルの保存場所は「データベース」で確認できます。</p>

<p>セーブデータ。 新しいプロフィールを作成するか、自分のアーカイブをインポートしてください。インポートやリセットの前に進行状況をバックアップしてください。元のゲーム、更新データ、個人ファイルは作業用ライブラリとは別に保管してください。</p>

<sub>関連項目 · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#システムソフトウェアのダウンロードとインストール">システムソフトウェアのダウンロードとインストール</a> · <a href="#zip7zrarpkg-のインポート">ZIP、7z、RAR、PKG のインポート</a></sub>

### メインメニューと起動の流れ

<p>はじめに。 メインメニューでプロフィールを選びます。「プレイ」ボタンが無効な場合は、その下の項目を確認します。まずゲームとシステムソフトウェアを確認し、次にシェーダーを準備してください。画面、グラフィックス、操作、HUD、サウンドはミッション開始前に設定できます。</p>

<p>変更の保存。 通常の設定は変更するとすぐに反映されます。変更を残すには「保存」を選択します。終了時に確認画面が表示された場合は、「保存」または「キャンセル」を選択します。名前付きのプリセットは別途作成します。</p>

<p>ホーム画面でレコードを選ぶと、音楽の一時停止と再生を切り替えられます。曲を読み込めなかった場合は、もう一度レコードを選んでください。波形をマウスや指でドラッグすると、再生位置を変更できます。レコードのボタンにフォーカスがあるときに Tab を押すと、再生バーに移動します。キーボードの左右の矢印キーで再生位置を 1 秒ずつ前後に移動できます。コントローラーでは、再生バーを選んで決定ボタンを押し、方向キーの左右で再生位置を調整します。調整を終えるには、決定ボタンか戻るボタンを押してください。</p>

<p>リンクと機能の提供状況。 上部の 3 つの QR コードから、<a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> の <a href="https://github.com/VasyanVC"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> プロフィール、<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> のリポジトリ、作者の <a href="https://boosty.to/vasyanvc"><picture><img src="../marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> ページを開けます。メインメニューには <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> へのリンクがあります。MOD と Native Sync は未対応です。<picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync との連携は <picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植時に追加する予定です。</p>

<sub>関連項目 · <a href="#初回設定とカスタマイズ">初回設定とカスタマイズ</a> · <a href="#オーバーレイの開閉とサイズ">オーバーレイの開閉とサイズ</a> · <a href="#更新ダウンロード外部サイト">更新</a> · <a href="#作者への任意の支援">作者への任意の支援</a> · <a href="#シェーダーキャッシュ起動準備">シェーダー</a></sub>

### ゲームの準備とバージョンの確認

<p>はじめに。 お持ちのゲームのファイルとシステムソフトウェアを指定してください。通常のプレイにはゲーム本編（1.00）で十分です。練習には同じ地域のアップデート 1.02 が必要です。ゲームの言語を選び、「確認して適用」を押します。初期設定中は「次へ」でも変更を適用できます。</p>

<p><strong>地域別のエディション。</strong>  PCSE00097（米国）、PCSB00213（欧州）、PCSB00232（ロシア・ポーランド）、PCSG00135（日本）は個別のフォルダーを使用します。ランチャーはバージョン 1.00 に対応する実行ファイルを自動で選びます。更新データ 1.02 とゲーム本編のタイトル ID が一致している必要があります。対応言語はエディションによって異なります。一部の拡張機能やチートは 1.02 向けです。</p>

<p>ゲームのエディションの切り替え。 「ゲームの準備」でインストール済みのエディションと言語を選びます。エディションを切り替えるときは「確認して適用」を押し、シェーダーの準備ができているか確認してください。ファイルを再度インポートする必要はありません。選択内容は使用中のプロフィールに保存されます。進行状況を分けたい場合は、別々のプロフィールを使ってください。</p>

<p>フォルダーとパッケージ。 展開済みの場合はゲームのフォルダーを指定します。パッケージの選択画面では PKG、<a href="https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5">ZIP</a>、<a href="https://www.7-zip.org/7z.html">7z</a>、<a href="https://www.rarlab.com/">RAR</a> を選べます。拡張子が合っていても、ファイルの内容が必要な構成になっていないと読み込めません。更新データだけではゲーム本体の代わりになりません。</p>

<p>検証が失敗した場合。 フォルダーにアクセスできるか、ドライブに空きがあるか、パッケージのバージョンが合っているかを確認してください。再インポートの前に進行状況をバックアップしてください。他の人の環境から取得したファイルを混ぜないでください。</p>

<p>PCSE00097 — English PCSB00213 — English, Deutsch, Français, Italiano, Español PCSB00232 — Русский, Polski PCSG00135 — 日本語</p>

<p>ファイルを選ぶ順序は自由です。PUP を選ぶと、まずシステムソフトウェアがインストールされます。ゲーム本編と更新データをまとめて取り込むには、タイトル ID が一致する app0 と patch0 が入った親フォルダーを選んでください。app0 を再度取り込んでも、同じタイトル ID の更新データ 1.02 は残ります。1.00 を別に起動するには、新しい空のフォルダーに ZIP を展開し、そちらで app0 だけを取り込んでください。</p>

<sub>関連項目 · <a href="#ランチャー言語ゲーム言語地域">ランチャー言語、ゲーム言語、地域</a> · <a href="#zip7zrarpkg-のインポート">ZIP、7z、RAR、PKG のインポート</a> · <a href="#システムソフトウェアのダウンロードとインストール">システムソフトウェアのダウンロードとインストール</a> · <a href="#シェーダーキャッシュ起動準備">シェーダー</a></sub>

### ZIP、7z、RAR、PKG のインポート

<p>「ゲームの準備」で「パッケージ」を選択します。ポータブル版には ZIP、7z、RAR の展開用に <a href="https://www.7-zip.org/"><picture><img src="../marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> が含まれています。PKG ファイルはそのまま選択できます。</p>

<p>同じアーカイブにまとめられるもの。 1 つのアーカイブには同じエディションのファイルだけを入れます。ゲーム本体 1 つと更新データ 1 つをまとめても、どちらか一方だけでも構いません。インポート時に PKG ファイルと sce_sys/param.sfo を含むフォルダーを探します。ゲームがアーカイブ内の <a href="https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5">ZIP</a> に入っている場合は、先にその <a href="https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5">ZIP</a> を別途展開してください。</p>

<p>手動での展開。 お手持ちのアーカイブを <a href="https://www.7-zip.org/"><picture><img src="../marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> で開き、「展開」を選んで別の空のフォルダーを指定します。フォルダー構成は維持してください。展開したファイルが PKG の場合はランチャーでそのファイルを選びます。展開済みのゲームの場合は、直下に sce_sys があるフォルダーを選びます。異なるエディションのフォルダーは統合しないでください。</p>

<sub>関連項目 · <a href="#インポートの制限と一時ファイル">インポートの制限と一時ファイル</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#データベース作業ファイルバックアップ">データベース</a></sub>

### インポートの制限と一時ファイル

<p>展開前の確認。 インポート機能がアーカイブ内の項目を確認します。暗号化された項目、リンク、重複するパス、展開先フォルダーの外を指すパスがある場合はインポートできません。上限は 50,000 項目、展開後の合計サイズは 8 GiB です。これらの制限は、このバージョンでのアーカイブのインポートに適用されます。</p>

<p><strong>ディスクの空き容量。</strong> ランチャーの一時フォルダーがあるドライブには、展開後のゲームファイルの容量に加えて 256 MiB 以上の空きが必要です。ライブラリを同じドライブに保存する場合は、その分の空き容量も確保してください。</p>

<p>展開後の確認。 展開の制限時間は 5 分です。展開後にファイルのパス、パッケージの種類、ゲームのエディションを確認します。通常の終了処理で作業用の一時フォルダーを削除します。これらの確認だけではファイルの出所を保証できません。信頼できる提供元のアーカイブを使用してください。</p>

<sub>関連項目 · <a href="#データベース作業ファイルバックアップ">データベース</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#zip7zrarpkg-のインポート">ZIP、<picture><img src="../marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z、<picture><img src="../marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR、PKG のインポート</a></sub>

### システムソフトウェアのダウンロードとインストール

<p><a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> のシステムソフトウェア 3.74 は、ダウンロードを選ぶと <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトから自動でインストールされます。未変更の PUP ファイルまたは準備済みの 3.74 のフォルダーも選べます。ランチャーは PUP のサイズと SHA-256 ハッシュ、またはフォルダー内の必須ファイル 3 点を検証します。他のバージョンにはまだ対応していません。</p>

<p>ダウンロードボタンの動作。 ランチャーはメーカーのページにアクセスし、システムアップデートを探します。提供状況はメーカーによって決まり、アドレス、対象地域、利用条件が変わる場合があります。ダウンロードに失敗した場合は、以前に正規の方法で入手した対応ファイルを選択できます。</p>

<p><a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/">PSVUPDAT.PUP</a> のリンクから <a href="https://www.sony.com/en/"><picture><img src="../marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のシステムソフトウェアの案内ページを開けます。</p>

<p>インストール後、ランチャーは必要なシステムファイルを 3 つ確認します。フォルダーがあっても未インストールと表示される場合は、<a href="https://www.sony.com/en/"><picture><img src="../marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトからアップデートをもう一度ダウンロードするか、未変更の PUP ファイルを選択してください。既存のフォルダーはそのまま残してください。</p>

<p>個別のアップデート。 システムソフトウェアの更新とゲームの更新は別々です。一方をインストールしても他方は更新されません。システムソフトウェアのダウンロードには、ステージ、セーブデータ、ゲームの更新データは含まれません。</p>

<sub>関連項目 · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#更新ダウンロード外部サイト">更新</a> · <a href="#証明書デジタル署名ファイル検証">証明書、デジタル署名、ファイル検証</a></sub>

### ランチャー言語、ゲーム言語、地域

<p>ランチャーの言語。 ゲームの言語を適用すると、ランチャーとオーバーレイも同じ言語に切り替わります。その後、プロフィールメニューで表示言語を変更できます。選択した言語はプロフィールに保存されます。ゲーム内のテキストと音声はお持ちの地域版によって異なります。</p>

<p>ゲームの言語。 選べる言語はエディションによって異なります。ゲームの言語を適用すると、画面の表示言語も変わります。メニューの言語を変えただけでは、セリフの音声は変わらず、翻訳データもダウンロードされません。</p>

<p>地域とデータの移行。 地域によってエディションが異なります。別のエディションにセーブデータを移す前にバックアップしてください。言語が同じでも、別のエディションで進行状況や更新データが使えるとは限りません。</p>

<sub>関連項目 · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#プロフィールアーカイブリセット">プロフィール</a> · <a href="#初回設定とカスタマイズ">初回設定とカスタマイズ</a> · <a href="#メインメニューと起動の流れ">メインメニューと起動の流れ</a></sub>

<sub><b>データとキャッシュ</b></sub>

### データベース、作業ファイル、バックアップ

<p>ファイルの場所。 「ゲームの準備」→「データベース」でインストール済みのエディションを選ぶと、元のパッケージ、展開したファイル、メディア、素材、システムソフトウェア、プロフィール、ランチャー、診断ファイルの場所を確認できます。「表示」でファイルを選択し、「開く」でフォルダーを開きます。表示される項目は利用可能なデータによって異なります。</p>

<p>ディスクへの書き込み。 インポート、展開、準備、設定変更、ゲームのプレイ時に PC 上のファイルが作成または更新されます。元のゲームイメージとシステム更新ファイルのコピーは別に保管してください。ライブラリは作業用の保存先です。</p>

<p>ファイルを移動する前に。 ゲームを終了し、ファイル操作が完了するまで待ってください。必要なプロフィールは個別にエクスポートします。移動後は以前のコピーを削除する前に、ライブラリが認識され、プロフィールと進行状況が正しく読み込まれることを確認してください。</p>

<sub>関連項目 · <a href="#プロフィールのアーカイブに含まれるデータ">プロフィールのアーカイブに含まれるデータ</a> · <a href="#データの処理場所とアクセス権">データの処理場所とアクセス権</a></sub>

### シェーダー、キャッシュ、起動準備

<p>目的。 シェーダーは GPU が画像を描画する際の処理を記述します。既知のパターンを事前に準備することで、シーンの初回表示時の負荷を軽減します。これは CPU 命令の変換とは別の処理です。</p>

<p>準備状況の確認。 ゲームとシステムソフトウェアの確認後にシェーダーのコンパイルを実行してください。ランチャーは準備の結果を確認し、完了したことを PC に記録します。「プレイ」ボタンが有効になるまでお待ちください。途中で中断すると、再実行が必要になる場合があります。</p>

<p>初回起動時の遅延。 事前準備を済ませても、シーンによっては初回表示時にドライバー側で追加の処理が必要になることがあります。特に更新やキャッシュの消去後に起こりやすくなります。</p>

<sub>関連項目 · <a href="#描画命令からフレームの生成まで">描画命令からフレームの生成まで</a> · <a href="#シェーダーコンパイルの仕組み">シェーダーコンパイルの仕組み</a> · <a href="#グラフィックフィルタリングシャープネス">グラフィック、フィルタリング、シャープネス</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a> · <a href="#不具合の調査と報告">不具合の調査と報告</a></sub>

### シェーダーコンパイルの仕組み

<p>GPUプログラム。 対応する GXP プログラムについて、<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> はグラフィックス命令を <a href="https://www.khronos.org/spirv/">SPIR-V</a> に変換します。<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> では <a href="https://www.vulkan.org/">Vulkan®</a> バックエンドがこの中間表現を受け取ります。内蔵の画像処理プログラムとゲームのリソースに由来するシェーダーは出所が異なります。</p>

<p>グラフィックスパイプラインの準備。 オブジェクトの描画に必要なシェーダーと、それに対応する描画ステートの組み合わせがグラフィックスパイプラインです。ランチャーは既知の組み合わせをあらかじめ構築します。次回以降の起動時には、ドライバーが以前のコンパイル結果を再利用できる場合があります。</p>

<p>「シェーダー準備完了」の意味。 既知のモジュールとコンパイルに成功したものを照合し、選択した倍率で省略したバリエーションは別に扱います。パイプラインの作成状況、エラー、ローカルの warm.txt を確認します。準備完了の表示は確認した設定にのみ適用されます。</p>

<p>シェーダーの再準備が必要な場合。 準備状況の記録には、実行ファイル、シェーダー一覧、描画倍率の情報が含まれます。ファイルのパス、サイズ、更新日時が PC 上に記録される場合もあります。ドライバーがキャッシュの一部を削除することがあります。準備完了の記録をコピーせず、移行先の PC でシェーダーを準備してください。 フォルダーを別の PC に移した場合や、GPU の交換またはドライバーの更新を行った場合は、ランチャーを開き直してください。案内が表示されたらシェーダーを再度準備します。ゲームの再インストールは不要です。</p>

<p>FSR のバージョンに関する警告が表示された場合は、FSR がオフでも「グラフィック」を開き、<a href="https://gpuopen.com/fidelityfx-super-resolution-3/">3.1.6</a> または <a href="https://gpuopen.com/fidelityfx-superresolution-2/">2.3.4</a> を選んでください。変更を保存し、シェーダーの準備ができているか確認してください。</p>

<sub>関連項目 · <a href="#計測値の確認と読み方">計測値の確認と読み方</a> · <a href="#reclassified-の仕組み">仕組み</a></sub>

↑ [目次](#目次)

## 04 PCゲームの設定

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/PLAYER.md">プレイヤーガイド</a> · <a href="../../i18n/ja/docs/Comparison.md">性能テストと回帰テスト</a></sub>

<sub><b>映像と性能</b></sub>

### PCゲームの設定

<p>映像の出力には独立した 3 つの設定があります。画面はウィンドウの表示先、描画デバイスはフレームを描く機器、描画解像度は出力前の画像サイズを決めます。</p>

<p>画面とグラフィック。 「画面」ではウィンドウモード、フレームレート、視野角、色を設定します。「グラフィック」では描画解像度、テクスチャフィルタリング、アンチエイリアス、シャープネスを調整します。</p>

<p>操作方法。 キーボードのキー、マウスボタン、ホイールの回転に操作を割り当てます。コントローラーのボタン配置を選び、スティックと振動を調整してください。操作ガイドは選択中の機器と割り当てに応じて変わります。振動の可否は機器と接続方法によって異なります。</p>

<p>HUDエディタ。 モードとシーンを選びます。プレビューでは各要素をドラッグして移動し、サイズや表示・非表示を変更できます。よく使う項目に星を付け、編集した配置と元の配置を比較してください。</p>

<p>音声とパフォーマンスの監視。 全体の音量と項目ごとの音量を調整できます。シンプルな FPS カウンターとフレーム時間の詳細表示を選べます。プレビューで表示位置とサイズを変更できます。</p>

<p>プロフィール。 設定、セーブデータ、ローカルのトロフィー、統計はプレイヤーごとに保存されます。移行するにはプロフィールをエクスポートしてください。ゲームプレイの変更機能が進行状況に影響することがあるため、事前にプロフィールをバックアップしてください。</p>

<sub>関連項目 · <a href="#pc-版とオリジナルの-ps-vita-版の違い">PC 版とオリジナルの PS Vita 版の違い</a> · <a href="#オーバーレイの開閉とサイズ">オーバーレイの開閉とサイズ</a> · <a href="#hudエディタお気に入りプリセット">インターフェース (HUD)</a> · <a href="#キーボードマウス操作ガイド">操作</a></sub>

### 画面、フレームレート、視野角

<p>ゲームウィンドウ。 「自動」ではプレイ中も <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> のメインディスプレイに合わせて表示先が切り替わります。表示先を固定するにはモニター名を選択します。一覧には縦横比、解像度、リフレッシュレート（Hz）が表示されます。FPS 上限は別に設定します。</p>

<p>フレームレートと同期。 原作の目標は 30 fps です。60 fps では、より短い間隔でフレームを準備する必要があります。垂直同期はフレームの表示を画面の更新に合わせるため、入力遅延に影響することがあります。</p>

<p>視野角。 同じシーンで元の視野角と変更後の視野角を比較します。視野角を広げると周囲がより広く見える一方、中央の物体は小さく見えます。屋内と屋外の両方で確認してください。</p>

<p>キャリブレーション。 暗い部分と明るい部分の両方があるフレームを選びます。比較用の境界線を動かし、どこで細部が見えなくなるかを確認してください。プレビューは画質調整の参考用で、ディスプレイの特性を測定するものではありません。</p>

<sub>関連項目 · <a href="#ゲーム中の画面音声モニタリング">ゲーム中の画面、音声、モニタリング</a> · <a href="#グラフィックフィルタリングシャープネス">グラフィック、フィルタリング、シャープネス</a> · <a href="#計測値の確認と読み方">計測値の確認と読み方</a></sub>

### グラフィック、フィルタリング、シャープネス

<p>初期設定の「自動」では性能の高い GPU が優先されます。内蔵 GPU や専用 GPU を手動で選ぶこともできます。SwiftShader が利用できる場合は、診断用に CPU 描画を試せます。モニターは「画面」で別に選択します。</p>

<p>画質プリセット。 5 種類のプリセットから選択します。枠と見出しで選択中の設定を確認できます。手動で調整する場合は「カスタマイズ」に切り替えられます。起動前に変更を保存してください。</p>

<p>プリセットの比較。 画像の上にあるメニューで作戦と 2 つの設定を選び、境界線を動かして同じ箇所を左右で比較します。2× または 4× で影やテクスチャを比較できます。プレビューはゲーム設定に影響しません。</p>

<p>影とライティング。 影の品質は 4 段階で、シャドウマップのサイズは三種類です。「最低」と「低」は 1024×1024 で、「低」では輪郭が滑らかになります。「中」は 2048×2048、「最高」は 3072×3072 です。影の位置はシーンの照明によって決まります。</p>

<p>テクスチャとモデル。 バージョン 1.02 ではテクスチャとモデルの詳細度をそれぞれ 5 段階で調整できます。表面の鮮明さや遠くの物体の見え方が変わります。バージョン 1.00 ではどちらも設定できません。</p>

<p><a href="https://gpuopen.com/fidelityfx-super-resolution-3/">AMD FSR</a>. <a href="https://gpuopen.com/fidelityfx-super-resolution-3/">AMD FSR</a> は初期設定ではオフです。オンにすると Native AA が選択されます。バージョンは <a href="https://gpuopen.com/fidelityfx-super-resolution-3/">3.1.6</a> と <a href="https://gpuopen.com/fidelityfx-superresolution-2/">2.3.4</a> から選べます。FSR は過去のフレームの情報を利用しますが、中間フレームは生成しません。グラフィックプリセットを切り替えても FSR の設定は維持されます。</p>

<p>モードの選択。 Native AA はシーン全体をフル解像度で処理します。描画するピクセル数は「品質」で約44%、「バランス」で約35%、「パフォーマンス」で25%です。どのモードでも同じサイズの画像に再構成します。割合は入力画像のピクセル数を示しています。FPS は CPU と GPU の負荷によって変わります。動く物体に残像が見える場合は、「品質」や Native AA を試すか、FSR をオフにしてください。</p>

<p>内部解像度。 ゲームは選択した解像度でシーンを描画し、ウィンドウに表示します。解像度を上げると細部が鮮明になる場合がありますが、GPU の負荷も増えます。描画倍率を変更すると、シェーダーの再準備が必要になる場合があります。</p>

<p>フィルタリングとアンチエイリアシング。 異方性フィルタリングの効果は遠くの地面の模様で確認します。<a href="https://github.com/iryoku/smaa">SMAA</a> のレベルは描画後の画像でコントラストの高い輪郭をどのように滑らかにするかを調整するものです。細い線や斜線で違いを確認してください。<a href="https://github.com/iryoku/smaa">SMAA</a> のレベルは解像度の倍率ではありません。</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/">AMD FidelityFX</a> <a href="https://gpuopen.com/fidelityfx-cas/">CAS</a> (シャープネス). このフィルターはコントラストに応じて鮮明さを調整する <a href="https://gpuopen.com/fidelityfx-cas/">CAS</a> を使用します。同じフレームの左右を比較し、輪郭の周囲に明るい縁やノイズが出る場合は値を下げてください。シャープ化は既存の輪郭を強調する処理であり、失われたテクスチャの細部は復元できません。</p>

<p>画面や描画デバイスを変更したら、起動前にシェーダーの準備状況を確認し、指示がある場合だけ準備をやり直してください。音声出力だけの変更では再コンパイルは不要です。</p>

<p>FSR 有効時は <a href="https://github.com/iryoku/smaa">SMAA</a> の設定と <a href="https://gpuopen.com/fidelityfx-cas/">CAS</a> のシャープネスを個別に変更することはできません。手動で調整するには FSR を無効にしてください。異方性フィルタリングは独立しています。</p>

<sub>関連項目 · <a href="#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a> · <a href="#画質設定の選び方">画質設定の選び方</a> · <a href="#シェーダーキャッシュ起動準備">シェーダー</a> · <a href="#計測値の確認と読み方">計測値の確認と読み方</a></sub>

### 画質設定の選び方

<p>推奨する順序。 まずウィンドウ設定と目標フレームレートを確認し、同じシーンでフレーム時間を測定します。内部解像度、フィルタリング、<a href="https://github.com/iryoku/smaa">SMAA</a> を個別に調整し、最後にシャープネスを調整します。細部の変化と輪郭のコントラストの変化を見分けやすくなります。</p>

<p><a href="https://github.com/iryoku/smaa">SMAA</a> の仕組み。 輝度の差から輪郭を検出し、周囲の輪郭とルックアップテーブルを使って混合比率を計算します。最後の処理で、その比率に従って隣接するピクセルの色を混ぜます。その後に強いシャープ化をかけると、輪郭が再び目立つことがあります。</p>

<p>比較する際の注意点。 プレビューでは静止画の細部を確認できます。動き、遅延、一時的な処理落ちは実際にステージをプレイして確認してください。プレビューに表示される数値はお使いの PC の測定結果ではありません。</p>

<sub>関連項目 · <a href="#グラフィックフィルタリングシャープネス">グラフィック、フィルタリング、シャープネス</a> · <a href="#計測値の確認と読み方">計測値の確認と読み方</a> · <a href="#画面フレームレート視野角">画面、フレームレート、視野角</a> · <a href="#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a></sub>

### 計測値の確認と読み方

<p>表示方法の選択。 「FPSのみ」はカウンターを常に表示したい場合に便利です。コンパクト表示ではフレーム間隔も確認できます。システム表示と詳細表示では負荷と処理時間を比較できます。「フレーム間隔」のグラフはフレーム時間の変化を示します。</p>

<p>数値の読み方。 安定した 60 fps では 1 フレームあたり約 16.7 ミリ秒、30 fps では約 33.3 ミリ秒です。グラフの山は処理に時間がかかったフレームを示します。1% low は平均値に表れにくい一時的なフレームレートの低下を確認するのに役立ちます。</p>

<p>プレビューと測定。 ランチャーには位置やサイズを調整するためのサンプル値が表示されます。実測値はプレイ中に表示されます。同じ場面を同様の条件で比較し、設定は一度に 1 項目ずつ変更してください。</p>

<p>表示がミニマップに重なる場合は、オーバーレイの「画面」から「モニタリング」を開き、水平・垂直方向の位置やサイズ（75～150%）を調整します。非表示にするには「オフ」を選びます。</p>

<sub>関連項目 · <a href="#パフォーマンスとフレーム時間">パフォーマンスとフレーム時間</a> · <a href="#ゲーム中の画面音声モニタリング">ゲーム中の画面、音声、モニタリング</a> · <a href="#画質設定の選び方">画質設定の選び方</a> · <a href="#不具合の調査と報告">不具合の調査と報告</a></sub>

<sub><b>操作と操作ガイド</b></sub>

### キーボード、マウス、操作ガイド

<p>操作の割り当て変更。 入力機器と操作を選び、割り当てたいキーまたはボタンを押します。マウスホイールを上に回しても下に回しても、同じ操作になります。ホイールの押し込みには別の操作を割り当てられます。変更後はほかの割り当ても確認してください。</p>

<p>状況に応じた操作。 短押しと長押しで別の操作ができます。例えば、ボタンを押す長さでリロードと周囲の物に対する操作を使い分けられます。キーボードでは、伏せる動作に専用のキーを割り当てられます。</p>

<p>ラベル。 操作ガイドには現在の配置が反映されます。予想と違う記号が表示された場合は、プロフィール、入力機器、保存した変更を確認してください。HUD のアイコンの大きさと操作の割り当ては別々に設定できます。</p>

<p>「自動」では操作した機器に入力元が切り替わります。キーを押すかマウスを動かし、次にコントローラーのボタンを押すかスティックを倒して、操作ガイドが切り替わることを確認してください。両方の機器の移動量は合算されません。標準の配置に対応しない機器では「カスタム機器」を選び、各ボタンと各軸の両方向に操作を割り当てます。</p>

<p>オーバーレイで本体の前面図または背面図を開きます。強調表示された部分をクリックすると対応する操作グループに移動します。変更した割り当てを一つだけ元に戻すには、その行を右クリックして「割り当てをリセット」を選びます。</p>

<sub>関連項目 · <a href="#操作割り当てアイコン">操作、割り当て、アイコン</a> · <a href="#オーバーレイの開閉ボタンと入力機器">オーバーレイの開閉ボタンと入力機器</a> · <a href="#コントローラースティックモーション振動">ゲームパッド</a> · <a href="#hudエディタお気に入りプリセット">インターフェース (HUD)</a></sub>

### コントローラー、スティック、モーション、振動

<p>レイアウト。 Gaming Station、Play Box、Portable Console を選ぶと、ボタンの記号が変わります。選択した色で接続状態と利用できる機能を確認できます。ボタンを押すと割り当てた操作が強調表示され、スティックの動きは図に反映されます。</p>

<p>デバイス情報。 ランチャーは使用するコントローラーを選ぶために、<a href="https://github.com/libsdl-org/SDL">SDL</a> で機器 ID、種類、接続方式、振動やジャイロへの対応状況を読み取ります。診断には各軸の値とボタンの状態を使用します。ジャイロテストでは 3 軸の角速度を読み取ります。これらの値はプレイヤーの PC 上で処理されます。</p>

<p>入力テスト。 感度を変更する前に「スティックをテスト」と、利用できる場合は「ジャイロをテスト」を選んでください。静止状態の値を確認し、次にスティックを動かしたり、コントローラーを傾けたりしてみてください。アイコンの配置を変えても、取得できないセンサー入力を補うことはできません。</p>

<p>フィードバック。 振動のオン・オフと強さはローカルプレイ中の出来事に適用されます。振動モーターや対応する効果は機器によって異なります。反応がない場合は、選択中のコントローラーと振動設定を確認してください。振動の動作はメーカー、機種、ハードウェアのリビジョン、ドライバー、接続方法によって異なります。</p>

<p><a href="https://wiki.libsdl.org/SDL3/SDL_GamepadType">Gaming Station Controller</a> — DualShock 3, DualShock 4, <a href="https://www.playstation.com/en-us/accessories/dualsense-wireless-controller/">DualSense</a>. <a href="https://wiki.libsdl.org/SDL3/SDL_GamepadType">Play Box Controller</a> — <a href="https://www.xbox.com/">Xbox 360</a>, <a href="https://www.xbox.com/"><picture><img src="../marks/xbox.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Xbox</a> One, <a href="https://www.xbox.com/">Xbox</a> Series. <a href="https://wiki.libsdl.org/SDL3/SDL_GamepadType">Portable Console Controller</a> — Switch Pro, <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../marks/controller.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> (L/R), <picture><img src="../wiiu-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller.</p>

<p>名前はボタン配置の種類を表します。使える軸、ボタン、センサーは <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> と <a href="https://github.com/libsdl-org/SDL">SDL</a> の認識結果によって異なります。<picture><img src="../wiiu-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller には対応ドライバーかアダプターが必要です。<a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../marks/controller.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> 単体にはスティックが 1 本しかありません。2 本使うには左右の <a href="https://www.nintendo.com/us/gaming-systems/switch/">Joy-Con</a> を 1 台のコントローラーとして認識させます。</p>

<sub>関連項目 · <a href="#操作割り当てアイコン">操作、割り当て、アイコン</a> · <a href="#キーボードマウス操作ガイド">操作</a> · <a href="#オーバーレイの開閉ボタンと入力機器">オーバーレイの開閉ボタンと入力機器</a> · <a href="#hudエディタお気に入りプリセット">インターフェース (HUD)</a> · <a href="#変更の確認">変更の確認</a></sub>

### HUDエディタ、お気に入り、プリセット

<p>シーン選択。 「作戦」「タイムトライアル」「敵部隊」からモードを選び、サムネイルまたは矢印で切り替えます。比較画面では元の画像と編集した配置が並びます。プレビューを切り替えても、ミッションの開始やプロフィールでの解放は行われません。</p>

<p>カタログ。 要素名で検索できます。星のアイコンでお気に入りを切り替え、目のアイコンでゲーム内の表示を切り替えます。お気に入りから外しても、要素は一覧に残り、表示設定も変わりません。</p>

<p>「撃破マーカー」は個別にオンとオフを切り替えられます。「ヒットマーカー」を動かすと、両方のマーカーが一緒に移動します。「姿勢表示」の位置と大きさは個別に調整できます。</p>

<p>プレビュー画面での編集。 要素を選んで移動し、大きさを調整します。細かい位置合わせにはグリッドと全画面表示を使ってください。フローティングパネルは折りたたむか、見出しをドラッグして編集中の領域の外に移動できます。</p>

<p>操作ガイドとボタン。 ボタンの大きさと不透明度、操作時のメッセージ、スキップの案内を確認してください。短いラベルと長いラベルを比べてみてください。表示を有効にしても、特定の出来事が起きたときだけ表示される通知があります。</p>

<p>保存。 別の配置を使う場合は、プリセットに名前を付けてプロフィールに保存します。リセットする前に選択中のプリセットを確認してください。配置と外観はエディターで設定し、表示のタイミングはゲーム内の出来事によって決まります。</p>

<sub>関連項目 · <a href="#hud-の表示条件と動画のスキップ">HUD の表示条件と動画のスキップ</a> · <a href="#キーボードマウス操作ガイド">操作</a> · <a href="#保存キャンセルリセット">保存、キャンセル、リセット</a> · <a href="#ランチャーhudボタンの書体">ランチャー、HUD、ボタンの書体</a></sub>

### HUD の表示条件と動画のスキップ

<p>操作ガイド。 操作アイコンは現在のボタン割り当てに合わせて変わります。対応する HUD グループで位置を調整してください。拡大・縮小するときは、長い名前や数字、キーの記号が収まる余白を確保し、各ゲームモードで配置を確認してください。</p>

<p>一時的に表示される要素。 装備変更の表示、警告、操作案内はゲーム内の出来事に応じて表示されます。要素を有効にすると、条件を満たしたときに表示されます。エディターでは位置を調整しやすいように表示例が残ることがあります。</p>

<p>バージョン 1.02 では、敵の撃破が自分の戦果として記録されると、クロスヘアまたはヒットマーカーが一瞬赤くなります。攻撃が命中しただけでは赤くなりません。</p>

<p>姿勢を変えると、キャラクターのシルエットと割り当てたボタンのアイコンが約 1 秒間表示されます。シルエットは変更後の姿勢を示し、キャラクターによって形が異なる場合があります。</p>

<p>武器を切り替えると、両方の武器スロットが約 2 秒間表示されます。使用中の武器は明るく表示されます。</p>

<p>動画。 動画をスキップするには、表示されたボタンを枠がいっぱいになるまで押し続けます。途中で離すとキャンセルされます。</p>

<sub>関連項目 · <a href="#hudエディタお気に入りプリセット">インターフェース (HUD)</a> · <a href="#コントローラースティックモーション振動">ゲームパッド</a></sub>

<sub><b>音声</b></sub>

### 音声の試聴と同期

<p>自動設定では <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> の既定の音声出力を使用します。特定のヘッドホンやスピーカーを使う場合は、一覧から名前を選びます。機器を取り外して音が出なくなった場合は、自動設定に戻してゲームを再起動してください。</p>

<p>音量設定。 マスター音量は音声全体に適用されます。効果音、ボイス、音楽の音量は個別に調整できます。マスター音量がゼロのときは、個別の音量を上げても音は出ません。</p>

<p>ヘッドホンを外しても音が出ない場合は <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> の音量ミキサーでゲームの出力と音量を確認してください。ミュートは出力ごとに異なる場合があります。</p>

<p>プレビュー。 スピーカーのボタンで各チャンネルを確認できます。ボイスのサンプルは、ランチャーの表示言語がロシア語の場合はロシア語、それ以外の場合は英語で再生されます。ゲーム内のセリフの言語は、エディションとゲームの言語設定によって決まります。</p>

<p>同期。 オフセットで映像に対する音声のタイミングをミリ秒単位で調整します。少しずつ変更し、同じ場面で比較してください。出力機器を変更した後も同期を確認してください。</p>

<p>ランチャーの音楽はゲームとは別に音量を調整できます。レコードをクリックすると一時停止と再生を切り替えます。スピーカーは再生を止めずに消音します。音量はスライダーか、その上でマウスホイールを使って調整します。</p>

<sub>関連項目 · <a href="#ゲーム中の画面音声モニタリング">ゲーム中の画面、音声、モニタリング</a> · <a href="#保存キャンセルリセット">保存、キャンセル、リセット</a> · <a href="#変更の確認">変更の確認</a> · <a href="#不具合の調査と報告">不具合の調査と報告</a></sub>

↑ [目次](#目次)

## 05 ゲーム内のオーバーレイと設定

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/PLAYER.md">プレイヤーガイド</a> · <a href="../../i18n/ja/SUPPORT.md">サポート</a></sub>

<sub><b>操作</b></sub>

### オーバーレイの開閉とサイズ

<p>オーバーレイの操作ガイドには現在のショートカットが表示されます。表示されたキーやボタンを押すと、パネルを開閉できます。タブはトロフィー、画面、音声、操作、チートの 5 つです。</p>

<p>表示中もゲームは進行します。必要なら先に一時停止してください。上部にはアバター、ニックネーム、言語、使用中の入力機器が表示されます。</p>

<p>右端をドラッグすると、パネルの表示倍率を 70～140% の範囲で調整できます。右端をダブルクリックすると 100% に戻ります。HUD の大きさは変わりません。</p>

<p>ウィンドウ表示と全画面表示を切り替えられます。ゲームを終了するときは確認画面が表示されます。終了を確定すると未保存の進行状況が失われる場合があります。</p>

<p>タブの内容にポインターを合わせ、マウスホイールでスクロールします。矢印付きの見出しをクリックすると、項目を開閉できます。画面設定のモニタリングもこの方法で開けます。</p>

<sub>関連項目 · <a href="#操作割り当てアイコン">操作、割り当て、アイコン</a> · <a href="#オーバーレイの開閉ボタンと入力機器">オーバーレイの開閉ボタンと入力機器</a> · <a href="#ゲーム中の画面音声モニタリング">ゲーム中の画面、音声、モニタリング</a> · <a href="#トロフィーの進行状況と攻略">トロフィーの進行状況と攻略</a></sub>

### オーバーレイの開閉ボタンと入力機器

<p>「操作」で機器を選び、「オーバーレイの開閉ボタン」を展開して「開く／閉じる」を選びます。新しいキーまたはコントローラーのボタンを押します。</p>

<p>スティックの軸、マウスホイール、マウスボタンではオーバーレイを開閉できません。プレイ中に誤って開かないよう、未使用のキーかボタンを選んでください。</p>

<p>開閉できない場合は入力元を確認してください。キーボード、ゲームパッド、カスタム機器の割り当ては別々です。ボタンの横にあるリセットアイコンで初期設定に戻せます。</p>

<sub>関連項目 · <a href="#操作割り当てアイコン">操作、割り当て、アイコン</a> · <a href="#キーボードマウス操作ガイド">操作</a> · <a href="#コントローラースティックモーション振動">ゲームパッド</a> · <a href="#オーバーレイの開閉とサイズ">オーバーレイの開閉とサイズ</a></sub>

### 操作、割り当て、アイコン

<p>「操作」で操作名を検索します。同じ操作でもキーボードとマウス、ゲームパッド、カスタム機器で割り当てが異なる場合があります。攻略ガイドのボタン配置が違う場合は、操作の内容を手掛かりに探してください。</p>

<p>例えば「ポーズ」の横にある入力元のアイコンを確認します。アイコンの種類を変更すると操作ガイドの見た目が変わります。割り当て自体を変更するには、操作の行を選んで入力を設定し直します。</p>

<p>操作ガイドの表示が予想と違う場合は、プロフィールと「自動」で最後に使った入力機器を確認し、「操作」の割り当てと HUD の表示を照らし合わせます。オーバーレイには専用の「開く／閉じる」操作があります。</p>

<sub>関連項目 · <a href="#キーボードマウス操作ガイド">操作</a> · <a href="#オーバーレイの開閉ボタンと入力機器">オーバーレイの開閉ボタンと入力機器</a> · <a href="#コントローラースティックモーション振動">ゲームパッド</a> · <a href="#hudエディタお気に入りプリセット">インターフェース (HUD)</a></sub>

<sub><b>プレイ中の変更</b></sub>

### ゲーム中の画面、音声、モニタリング

<p>オーバーレイでの変更はすぐに反映されます。画面と音声出力の選択はゲームを起動したプロフィールに保存されます。終了後にランチャーで同じプロフィールを開いてください。オーバーレイでの変更を手動で保存する必要はありません。</p>

<p>オーバーレイでは画面と音声出力先を選び、色、マスター音量、音声の遅延を調整できます。オーバーレイで視野角やチャンネル別の音量を調整するには、バージョン 1.02 が必要です。描画に使う GPU はゲームの起動前にランチャーで選んでください。</p>

<p>ランチャーの「サウンド」でスピーカーのアイコンを選ぶと、各チャンネルの音を確認できます。右側のリセットボタンは、その項目だけを初期値に戻します。マスター音量の初期値は 100% です。セリフが聞き取りにくい場合は、音楽や効果音の音量を下げてください。</p>

<p>プレイ中にモニターやヘッドホンを接続したら、オーバーレイで「画面」または「音声」を開きます。機器一覧の横にある円形の矢印ボタンを押し、機器を選んでください。行にポインターを合わせると、その機器の名前が省略されずに表示されます。</p>

<sub>関連項目 · <a href="#変更の確認">変更の確認</a> · <a href="#画面フレームレート視野角">画面、フレームレート、視野角</a> · <a href="#計測値の確認と読み方">計測値の確認と読み方</a> · <a href="#音声の試聴と同期">音声の試聴と同期</a> · <a href="#保存キャンセルリセット">保存、キャンセル、リセット</a></sub>

### トロフィーの進行状況と攻略

<p>「トロフィー」には全 34 件のトロフィーが表示されます。カウンターを開いてグレードを選んでください。「未獲得」「獲得済み」で絞り込んでも記録は消えません。</p>

<p>カードのカウンターは目標の達成状況を示します。例えば 3 / 5 なら残りは 2 段階です。獲得状況は鍵のマークで確認できます。プラチナトロフィーの獲得には残り 33 件のトロフィーが必要です。</p>

<p>未獲得のトロフィーは、カップの下にある矢印から攻略ガイドを開けます。獲得後に矢印は消えます。ランチャーでは「攻略ガイド」を選ぶと一覧が開きます。オーバーレイでは「ガイド」を選ぶと <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../marks/stratege.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a> の一覧が表示されます。</p>

<p>トロフィーのカードにポインターを合わせてスクロールします。目当てのトロフィーが見つからない場合は、カウンターにポインターを合わせ、先頭の行を選んですべてのグレードを表示します。選択中の状態フィルターはもう一度押すと解除できます。絞り込みを変更すると一覧の先頭に戻ります。</p>

<sub>関連項目 · <a href="#トロフィーコレクションとステータス">トロフィーコレクションとステータス</a> · <a href="#トロフィーのリンクと外部の攻略ガイド">トロフィーのリンクと外部の攻略ガイド</a> · <a href="#チートトレーニング進行状況の変化">チート</a></sub>

### 保存、キャンセル、リセット

<p>ランチャーのツールバーで「元に戻す」を選ぶと、直前の変更を取り消せます。「リセット」を選ぶとセクション全体の設定が初期値に戻ります。値の横にリセットアイコンがある場合は、その値だけを初期値に戻せます。</p>

<p>保存の確認に制限時間はありません。「保存」で変更を確定し、「キャンセル」で変更前の値に戻します。プロフィールはリセットされません。</p>

<p>「チート」には、一時的に効果を発揮するものと、記録を書き換えるものがあります。まずプロフィールをエクスポートしてバックアップを取ってください。記録を変更する前に、使用中のプロフィールを確認し、確認ボタンが押せるようになるまでお待ちください。</p>

<sub>関連項目 · <a href="#プロフィールアーカイブリセット">プロフィール</a> · <a href="#ゲーム内でのチートの適用方法">ゲーム内でのチートの適用方法</a> · <a href="#進行状況をリセットするとどうなるか">進行状況をリセットするとどうなるか</a></sub>

↑ [目次](#目次)

## 06 プロフィールと進行状況

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/Profiles.md">プロフィール、セーブデータ、トロフィー</a> · <a href="../../i18n/ja/docs/Reports.md">問題を報告する</a></sub>

<sub><b>セーブ</b></sub>

### プロフィール、アーカイブ、リセット

<p>27 種類のアバターから選択できます。選択中のプレイヤーの名前とアバターはランチャーとオーバーレイに表示されます。プロフィール変更前にゲームを終了してください。プロフィールの横にある歯車アイコンから「プロフィール設定」を開きます。「編集」を選び、ニックネームやアバターを変更して保存します。ここではプレイ時間や統計も確認できます。この設定は最初のプロフィールを作成するときに一度だけ適用されます。保存した変更は再起動後も維持されます。追加またはインポートしたプロフィールには、それぞれの設定が使われます。</p>

<p>プロフィールを追加するときは、「次へ」を選ぶと名前が保存されます。保存後に設定が中断された場合は、最後に保存した手順から再開します。「キャンセル」を選ぶと確認画面が開きます。「続ける」を選ぶと設定に戻ります。「中断」を選ぶと作成中のプロフィールが削除されます。インポート後は、同じアーカイブを再び開く前にプレイヤー一覧を確認してください。</p>

<p>使用中のプロフィール。 起動前に名前とアバターを確認してください。操作・画面・音声の設定、HUD の配置、成績、セーブデータは選択中のプロフィールに保存されます。同じ PC 上のプロフィール間では、準備済みのゲームファイルを共有できます。</p>

<p>エクスポートとインポート。 エクスポートすると、プロフィール名、設定、ゲームの進行状況を含む <a href="https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5">ZIP</a> ファイルが作成されます。ランチャーは既存のファイルを上書きしないため、新しいファイル名を指定してください。バックアップは他の人がアクセスできない場所に保管し、インポート後にセーブデータとプリセットを確認してください。「転送」で ZIP ファイルをインポートすると、別のプロフィールが作成され、そのプロフィールに切り替わります。ニックネームがすでに使われている場合は、末尾に番号が付きます。既存のプロフィールの設定は変わりません。</p>

<p>リセットと削除。 進行状況をリセットすると、ゲームの成績やトロフィーが初期化されます。個別の設定は各メニューでリセットしてください。プロフィールを削除すると、選択したプロフィールのデータがすべて削除されます。最後のプロフィールを削除する前に、別のプロフィールを作成してください。</p>

<sub>関連項目 · <a href="#初回設定とカスタマイズ">初回設定とカスタマイズ</a> · <a href="#プロフィールのアーカイブに含まれるデータ">プロフィールのアーカイブに含まれるデータ</a> · <a href="#進行状況をリセットするとどうなるか">進行状況をリセットするとどうなるか</a> · <a href="#データベース作業ファイルバックアップ">データベース</a></sub>

### プロフィールのアーカイブに含まれるデータ

<p>ファイル選択。 エクスポートの対象はプロフィールの形式で指定された移行用ファイルです。セーブデータ、ローカルのトロフィー、設定、HUD のプリセット、統計情報などが含まれます。ゲームライブラリとシステムソフトウェアのインストーラーは含まれません。</p>

<p>選択したアバター、ボタンの割り当て、保存済みのグラフィックプリセット、プレイ時間のデータがあれば、これらも ZIP ファイルに含まれます。インポート後は、選択されているモニター、音声出力デバイス、コントローラーを確認してください。</p>

<p>インポート時の確認。 <a href="https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5">ZIP</a> には、形式のバージョン、タイトル ID、プロフィール名、ファイルサイズ、<a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final">SHA-256</a> ハッシュ値を記載したマニフェストがあります。インポート時にアーカイブの構造、必須項目の有無、マニフェストとの整合性を確認します。重複する項目や想定外の項目があるとインポートできません。</p>

<p>アーカイブ内の個人情報。 ハッシュ値でマニフェストとの相違は検出できますが、作成者の本人確認や内容の秘匿はできません。エクスポートした <a href="https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5">ZIP</a> は暗号化されていません。プロフィールを移す前に、保存先とそのバックアップに誰がアクセスできるか確認してください。</p>

<sub>関連項目 · <a href="#データベース作業ファイルバックアップ">データベース</a> · <a href="#データの処理場所とアクセス権">データの処理場所とアクセス権</a> · <a href="#進行状況をリセットするとどうなるか">進行状況をリセットするとどうなるか</a></sub>

### 進行状況をリセットするとどうなるか

<p>変更の対象となるデータ。 リセットすると、使用中のプロフィールのセーブデータ、トロフィーの記録、チートのローカルスナップショット、プレイ時間、戦闘統計が初期化されます。実行前に、選択中のプレイヤーを確認してください。</p>

<p>保持されるデータ。 進行状況をリセットしても、ランチャーの設定と HUD の配置ファイルは変わりません。グラフィック、音声、操作の設定は、それぞれの設定画面で初期状態に戻せます。</p>

<p>残るデータ。 リセットすると以前の記録がプロフィール内のバックアップフォルダーに移動することがあります。ディスク上のデータを復元できないように消去する機能ではありません。別途エクスポートしたアーカイブも保存先に残ります。</p>

<sub>関連項目 · <a href="#プロフィールのアーカイブに含まれるデータ">プロフィールのアーカイブに含まれるデータ</a> · <a href="#ゲーム内でのチートの適用方法">ゲーム内でのチートの適用方法</a></sub>

<sub><b>結果と報酬</b></sub>

### プレイ時間と統計

<p>起動履歴。 ランチャーには合計プレイ時間と、記録されている最初と直近の起動日時が表示されます。他のデバイスでのプレイ時間や記録開始前のプレイ時間は含まれない場合があります。</p>

<p>合計値。 戦闘統計は各モードで記録した撃破、ヘッドショット、装備の使用、移動などを集計します。内訳と合計に同じ記録が含まれることがあるため、両者を足さないでください。</p>

<p>制限事項。 一部の数値はゲーム内で新たな出来事が発生してから記録されます。古いセーブデータには、履歴全体の復元に必要なカウンターがない場合があります。リセットや成績の編集は比較結果に影響することがあります。</p>

<sub>関連項目 · <a href="#プロフィールアーカイブリセット">プロフィール</a> · <a href="#トロフィーコレクションとステータス">トロフィーコレクションとステータス</a> · <a href="#トロフィーの獲得日時とプレイ時間の見方">トロフィーの獲得日時とプレイ時間の見方</a></sub>

### トロフィーコレクションとステータス

<p>トロフィー通知の右側にオーバーレイの開閉ボタンが表示されます。そのボタンを押し、「トロフィー」を開いて獲得したトロフィーを確認してください。</p>

<p>コレクション。 使用中のプロフィールで「トロフィー」を開きます。獲得状態やグレードで絞り込めます。項目が見つからない場合は、まずフィルターと選択中のプロフィールを確認してください。</p>

<p>ローカルに保存される記録。 トロフィーの獲得状態と日時は現在のプロフィールの記録です。チートの操作で一覧が変わる場合があります。ローカルのトロフィーは変更を加えずにクリアしたことの証明にはならず、公式アカウントとも同期されません。</p>

<p>プロフィールでトロフィーの項目を開き、グレード一覧の下の「すべてのトロフィー」を選びます。右のオレンジ色の数字は目標で、達成すると左の数字もオレンジ色になります。</p>

<sub>関連項目 · <a href="#トロフィーの進行状況と攻略">トロフィーの進行状況と攻略</a> · <a href="#トロフィーの獲得日時とプレイ時間の見方">トロフィーの獲得日時とプレイ時間の見方</a> · <a href="#トロフィーのリンクと外部の攻略ガイド">トロフィーのリンクと外部の攻略ガイド</a> · <a href="#プロフィールのアーカイブに含まれるデータ">プロフィールのアーカイブに含まれるデータ</a></sub>

### トロフィーの獲得日時とプレイ時間の見方

<p>トロフィーの獲得日時。 トロフィーの獲得日時は <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> のタイムゾーンに合わせて表示されます。表示形式はランチャーの言語によって変わります。タイムゾーンを変更すると、午前 0 時前後に獲得したトロフィーの日付が 1 日ずれることがあります。</p>

<p>日時が表示されない場合。 日時の記録がない場合や無効な場合は日付欄が空白になります。ランチャーが代わりに当日の日付、プロフィールのインポート日、攻略ガイドの公開日を表示することはありません。正確な日時が不明でも、トロフィーは獲得済みと表示されることがあります。</p>

<p>所要時間。 1 分未満は秒、1 分以上は分と秒、1 時間以上は時間と分で表示します。1 時間以上の場合、秒は切り捨てます。横線は有効な値がないことを示します。最初の起動から最後の起動までの期間には休憩も含まれるため、プレイ時間とは異なります。</p>

<p>攻略ガイドの使い方。 トロフィー名と獲得条件をランチャーの表示と照合してください。家庭用ゲーム機向けの攻略ガイドを使う場合は、必要な操作を特定し、「操作」画面で現在の割り当てを確認してください。リンクが切れても PC 上のトロフィーの獲得状態は変わりません。</p>

<sub>関連項目 · <a href="#プレイ時間と統計">プレイ時間と統計</a> · <a href="#トロフィーのリンクと外部の攻略ガイド">トロフィーのリンクと外部の攻略ガイド</a></sub>

### トロフィーのリンクと外部の攻略ガイド

<p>ランチャーの表示言語がロシア語の場合、トロフィーのリンクから <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../marks/stratege.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a> が開きます。ほかの言語では <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/">PlayStationTrophies</a> の英語の攻略ガイドが開きます。ガイドの先頭が表示された場合は、トロフィーの英語名でページ内を検索してください。オーバーレイではすべての言語で <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies">Stratege</a> が開きます。</p>

<p>リンクの掲載条件。 これらのリンクは参考情報です。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の作者は各サイトと宣伝契約を結んでおらず、紹介料も受け取っていません。また、サイト運営者の代理人でもありません。</p>

<p>リンクに含まれる情報。 ランチャーはユーザーが操作したときだけ、既定のブラウザーでリンクを開きます。リンクは特定のトロフィーを指す場合がありますが、ニックネーム、獲得状況、日時、セーブデータ、プレイヤーの統計は含みません。トロフィーは攻略サイトを開かずにローカルで確認できます。</p>

<p>外部サイトの利用規約。 リンクを開くと、ブラウザーが選択したサイトに接続します。利用条件、リクエストの処理方法、Cookie の方針はサイト運営者が定めます。攻略ガイドの作者などの権利者は各自の資料に対する権利を保持します。掲載内容、広告、サイトの稼働状況、情報の正確性は <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の管理外です。</p>

<sub>関連項目 · <a href="#トロフィーの進行状況と攻略">トロフィーの進行状況と攻略</a> · <a href="#更新ダウンロード外部サイト">更新</a></sub>

<sub><b>進行状況の変更</b></sub>

### チート、トレーニング、進行状況の変化

<p>ゲームプレイ。 戦闘用のチートを有効にすると、一時的なセーブデータが使われます。そのセッションの進行状況は通常のセーブデータに引き継がれません。ムービーのスキップだけでは練習モードになりません。</p>

<p>結果。 レベル、ミッションの解放状況、星、スコア、タイム、トロフィーは選択中のプロフィールに保存されます。確定前に使用中のプロフィールを確認してください。試すときは別のプロフィールを使ってください。</p>

<p>結果のリセット。 有効にする前の値が保存されていれば、リセット時にその値が復元されます。スナップショットがない場合、選択した成績が初期値に戻ることがあります。復元によって新しい成績が上書きされる場合があるため、先にバックアップをエクスポートしてください。</p>

<p>トレーニング。 「常にトレーニングを提案する」をオンにすると、該当のメニューを開くたびにトレーニングの案内が表示されます。オフにすると元の動作に戻ります。トレーニングをやり直すためにプロフィールを消去する必要はありません。</p>

<sub>関連項目 · <a href="#ゲーム内でのチートの適用方法">ゲーム内でのチートの適用方法</a> · <a href="#プロフィールのアーカイブに含まれるデータ">プロフィールのアーカイブに含まれるデータ</a> · <a href="#保存キャンセルリセット">保存、キャンセル、リセット</a></sub>

### ゲーム内でのチートの適用方法

<p>反動・拡散なし。 練習中は、腰撃ち時と照準器を使うときの反動や弾のばらつきの有無をオーバーレイで切り替えられます。</p>

<p>作戦。 「味方を無敵にする」は、通常のダメージから味方を守るための設定です。戦闘中の効果はまだ確認できていません。シナリオ上のイベントでキャラクターが退場することがあります。「ムービーをスキップ」を使うと、「作戦」のムービー全 10 本をスキップできます。ゲームエンジンで描画されるシーンとリザルト画面は引き続き表示されます。</p>

<p>オンとオフの切り替え。 ランチャーはゲームプレイに影響するチートの設定をプロフィールに保存します。起動時にランタイムが設定をゲームに反映します。効果はモードや、その場面で該当する仕組みが使われているかどうかによって変わります。</p>

<p>練習と通常プレイ。 バージョン 1.02 で練習するには、「チート」で戦闘用のチートを少なくとも一つ有効にし、メインメニューで「プレイ」を選びます。練習用のセーブデータとトロフィーは別に保存されます。通常プレイに戻るには、セッションを終了し、「味方を無敵にする」を含む戦闘用のチートをすべてオフにしてから、もう一度「プレイ」を選びます。プロフィールの進行状況に直接加えた変更は残ります。</p>

<sub>関連項目 · <a href="#チートトレーニング進行状況の変化">チート</a> · <a href="#トロフィーコレクションとステータス">トロフィーコレクションとステータス</a> · <a href="#進行状況をリセットするとどうなるか">進行状況をリセットするとどうなるか</a></sub>

↑ [目次](#目次)

## 07 作者の担当作業

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/Projects.md">プロジェクトガイド</a> · <a href="../../i18n/ja/docs/AI.md">AI の使用</a></sub>

### 作者の担当作業

<b>Project Creator</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>プロジェクトの方針を定め、原作のどの機能を PC 版に残すかを決めています。</p>

<b>Game Producer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>開発の節目を定め、プレイヤーの意見に優先順位を付け、各アップデートに含める変更を決めています。</p>

<b>Visual Designer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>ビジュアルデザイン、ロゴ、文字のスタイル、ウィンドウのアニメーションを制作しています。</p>

<b>UI/UX Designer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>画面の移動や検索の仕組みと、ウィンドウの大きさに合わせて変化する設定画面を設計しています。</p>

<b>UI Programmer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>パネルの切り替え、コントローラーでのフォーカス移動、次回の起動時にも設定を引き継ぐ仕組みを実装しています。</p>

<b>Launcher Developer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>初期設定、エディションの確認、データベース、プロフィール移行機能を開発しています。</p>

<b>Tools Engineer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>フレームの比較、素材の確認、ビルドの問題の診断に使うツールを開発しています。</p>

<b>HUD Programmer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>HUD エディターを開発し、カウンター、操作ガイド、ボタンアイコンの大きさ、基準位置、整列方法を調整しています。</p>

<b>PC Port Engineer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> のランタイムをランチャーに統合し、<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 でゲームを起動できるよう調整しています。</p>

<b>Graphics Programmer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>描画解像度と視野角の設定や、変更前後の画像を比較するプレビューを実装しています。</p>

<b>Rendering Engineer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>解像度を変えて、<a href="https://www.vulkan.org/"><picture><img src="../marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> の描画結果、影の表示、HUD の合成を確認しています。</p>

<b>Technical Artist</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>原作のプレイ映像と照明、色、明るさを比較し、ガンマ値や影の細部を調整しています。</p>

<b>Shader Programmer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>シェーダーによる画像処理を調整し、動きのある場面でアンチエイリアシング、シャープネス、色補正の効果を確認しています。</p>

<b>Performance Engineer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>フレーム時間を分析し、シェーダーの準備処理を最適化して、パフォーマンスの監視機能を設定しています。</p>

<b>Input Programmer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>マウス、キーボード、コントローラーからの入力、操作の割り当て変更、振動機能を実装しています。</p>

<b>Gameplay Programmer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>キャラクターの姿勢を切り替える操作、トレーニング設定、ゲームプレイを変更する内蔵機能を実装しています。</p>

<b>Systems Designer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>練習設定がゲームの進行に与える影響と、プレイヤーのプロフィールに保存する成績を決めています。</p>

<b>Audio Programmer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>セリフ、音楽、効果音の音量を個別に調整する機能と、メニューでの試聴機能を実装しています。</p>

<b>Localization Specialist</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>ランチャーのテキストを翻訳し、メニューや操作ガイドの表示範囲に収まるか確認しています。</p>

<b>Technical Writer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>初期設定やプロフィール復旧の手順、各設定の説明、ライセンスに関する注意事項を執筆しています。</p>

<b>QA Tester</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>「作戦」「タイムトライアル」「敵部隊」をテストしています。報告された問題を再現し、修正の効果を確認しています。</p>

<b>QA Automation Engineer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p>言語やウィンドウサイズを変えながらランチャーを自動テストし、記録したフレームを再生して回帰テストを行っています。</p>

<b>Build Engineer</b> · <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>

<p><a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 用のランタイムとランチャーをビルドし、パッケージの内容とファイルのハッシュ値を確認しています。</p>

<p>基盤となる静的再コンパイル技術は <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> チームが開発しました。原作ゲームと素材のクレジットは「権利と条件」を参照してください。</p>

<sub>参考リンク · <a href="https://github.com/VasyanVC">VasyanVC</a></sub>

<sub>関連項目 · <a href="#開発に使用した-ai-ツール">開発に使用した AI ツール</a></sub>

↑ [目次](#目次)

## 08 技術とデータ

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/TECHNOLOGY.md"><picture><img src="../marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita から <picture><img src="../windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows へ</a> · <a href="../../i18n/ja/SECURITY.md">セキュリティポリシー</a></sub>

<sub><b>コードから映像へ</b></sub>

### 静的再コンパイルの手順

<p>解析ツールは関数の範囲と関数間の分岐を特定します。Vita のプロセッサは <a href="https://www.arm.com/">ARM</a> と Thumb の 2 種類の命令形式に対応しています。命令を正しく読み取るには、アドレスと実行モードの両方が必要です。</p>

<p>再コンパイラはレジスタの操作や分岐など、各命令の動作を C で表します。例えば、条件分岐がそれ以前の演算で設定されたフラグに依存する場合も、その関係が保たれます。機械語から元の変数名や開発者のコメントを復元することはできません。</p>

<p>PC のコンパイラが、この C コードとランタイムをあらかじめ x64 用のプログラムにまとめます。これが「静的」と呼ばれる理由です。通常の起動時に全関数を変換し直す必要はありません。GPU 用のシェーダーの準備は別の工程です。</p>

<sub>関連項目 · <a href="#リバースエンジニアリングと静的再コンパイル">リバースエンジニアリングと静的再コンパイル</a> · <a href="#メモリシステムコール互換性">メモリ、システムコール、互換性</a> · <a href="#シェーダーコンパイルの仕組み">シェーダーコンパイルの仕組み</a> · <a href="#移植と配布の権利">移植と配布の権利</a></sub>

### メモリ、システムコール、互換性

<p>Vita のメモリアドレスはゲームのアドレス空間内の位置を示します。ランタイムはその位置を PC のメモリ領域に対応付けます。また、関数の呼び出し時には、引数の読み取り元と戻り値の書き込み先を定めた規則に従います。これらの規則は、アプリケーションバイナリインターフェース（ABI）の一部です。</p>

<p>一部の呼び出しは変換済みのモジュールが処理します。それ以外はランタイムが高レベルエミュレーション（HLE）で必要なシステム機能を再現します。例えば、ファイルの読み込み時には、ゲームが想定する形式でデータと結果コードを返す必要があります。</p>

<p>この方式は事前にコンパイルしたコードと一部のシステムサービスのエミュレーションを組み合わせます。使用する関数の組み合わせとその対応付けは、特定のゲームに合わせて決められています。別の実行ファイルではアドレス、分岐、インポートの一覧が異なる場合があります。</p>

<sub>関連項目 · <a href="#静的再コンパイルの手順">静的再コンパイルの手順</a> · <a href="#reclassified-の仕組み">仕組み</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a></sub>

### 描画命令からフレームの生成まで

<p>ゲームのロジックが表示内容を決め、グラフィックス層が GXM コマンドを処理して GPU 用のリソースを準備します。シェーダーは頂点の座標変換やピクセルの色の計算などを担当します。</p>

<p>キャッシュがあると準備済みのデータを再利用できます。GPU やドライバーを変更したら、ランチャーでシェーダーの準備状況を確認してください。シェーダーを再度準備しても、セーブデータは消えません。</p>

<sub>関連項目 · <a href="#シェーダーコンパイルの仕組み">シェーダーコンパイルの仕組み</a> · <a href="#シェーダーキャッシュ起動準備">シェーダー</a> · <a href="#計測値の確認と読み方">計測値の確認と読み方</a> · <a href="#グラフィックフィルタリングシャープネス">グラフィック、フィルタリング、シャープネス</a></sub>

### リバースエンジニアリングと静的再コンパイル

<p>リバースエンジニアリングでは、プログラムと実行環境の間のデータのやり取りを調べます。例えば、コントローラーに対応させるには、ゲームがいつ入力を読み取り、どの順序でボタンの状態を受け取り、各軸の値の範囲をどう解釈するかを把握する必要があります。</p>

<p>逆コンパイルでは機械語の命令を高水準言語で表します。変数名、コメント、元のプロジェクトの構造は失われることがあります。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> は開発元のソースファイルを必要とせず、変更も配布もしません。</p>

<p>現在の <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 版 <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> では、<a href="https://www.arm.com/">ARM</a> 命令をあらかじめ C に変換して x64 向けにビルドします。生成されたコードはゲームのロジックを再現します。パッケージに開発元のソースプロジェクトが含まれていなくても、このコードの複製、翻案、配布に関する権利は個別に確認する必要があります。</p>

<p>汎用のゲーム機エミュレーターは同じ機種の複数のプログラムを対象とします。このランタイムは特定のゲームに必要なシステム機能を再現します。ランチャーは対応エディションの内容を確認し、PC 上で作業ファイルを準備してプロフィールの設定を渡します。別のゲームのフォルダー名を変更しても、そのゲームが動作するようにはなりません。</p>

<sub>関連項目 · <a href="#静的再コンパイルの手順">静的再コンパイルの手順</a> · <a href="#reclassified-の仕組み">仕組み</a> · <a href="#相互運用性とコードの利用範囲">相互運用性とコードの利用範囲</a> · <a href="#ゲームの準備とバージョンの確認">ゲームの準備</a></sub>

### Reclassified の仕組み

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. 静的再コンパイラとランタイムは <a href="https://github.com/TheLostPantheon">TheLostPantheon</a> と <a href="https://github.com/TheLostPantheon/nativ">Project Nativ</a> の貢献者が開発しました。</p>

<p>再コンパイル。 ビルド時に再コンパイラが <a href="https://www.arm.com/">ARM</a> 命令を C のソースコードに変換し、コンパイラがそのコードから <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 用の実行ファイルを生成します。起動のたびに変換し直す必要はありません。</p>

<p>PC 上での準備。 ランチャーは選択したデータを確認して展開し、ライブラリを準備して使用中のプロフィールの設定を適用します。作業ファイル、設定ファイル、キャッシュも作成します。ステージ、テクスチャ、サウンドには引き続きお手持ちのゲームデータが必要です。 GPU の交換やドライバーの更新後は、シェーダーの準備状況を確認してください。</p>

<p>実行時の処理。 ランタイムはシステムコール、入力、音声を処理します。PC 版は <a href="https://github.com/libsdl-org/SDL"><picture><img src="../marks/libsdl-org.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> とグラフィックス API の <a href="https://www.vulkan.org/"><picture><img src="../marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> を使います。シェーダーを事前に準備すると描画時の負荷が軽くなります。パフォーマンスは GPU、ドライバー、描画解像度によって変わります。</p>

<sub>関連項目 · <a href="#メモリシステムコール互換性">メモリ、システムコール、互換性</a> · <a href="#対応環境と動作要件">対応環境と動作要件</a> · <a href="#リバースエンジニアリングと静的再コンパイル">リバースエンジニアリングと静的再コンパイル</a> · <a href="#シェーダーキャッシュ起動準備">シェーダー</a> · <a href="#コードの出所と開発ツール">コードの出所と開発ツール</a></sub>

<sub><b>コンポーネントと調査</b></sub>

### コードの出所と開発ツール

<p><a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 版。 <a href="https://www.python.org/"><picture><img src="../marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> と <a href="https://learn.microsoft.com/powershell/">PowerShell</a> のスクリプトが準備とビルドを制御します。ネイティブコードのコンパイルには <a href="https://github.com/mstorsjo/llvm-mingw">llvm-mingw</a> の <a href="https://llvm.org/"><picture><img src="../marks/llvm.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> と <a href="https://clang.llvm.org/">Clang</a> を使います。<a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> 製のシェルは <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows">.NET 8</a> と <a href="https://learn.microsoft.com/dotnet/desktop/winforms/">Windows Forms</a> を利用し、<a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> がローカルの <a href="https://developer.mozilla.org/en-US/docs/Web/HTML">HTML</a>、<a href="https://developer.mozilla.org/en-US/docs/Web/CSS">CSS</a>、<a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript">JavaScript</a> で構成された画面を表示します。</p>

<p>グラフィックとメディア。 このプロジェクトでは <a href="https://github.com/libsdl-org/SDL"><picture><img src="../marks/libsdl-org.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> と <a href="https://www.vulkan.org/"><picture><img src="../marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> を使用します。<a href="https://github.com/iryoku/smaa">SMAA</a> は公開されているシェーダーコードとルックアップテーブルを利用しています。<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> の一覧には <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../marks/ffmpeg.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a> によるメディアデコード、<a href="https://github.com/Thealexbarney/LibAtrac9">LibAtrac9</a>、<a href="https://github.com/vgmstream/vgmstream">vgmstream</a> 由来の <a href="https://github.com/vgmstream/vgmstream">HE‑VAG</a> 係数も記載されています。実際のパッケージ内容はプラットフォームやビルドによって異なります。</p>

<p>出典とライセンス表記。 元のプロジェクトの <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md">THIRD_PARTY.md</a> には、<a href="https://github.com/Vita3K/Vita3K"><picture><img src="../marks/vita3k.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>、<a href="https://vitasdk.org/"><picture><img src="../marks/vitasdk.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> の識別子データベース、補助ライブラリに由来する部分が記載されています。<a href="https://github.com/libsdl-org/SDL">SDL</a> には <a href="https://www.zlib.net/">zlib</a> ライセンス、<a href="https://github.com/Thealexbarney/LibAtrac9">LibAtrac9</a> には <a href="https://opensource.org/license/mit">MIT</a> ライセンスが適用されます。対象のバージョン、条件、必要な表記は各コンポーネントの資料で確認してください。</p>

<sub>関連項目 · <a href="#開発に使用した-ai-ツール">開発に使用した AI ツール</a> · <a href="#調査したプロジェクトの比較">調査したプロジェクトの比較</a> · <a href="#調査した再コンパイラと-sdk">調査した再コンパイラと SDK</a> · <a href="#コンポーネントのバージョンと利用条件">コンポーネントのバージョンと利用条件</a></sub>

### ランチャー、HUD、ボタンの書体

<p><a href="https://fonts.google.com/specimen/Onest">Onest</a>. メイン画面にはランチャーに組み込んだ可変フォント <a href="https://fonts.google.com/specimen/Onest">Onest</a> を使っています。一部のオーバーレイも同じ書体です。キーの表示には <a href="https://fonts.google.com/specimen/Onest">Onest</a> を基に作成した字形セットを使います。© 2021 The <a href="https://fonts.google.com/specimen/Onest">Onest</a> Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/">SIL Open Font License 1.1</a>.</p>

<p>システムフォント。 エディション ID と一部の数値の表示には等幅フォントを使い、利用できる場合は <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas">Consolas</a> を使います。代替フォントには <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui">Segoe UI</a> と汎用のサンセリフ体が含まれます。不足する字形は <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> が補うことがあります。インストール済みフォントを参照しても、そのフォントファイルを再配布する権利は得られません。</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic">Roboto Condensed</a> と <a href="https://github.com/Outfitio/Outfit-Fonts">Outfit</a>。 ソースツリーにはネイティブ UI 用の <a href="https://github.com/googlefonts/roboto-3-classic">Roboto Condensed</a> のラテン文字版とキリル文字版があり、ブランド素材には <a href="https://github.com/Outfitio/Outfit-Fonts">Outfit</a> が含まれます。すべての画面で使用しているわけではありません。© 2011 The Roboto Project Authors. © 2021 The <a href="https://github.com/Outfitio/Outfit-Fonts">Outfit</a> Project Authors. どちらにも <a href="https://openfontlicense.org/open-font-license-official-text/">SIL Open Font License 1.1</a> が適用されます。</p>

<p>原作のゲーム画面。 一部の HUD 表示例では、ビルドツールがゲーム内の fonts.gfx から内部名 Helvetica Medium Condensed の字形の輪郭と送り幅を読み取ります。これはランチャーのオープンフォントライセンスの対象外となる別の素材です。表示例の利用や公開については個別に確認が必要です。</p>

<sub>関連項目 · <a href="#hudエディタお気に入りプリセット">インターフェース (HUD)</a> · <a href="#スクリーンショットロゴサウンドhud素材">スクリーンショット、ロゴ、サウンド、HUD素材</a></sub>

### 調査したプロジェクトの比較

<p>静的再コンパイル。 <a href="https://github.com/N64Recomp/N64Recomp">N64Recomp</a>、<a href="https://github.com/hedge-dev/XenonRecomp">XenonRecomp</a>、<a href="https://github.com/hedge-dev/XenosRecomp">XenosRecomp</a>、<a href="https://github.com/RexGlue/rexglue-sdk">ReXGlue</a>、<a href="https://github.com/andrewrk/jamulator">jamulator</a> の資料では、機械語の変換、シェーダーの処理、異なるプラットフォームやデータ形式に対応してプログラムを実行するためのさまざまな手法が紹介されています。</p>

<p>ユーザーが用意するデータ。 <a href="https://github.com/Zelda64Recomp/Zelda64Recomp">Zelda64Recomp</a>、<a href="https://github.com/Hedge-dev/UnleashedRecomp">UnleashedRecomp</a>、<a href="https://github.com/HarbourMasters/Shipwright">Ship of Harkinian</a> では、対応するゲームを用意する必要があることを説明しています。<a href="https://github.com/OpenMW/openmw">OpenMW</a> と <a href="https://github.com/scummvm/scummvm">ScummVM</a> では利用者がゲームデータを用意する手順を紹介しています。いずれも設定ガイドの参考例です。配布物ごとに内容物の一覧を作成する必要があります。</p>

<p>参考資料の位置付け。 資料の参照は、各プロジェクトのコードの採用や開発者との提携を意味しません。参照しただけで <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> に各プロジェクトのライセンスが適用されることもありません。実際に使用したコンポーネントとその出典は別途記載しています。配布物から除外した素材に関する各プロジェクトの説明は、そのプロジェクトの配布物にのみ当てはまります。</p>

<sub>関連項目 · <a href="#reclassified-の仕組み">仕組み</a> · <a href="#調査した再コンパイラと-sdk">調査した再コンパイラと SDK</a></sub>

### 調査した再コンパイラと SDK

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> と <a href="https://github.com/sp00nznet/vitarecomp">VitaRecomp</a>. このバージョンは <a href="https://github.com/TheLostPantheon/nativ">Project Nativ</a> を基盤としています。別のプロジェクト <a href="https://github.com/sp00nznet/vitarecomp">sp00nznet/vitarecomp</a> ではバイナリ解析、<a href="https://www.arm.com/">ARM</a> から C への変換、ランタイムライブラリについて説明しています。リポジトリ間でツール名が似ていても、ファイルの出所を証明するものではありません。クレジットは実際に使用したソースに基づいています。</p>

<p><a href="https://github.com/RexGlue/rexglue-sdk">ReXGlue SDK</a> と <a href="https://github.com/zonehammer/conan-recomp">Conan Recompiled</a>。 <a href="https://github.com/RexGlue/rexglue-sdk">ReXGlue</a> の資料では <a href="https://www.xbox.com/">Xbox 360</a> 向けプロジェクトのツールとランタイム対応を説明し、<a href="https://github.com/xenia-project/xenia">Xenia</a> をクレジットに記載しています。<a href="https://github.com/zonehammer/conan-recomp">Conan Recompiled</a> は <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 向けに PowerPC のコードを C++ に変換する手法を説明し、独自のコードと依存ライブラリのライセンスを区別しています。両プロジェクトは設計とクレジット表記の参考にしました。</p>

<p><a href="https://vitasdk.org/"><picture><img src="../marks/vitasdk.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> とサポートライブラリ。 ヘッダーファイル、関数識別子、サンプルプログラムは用途が異なります。<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> は数値 ID と名前の対応情報の出典として <a href="https://vitasdk.org/">VitaSDK</a> の識別子データベースを挙げています。これによりメーカーのシステムソフトウェアの実装に対する権利が与えられるわけではありません。</p>

<sub>関連項目 · <a href="#コードの出所と開発ツール">コードの出所と開発ツール</a> · <a href="#コンポーネントのバージョンと利用条件">コンポーネントのバージョンと利用条件</a></sub>

<sub><b>安全性と通信</b></sub>

### 証明書、デジタル署名、ファイル検証

<p><a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> で ZIP のあるフォルダーから <a href="https://learn.microsoft.com/powershell/"><picture><img src="../marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> を開き、次のコマンドを実行します。結果を <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> に記載された同じファイルの SHA-256 と照合してください。一致しない場合はファイルを実行しないでください。 <code>Get-FileHash -Algorithm SHA256 -LiteralPath './Reclassified-0.0.1-Windows-x64.zip'</code></p>

<p>今後のリリース。 今後のリリースに電子署名が付いている場合は、<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> でファイルのプロパティを開き、「デジタル署名」タブで署名者と署名の有効性を確認してください。そのリリースの <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final">SHA-256</a> ハッシュ値が公開されている場合は、ダウンロードしたファイルのハッシュ値と照合してください。一致しない場合はインストールを中止してください。</p>

<p>接続の安全性。 <a href="https://developer.mozilla.org/en-US/docs/Glossary/HTTPS">HTTPS</a> 証明書は接続先のダウンロードサイトを認証しますが、ファイルの作成者を保証しません。証明書の警告が表示された場合は <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> の時計とサイトのアドレスを確認してください。ランチャーの利用に作者の個人証明書のインストールや証明書検証の無効化は不要です。</p>

<sub>関連項目 · <a href="#更新ダウンロード外部サイト">更新</a> · <a href="#リリースソースコードおよびサードパーティのランチャー">リリース、ソースコードおよびサードパーティのランチャー</a></sub>

### インターネット接続、アカウント登録、サブスクリプション

<p>ローカルでの利用。 セットアップが完了すると、オフラインでもシングルプレイやローカルデータの閲覧ができます。支援者一覧の更新、システムソフトウェアのダウンロード、新しいバージョンの確認、外部サイトの閲覧にはインターネット接続が必要です。接続が切れても、準備済みのゲームは起動できます。</p>

<p>アカウント。 <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の利用に登録、メールアドレス、電話認証、サブスクリプション、決済用カードは不要です。ランチャーはメーリングリストを管理せず、メールアドレスも収集しません。ローカルプロフィールの名前は自分で選べます。スクリーンショットを共有する場合は、名前に連絡先を含めないでください。</p>

<sub>関連項目 · <a href="#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a> · <a href="#作者への任意の支援">作者への任意の支援</a></sub>

### データ、プライバシー、ネットワーク通信

<p>PC 上での処理。 ランチャーは選択したファイルとデバイス情報を読み取ります。設定、ニックネーム、アバター、進行状況、トロフィー、プレイ時間、ゲーム内の各種カウンターは PC に保存されます。モニタリングには性能の測定値を使用します。診断ログにはファイルのパス、バージョン、エラーが含まれる場合があります。</p>

<p>データ転送。 ランチャーはゲーム統計、セーブデータ、プロフィールのアーカイブを作者に送信しません。ローカルで遊ぶためにゲームをプロジェクトのサーバーにアップロードする必要はありません。外部へのリクエストはネットワーク通信の項目に記載しています。</p>

<p>ゲームのオンラインサービス。 マルチプレイはまだ利用できません。<picture><img src="../linux-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Linux 版、<picture><img src="../android-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Android 版、MOD の開発中か、<picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS への移植中に提供を開始する可能性があります。開始日は未定です。現行版は公式ゲームサーバーへの接続、オンラインアカウントへのサインイン、<a href="https://www.playstation.com/en-us/legal/copyright-and-trademark-notice/"><picture><img src="../marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation</a> とのトロフィー同期に対応していません。</p>

<p>録画を公開する前に、オーバーレイのヘッダーや通知にニックネーム、アバター、獲得したトロフィーが映っていないか確認してください。不具合を報告するときは、関係する部分だけを切り取ってください。</p>

<sub>関連項目 · <a href="#報告動画追加コンテンツ">報告、動画、追加コンテンツ</a> · <a href="#データの処理場所とアクセス権">データの処理場所とアクセス権</a> · <a href="#更新ダウンロード外部サイト">更新</a></sub>

### データの処理場所とアクセス権

<p>メタデータ。 ファイルの確認にはローカルのパス、エディション ID、ファイルサイズ、更新日時、チェックサムを使います。操作入力、センサーの測定値、フレーム時間はプレイヤーの PC 上で処理されます。</p>

<p>データへのアクセスと保存。 ファイルへのアクセスは <a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> のアクセス許可に従います。プレイヤーのプロフィールはアプリの設定を分けますが、パスワード保護や暗号化の機能ではありません。ネットワーク上の保存先やクラウド同期フォルダーでは、ランチャーとは別に各サービスがファイルのコピーを転送する場合があります。</p>

<sub>関連項目 · <a href="#データベース作業ファイルバックアップ">データベース</a> · <a href="#プロフィールのアーカイブに含まれるデータ">プロフィールのアーカイブに含まれるデータ</a> · <a href="#ファイルの共有やビルドの公開前に">公開前</a></sub>

### 更新、ダウンロード、外部サイト

<p>シェル。 <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> は仮想アドレス reclassified.local からローカルの LauncherWeb フォルダーを読み込みます。ヘルプと検索はオフラインでも利用できます。上部のリンクと QR コードから <a href="https://github.com/"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> と <a href="https://boosty.to/vasyanvc"><picture><img src="../marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> を開けます。ホーム画面には <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> へのリンクもあります。</p>

<p>ホーム画面を開くと、ランチャーは <a href="https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae">GitHub Gist</a> から公開の支援者一覧を取得します。ホーム画面の表示中は約 1 時間ごとに、また接続の復旧時にも確認します。最後に正常に取得した一覧をこの PC に保存します。リクエストにプロフィール情報は含まれません。一覧を取得できなくてもプレイできます。確認に失敗した場合は 1 分後に再試行します。失敗が続くと、再試行の間隔は段階的に延び、最長で 15 分になります。ランチャーは開発者が指定したアドレスからのみ一覧を取得します。手元のコピーを編集しても、ほかのプレイヤーの表示には影響しません。</p>

<p>新しいバージョンの確認。 パッケージにリリース用リポジトリが指定されている場合は、起動時に <a href="https://docs.github.com/en/rest">api.github.com</a> に最新版を問い合わせることがあります。バージョンの比較は PC 上で行います。リクエストにはプロフィールのファイル、ゲームのアーカイブ、プレイ統計は含まれません。リポジトリが未設定の場合はローカルのリリース情報を使用します。</p>

<p><a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> のサイトからダウンロードするにはインターネット接続が必要です。未変更の PUP または準備済みの 3.74 のフォルダーはオフラインでも検証できます。</p>

<p>サードパーティのサービス。 外部の攻略ガイドやプロジェクトのページは、選択するとブラウザーで開きます。接続先にはネットワークアドレスやリクエストヘッダーの技術情報が伝わることがあります。この通信には接続先のポリシーが適用されます。これらの情報は PC 上の戦闘統計とは別です。</p>

<p>プロフィールメニューにインストール済みの <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> のバージョンが表示されます。新しいバージョンがあるかどうかは <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> で確認してください。更新は手動で行います。</p>

<sub>関連項目 · <a href="#証明書デジタル署名ファイル検証">証明書、デジタル署名、ファイル検証</a> · <a href="#github-以外での公開">配布</a> · <a href="#作者への任意の支援">作者への任意の支援</a> · <a href="#プロジェクトのメンテナンスとアップデート">プロジェクトのメンテナンスとアップデート</a></sub>

↑ [目次](#目次)

## 09 権利と条件

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/Rights.md">権利と配布</a> · <a href="../../i18n/ja/CONTRIBUTING.md">ドキュメントへの意見</a></sub>

<sub><b>実用上の質問</b></sub>

### 配布内容と別途用意するもの

<p><a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> は 1 本のゲームを対象とした非営利プロジェクトです。ランチャーにはプレビュー用の素材が含まれます。ゲーム本編と <a href="https://www.sony.com/en/"><picture><img src="../marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> 純正の <a href="https://www.playstation.com/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> システムソフトウェアはご自身で用意してください。更新データはお持ちのゲームと同じ地域のものをお使いください。</p>

<p>機械語の命令を扱うことと、開発元のソースコードにアクセスすることは別です。ゲーム開発者のソースコードは配布していません。変換後のコード、画像、音声、外部ライブラリの権利者はそれぞれ異なる場合があります。素材ごとに利用の法的根拠を確認する必要があります。</p>

<sub>関連項目 · <a href="#お手持ちのゲームとシステムソフトウェア">お手持ちのゲームとシステムソフトウェア</a> · <a href="#クレジット権利ライセンス">クレジット、権利、ライセンス</a> · <a href="#スクリーンショットロゴサウンドhud素材">スクリーンショット、ロゴ、サウンド、HUD素材</a> · <a href="#静的再コンパイルの手順">静的再コンパイルの手順</a></sub>

### 費用をかけずに協力する方法と金銭的な支援

<p>協力は任意です。不具合の報告、翻訳の修正案の提出、元のページへのリンクを添えたプロジェクトの紹介、別の環境での動作テストなどで協力できます。</p>

<p>まず <a href="https://github.com/VasyanVC/Reclassified/issues"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues</a> で同様の報告を検索してください。新規の報告にはランチャーとゲームのバージョン、タイトル ID、再現手順、期待した結果、実際の結果を記載してください。セーブデータ、個人情報、キー、ゲームファイルは添付しないでください。</p>

<p><a href="https://boosty.to/vasyanvc"><picture><img src="../marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> で開発者を任意で支援できます。インストール、設定、更新に料金はかかりません。支援によってゲームやその配布に関する権利が付与されることはありません。</p>

<sub>関連項目 · <a href="#作者への任意の支援">作者への任意の支援</a> · <a href="#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a> · <a href="#インターネット接続アカウント登録サブスクリプション">インターネット接続、アカウント登録、サブスクリプション</a> · <a href="#不具合の調査と報告">不具合の調査と報告</a></sub>

### 個人利用と共有

<p><a href="https://www.consultant.ru/document/cons_doc_LAW_64629/dffcf0b87b80ff38f430dc822a0074e76ccd41a0/">ロシア民法第1270条</a>では、著作物の利用方法に複製と頒布が含まれます。無償で複製物を渡す場合にも法的根拠が必要です。知人がプロジェクトを試したい場合は、プロジェクトのページへのリンクを送ってください。ゲームのフォルダーは渡さないでください。</p>

<p><a href="https://www.consultant.ru/document/cons_doc_LAW_64629/3cbc9e0590122df6ade6baf1d39f9ee34411c24a/">ロシア民法第1280条</a>は、プログラムの動作の調査と相互運用性を確保するための逆コンパイルに別々の条件を定めています。後者では、情報が相互運用に必要であること、他の手段では入手できないこと、解析が必要な部分に限られることが重要です。結果の公開については別途検討が必要です。</p>

<p><a href="https://www.consultant.ru/document/cons_doc_LAW_64629/b308f637fbec133fdf6e9aa889f9f06620285695/">ロシア民法第1299条</a>は技術的保護手段について定めています。ゲームを所有しているだけでアクセス制限の回避が認められるわけではありません。適用される規則は国や具体的な行為によって異なります。法的根拠が不明な場合は、ファイルを渡す前に適用法に詳しい専門家に相談してください。</p>

<sub>関連項目 · <a href="#相互運用性とコードの利用範囲">相互運用性とコードの利用範囲</a> · <a href="#国際規範と判例">判例</a> · <a href="#配布とサードパーティ製パッケージ">配布とサードパーティ製パッケージ</a> · <a href="#ファイルの共有やビルドの公開前に">公開前</a></sub>

### 報告、動画、追加コンテンツ

<p>報告にはランチャーのバージョン、地域、設定、簡潔な再現手順を記載してください。ユーザー名、個人のフォルダーパス、アカウント情報は隠してください。プロフィールのアーカイブ、メモリダンプ、ゲームファイルは添付しないでください。</p>

<p>動画の公開前にゲーム映像と音楽の利用条件を確認してください。追加コンテンツではファイル、作者、出典、ライセンスの一覧を作成します。許可が自作コードに限られる場合は、第三者の素材をアーカイブから除外し、合法的な入手先を明記してください。</p>

<sub>関連項目 · <a href="#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a> · <a href="#アドオンの権利と公開条件">追加機能の権利</a> · <a href="#リリースソースコードおよびサードパーティのランチャー">リリース、ソースコードおよびサードパーティのランチャー</a> · <a href="#ファイルの共有やビルドの公開前に">公開前</a></sub>

<sub><b>著作者と素材</b></sub>

### 開発に使用した AI ツール

<p><a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../glm-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> (<a href="https://zcode.z.ai/en"><picture><img src="../zcode-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a>). <a href="https://zcode.z.ai/en">ZCode</a> で <a href="https://z.ai/">Z.ai</a> の <a href="https://docs.z.ai/guides/overview/overview">GLM</a> を使い、<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> のアーキテクチャを設計し、プロジェクトの中核となるコードを書きました。各モジュールの役割や連携方法、データの流れを定めました。</p>

<p><a href="https://www.deepseek.com/"><picture><img src="../deepseek-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> (<a href="https://opencode.ai/docs/"><picture><img src="../opencode-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a>). <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> のテストと改良には主に <a href="https://opencode.ai/docs/">OpenCode</a> で <a href="https://www.deepseek.com/">DeepSeek</a> を使いました。不具合の再現、原因の特定と修正、パフォーマンスの改善、新機能の統合に活用しました。ランチャーの画面配置やナビゲーション、各操作部の動作の改善にも使いました。</p>

<p><a href="https://chatgpt.com/"><picture><img src="../chatgpt-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT</a> (<a href="https://openai.com/codex/"><picture><img src="../codex-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Codex</a>). <a href="https://openai.com/"><picture><img src="../marks/openai.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;OpenAI</a> の <a href="https://openai.com/codex/">Codex</a> はほかのツールほど頻繁には使わず、ビルドログの確認、コードの部分的な修正、新機能が従来の操作手順や画面に与える影響の確認といった個別の作業に活用しました。</p>

<p>データおよびアクセス。 プレイには AI モデル、API キー、これらのサービスのアカウントは不要です。ランチャーはコントローラー入力、プロフィール、セーブデータ、統計を各サービスに送信しません。作者による開発ツールの利用には各提供元の規約が適用されます。提供元の名前を記載していても、その提供元がプロジェクトの公開に関与したり、プロジェクトを推奨したりしているわけではありません。</p>

<sub>関連項目 · <a href="#作者の担当作業">作者の担当作業</a> · <a href="#コードの出所と開発ツール">コードの出所と開発ツール</a> · <a href="#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a> · <a href="#調査したプロジェクトの比較">調査したプロジェクトの比較</a></sub>

### 移植と配布の権利

<p>このプロジェクトは非営利です。移植の計画があっても、権利者から公開の許可を得たことにはなりません。公開前に、コード、ライブラリ、画像、音楽、商標に関する権利をプラットフォームごとに確認します。</p>

<p>パッケージごとに、依存するソフトウェアのバージョン、ライセンス、著作権表示、ソースコードの提供条件を確認します。ライブラリのライセンスだけでゲームファイルを配布できるわけではありません。</p>

<p><picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;macOS については、<a href="https://developer.apple.com/support/terms/">Apple Developer</a> の契約と配布方法に応じた署名の要件を確認します。<a href="https://developer.nintendo.com/the-process">Nintendo Developer Portal</a> には、<a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../nintendoswitch-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> 向け資料へのアクセスを別途申請する方法と、ゲームを審査に提出する手順が記載されています。<picture><img src="../macos-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Apple や <a href="https://www.nintendo.com/"><picture><img src="../marks/nintendo.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Nintendo</a> の承認を得たと主張するものではありません。</p>

<sub>関連項目 · <a href="#相互運用性とコードの利用範囲">相互運用性とコードの利用範囲</a> · <a href="#コンポーネントのバージョンと利用条件">コンポーネントのバージョンと利用条件</a> · <a href="#ファイルの共有やビルドの公開前に">公開前</a></sub>

### クレジット、権利、ライセンス

<p>独立した開発。 <a href="https://www.activision.com/"><picture><img src="../marks/activision.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Activision</a>、<a href="https://sonyinteractive.com/en/">Sony Interactive Entertainment</a>、<a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> チームはいずれも <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の配布元ではありません。各名称は、使用技術の出所やゲームおよびプラットフォームとの互換性を示すために記載しています。</p>

<p>オープンソース。 <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../nativ-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> は <a href="https://choosealicense.com/licenses/gpl-2.0/"><picture><img src="../marks/gnu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL</a> バージョン 2 以降で提供されています。対象コードはライセンスの条件に従って調査、改変、共有できます。バイナリを配布する際は、対応するソースコード、ライセンス本文、著作権表示、変更記録に関する要件を守ってください。</p>

<p>ライセンスの適用範囲。 外部ライブラリにはそれぞれのライセンスが適用されます。原作、システムソフトウェア、キャラクター、モデル、音楽、録音された音声、画像、商標の権利は各権利者に帰属します。このアプリを無料で利用できても、それらの素材に関する権利は得られません。</p>

<sub>関連項目 · <a href="#配布内容と別途用意するもの">配布内容と別途用意するもの</a> · <a href="#移植と配布の権利">移植と配布の権利</a> · <a href="#ゲームプラットフォーム商標">ゲーム、プラットフォーム、商標</a> · <a href="#コンポーネントのバージョンと利用条件">コンポーネントのバージョンと利用条件</a> · <a href="#スクリーンショットロゴサウンドhud素材">スクリーンショット、ロゴ、サウンド、HUD素材</a></sub>

### ゲーム、プラットフォーム、商標

<p><a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../marks/game.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>. 2012 年発売の <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation® Vita</a> 版は <a href="https://investor.activision.com/news-releases/news-release-details/future-blacktm">Nihilistic Software</a> が開発し、<a href="https://www.activision.com/"><picture><img src="../marks/activision.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.</a> が発売しました。<a href="https://www.activision.com/"><picture><img src="../marks/activision.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Activision</a>、<a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified">Call of Duty</a>、<a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified">Call of Duty Black Ops</a> の商標は <a href="https://www.activision.com/">Activision Publishing, Inc.</a> が所有しています。</p>

<p><a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation® Vita</a> (<a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a>). <a href="https://www.playstation.com/en-us/legal/copyright-and-trademark-notice/"><picture><img src="../marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation</a>、<a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/">PS Vita</a>、<a href="https://www.playstation.com/en-us/accessories/dualsense-wireless-controller/">DualSense</a>、<a href="https://www.playstation.com/en-us/legal/copyright-and-trademark-notice/">DUALSHOCK</a> は <a href="https://sonyinteractive.com/en/">Sony Interactive Entertainment Inc.</a> の商標または登録商標です。<a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/">PS Vita</a> の資料では旧社名の <a href="https://www.playstation.com/en-us/legal/copyright-and-trademark-notice/">Sony Computer Entertainment Inc.</a> も使われています。<a href="https://www.sony.com/en/"><picture><img src="../marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> は <a href="https://www.sony.com/en/">Sony Group Corporation</a> の商標です。</p>

<p><a href="https://www.microsoft.com/"><picture><img src="../marks/microsoft.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Microsoft</a> と <a href="https://www.xbox.com/"><picture><img src="../marks/xbox.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Xbox</a>。 <a href="https://www.microsoft.com/">Microsoft</a>、<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows®</a>、<a href="https://www.microsoft.com/edge">Microsoft Edge</a>、<a href="https://www.xbox.com/">Xbox</a> は <a href="https://www.microsoft.com/">Microsoft</a> グループ各社の商標です。<a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> はアプリの動作環境を示します。操作設定で <a href="https://www.xbox.com/">Xbox</a> に対応する配置の名称は Play Box です。</p>

<p><a href="https://www.nintendo.com/"><picture><img src="../marks/nintendo.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Nintendo</a>。 <a href="https://www.nintendo.com/">Nintendo</a>、<a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../nintendoswitch-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>、<a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../marks/controller.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> は任天堂の商標です。Portable Console を選択するとボタンの表示が変わります。機器の認証や、すべてのコントローラーへの対応を示すものではありません。</p>

<p>技術とサービス。 <a href="https://www.vulkan.org/">Vulkan®</a> は <a href="https://www.khronos.org/">The Khronos Group Inc.</a> の登録商標です。<a href="https://github.com/"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> は <a href="https://github.com/">GitHub, Inc.</a> の商標です。その他の製品名や記号は各所有者に帰属します。コードのライセンスだけではブランドを使用する権利は得られません。</p>

<sub>関連項目 · <a href="#クレジット権利ライセンス">クレジット、権利、ライセンス</a> · <a href="#スクリーンショットロゴサウンドhud素材">スクリーンショット、ロゴ、サウンド、HUD素材</a></sub>

### コンポーネントのバージョンと利用条件

<p>ポータブル版 0.0.1 は <code>App/WebView2</code> フォルダー内の <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 を使用します。システムのランタイムを更新しても、このコピーは更新されません。同梱の <a href="https://www.7-zip.org/"><picture><img src="../marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06 のライセンスは <code>App/Nativ/7zip/License.txt</code> にあります。</p>

<p>ビルドツール。 <a href="https://github.com/mstorsjo/llvm-mingw">llvm-mingw</a> ツールチェーンには <a href="https://llvm.org/"><picture><img src="../marks/llvm.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a>/<a href="https://clang.llvm.org/">Clang</a>、<a href="https://www.python.org/">Python 3.14</a>、<a href="https://github.com/libffi/libffi">libffi</a> が含まれます。ここには <a href="https://llvm.org/">LLVM</a> 例外条項付き <a href="https://www.apache.org/licenses/LICENSE-2.0">Apache 2.0</a> を含む開発パッケージのライセンス表記を掲載しています。ビルド済みアプリの実行にこれらの開発ツールを別途インストールする必要はありません。</p>

<p><a href="https://www.microsoft.com/windows/"><picture><img src="../windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 版ランチャーのシェル。 x64 版には <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows">Microsoft .NET</a> 8.0.34 と <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2</a> SDK 1.0.4370.26 を使用しています。SDK はシェルと画面をつなぎます。インストール済みの <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> は別途更新されるため、バージョンが異なる場合があります。ビルドに使用したパッケージの注意事項とライセンスはこのガイドの末尾にあります。</p>

<p><a href="https://www.7-zip.org/"><picture><img src="../marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. ここでは外部の圧縮・展開ソフト <a href="https://www.7-zip.org/">7-Zip</a> 26.05 を取り上げています。コードの大部分には <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html">GNU LGPL</a>、一部には <a href="https://opensource.org/license/bsd-3-clause">BSD 3-Clause</a> が適用されます。一部のコードには <a href="https://www.7-zip.org/license.txt">unRAR</a> の制限が適用され、<a href="https://www.rarlab.com/">RAR</a> 形式と互換性のある圧縮ソフトの開発などが制限されます。インストールしたバージョンが異なる場合は、その版の <a href="https://www.7-zip.org/license.txt">License.txt</a> を確認してください。</p>

<p>画像、圧縮、オーディオ。 ソースツリーには画像入出力用の <a href="https://github.com/nothings/stb">stb_image</a> と <a href="https://github.com/nothings/stb">stb_image_write</a> が含まれ、<a href="https://opensource.org/license/mit">MIT</a> ライセンスまたはパブリックドメインの扱いを選べます。<a href="https://www.zlib.net/">zlib</a> 1.3.1 のライセンス表記には Jean-loup Gailly と Mark Adler が定めた条件が記載されています。<a href="https://github.com/vgmstream/vgmstream">vgmstream</a> 由来の <a href="https://github.com/vgmstream/vgmstream">HE-VAG</a> 係数には <a href="https://opensource.org/license/isc">ISC</a> ライセンスを適用しています。</p>

<sub>関連項目 · <a href="#クレジット権利ライセンス">クレジット、権利、ライセンス</a> · <a href="#ファイルの共有やビルドの公開前に">公開前</a></sub>

### スクリーンショット、ロゴ、サウンド、HUD素材

<p>アプリ内の素材。 アプリではミッションの静止画、アイコンの例、イラスト、トロフィー名が表示されたり、音声の一部が再生されたりすることがあります。設定がゲームの映像や音声にどう反映されるかを確認するためのものです。プレビューで表示されても、再利用の許可が得られるわけではありません。</p>

<p>個別の権利。 シェルのコード、元のプロジェクトのコード、依存コンポーネント、原作の素材は出所が異なります。同じファイルに含まれる場合でも、複製できる範囲は各要素の出所、ライセンス、適用法によって決まります。</p>

<p>画像の公開。 スクリーンショット、録画・録音、画像素材集を投稿する前に、画像、音楽、フォント、ロゴの利用条件を個別に確認してください。作者の名前を記載することと許可を得ることは別です。公開したくない個人情報は削除してください。</p>

<sub>関連項目 · <a href="#アドオンの権利と公開条件">追加機能の権利</a> · <a href="#インターフェース表現方法利用目的に関する判例">インターフェース、表現方法、利用目的に関する判例</a></sub>

<sub><b>アドオンと公開</b></sub>

### MOD と最適化

<p>現在利用できる機能。 グラフィック設定、HUD エディター、内蔵のゲームプレイ変更機能は、今後追加予定の MOD メニューとは別に利用できます。プロフィールを選び、該当の設定画面を開いてください。このメニューから外部のアドオンをインストールする機能はまだ利用できません。</p>

<p>設定を変更したときの影響。 プロフィールの設定に応じて、ランタイムのフレーム処理や HUD の配置が変わります。シェーダーの準備時にはローカルキャッシュが作成されます。ガンマ値、HUD の表示倍率、アンチエイリアシングを変更するときに、ランチャーが利用者のゲームファイルを上書きする必要はありません。</p>

<p>作者による MOD の提供予定。 自作の MOD は寄付を条件とせず、無料で提供する予定です。アドオンを別に保存し、利用者の元のファイルを保持したまま起動時に変更を適用する計画です。公開前にパッケージ形式、有効にする手順、対応バージョンを案内します。</p>

<p>互換性とゲームの進行状況。 パフォーマンスの改善幅は場面、機器、ドライバーによって異なります。試す前にプロフィールをバックアップしてください。設定をオフにしても、記録済みの成績、セーブデータの変更、獲得したトロフィーは元に戻りません。</p>

<p>私が作るアドオンの開発やテストへの参加は任意です。MOD の販売、有料での有効化、サブスクリプション、寄付者への特典は予定していません。第三者のアドオンをプロジェクト名義で公開するには、<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の作者の承認が別途必要です。</p>

<p>MOD の候補には、キャンペーンの新しいプレイモードや画質を改善したムービーがあります。内容はまだ確定していません。<picture><img src="../linux-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Linux 版と <picture><img src="../android-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Android 版の開発と並行して制作する予定です。</p>

<p><strong>キャンペーン。</strong>制限時間や使用できる武器の種類を設定してミッションに再挑戦する案があります。モードを決める前に、ミッションの目標、チェックポイント、プロフィールごとの結果の保存方法を確認する必要があります。</p>

<p><strong>カットシーン。</strong>映像を高画質化する場合も、台詞と字幕のタイミングを合わせ、シーンのスキップや元の映像への切り替えができるようにする必要があります。どちらの案も検討中です。</p>

<sub>関連項目 · <a href="#アドオンの権利と公開条件">追加機能の権利</a> · <a href="#github-以外での公開">配布</a> · <a href="#対応環境と動作要件">対応環境と動作要件</a> · <a href="#スクリーンショットロゴサウンドhud素材">スクリーンショット、ロゴ、サウンド、HUD素材</a></sub>

### アドオンの権利と公開条件

<p>許可範囲。 <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の共有許可は、作者が指定した資料と方法に限られます。第三者のコード、ゲーム素材、更新データ、システムソフトウェアをアドオンに同梱する許可は含まれません。コンポーネントごとにライセンス、権利者の許可、その他の適用可能な法的根拠を確認してください。</p>

<p>公開前の確認。 アドオンの作者、バージョン、対応ビルド、依存関係、削除手順を明記してください。変更される可能性のあるデータとセーブデータへの影響を説明してください。必要な著作権表示を残し、ライセンス条件で求められる場合はライセンス本文も添付してください。</p>

<p>法的評価。 無償で配布し、元のファイルを保持しているだけで、MOD の共有が適法になるわけではありません。EU <a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX%3A32009L0024">指令 2009/24/EC</a> の第4条から第6条では、ソフトウェアに関する排他的権利とその例外を区別しています。適用条件は具体的な行為、その目的、準拠法によって異なります。</p>

<p>メモリ内の変更。 <a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX:62023CJ0159">C‑159/23</a> 事件で EU 司法裁判所が検討したのは、プログラムの複製や再作成に使えないメモリ内の変数データです。この判断が実行ファイルへのパッチ、ゲーム素材の配布、技術的保護手段の回避に自動的に適用されるわけではありません。</p>

<p>ロシア法が適用される場合は、著作物の利用方法と許諾された権利の範囲を考慮してください。利益を得ていないだけで許可が不要になるわけではありません。<a href="https://www.consultant.ru/document/cons_doc_LAW_64629/dffcf0b87b80ff38f430dc822a0074e76ccd41a0/">ロシア民法第1270条</a>は排他的権利について、<a href="https://www.consultant.ru/document/cons_doc_LAW_64629/3cbc9e0590122df6ade6baf1d39f9ee34411c24a/">第1280条</a>はプログラムの複製物を適法に所持する人に対する特別な条件について定めています。相互運用性を確保する目的であっても、ゲームやそのコード、素材を公開する一般的な権利は与えられません。</p>

<sub>関連項目 · <a href="#スクリーンショットロゴサウンドhud素材">スクリーンショット、ロゴ、サウンド、HUD素材</a> · <a href="#ファイルの共有やビルドの公開前に">公開前</a> · <a href="#相互運用性とコードの利用範囲">相互運用性とコードの利用範囲</a></sub>

### GitHub 以外での公開

<p>作者の許可。 私 <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> は、他のウェブサイト、ソフトウェアカタログ、コミュニティが <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の紹介と私のリリースへのリンクを掲載することを許可します。また、私が権利を持つ範囲で、再配布用と明示して公開したプログラムのコピーを、以下の条件に従い無改変でホスティングすることを許可します。</p>

<p>無料での利用。 紹介ページの閲覧とダウンロードは無料にしてください。この許可の下では、支払い、有料プランへの加入、寄付、別途の購入、有料ダウンローダーのインストールをファイルの入手条件にできません。作者への支援は任意です。</p>

<p>クレジット表記。 <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の名称、作者 <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>、バージョン、元のリリースへのリンクを明記してください。独立したミラーであることを示し、著作権表示とライセンス表記を残してください。ファイルの掲載は作者の推奨を意味しません。</p>

<p>ゲーム本体の同梱禁止。 この許可は、ゲーム本体、パッチ、ファームウェア、キー、抽出した素材、他のプレイヤーのセーブデータには適用されません。アーカイブやインストーラー、追加ダウンロードに含めないでください。各利用者が適法に入手したファイルを用意します。パッケージの内容が不明な場合は、作者の公開ページへのリンクだけを掲載してください。</p>

<p>独立したライセンス。 これらの条件は、作者が権利を持つ素材について作者が与える許可にのみ適用されます。各コンポーネントのライセンスで認められた権利は独立しています。特に <a href="https://choosealicense.com/licenses/gpl-2.0/">GNU GPL v2</a> はコピーの引き渡しに対する課金を認め、許諾した権利への追加制限を禁じています。無償ミラー配布の条件によってこのライセンスが変更されることはありません。</p>

<sub>関連項目 · <a href="#アドオンの権利と公開条件">追加機能の権利</a> · <a href="#リリースソースコードおよびサードパーティのランチャー">リリース、ソースコードおよびサードパーティのランチャー</a></sub>

### リリース、ソースコードおよびサードパーティのランチャー

<p><strong>ファイルの選択。</strong> <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> の「Assets」で <code>Reclassified-0.0.1-Windows-x64.zip</code> を選んでください。「Source code」のアーカイブにはランチャーが含まれていません。<a href="https://github.com/"><picture><img src="../marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> に掲載されているだけでは、出所や再配布の権限は確認できません。</p>

<p>ダウンロードしたファイルの検証。 ダウンロードしたファイルの <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final">SHA-256</a> ハッシュ値を、作者のリリースノートなど、ミラーとは独立した信頼できる情報源の値と照合してください。<a href="https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity">GitHub の検証機能</a>に対応した変更不可のリリースでは、リンク先の手順に従ってください。ハッシュ値の一致で確認できるのはファイルの同一性だけで、安全性や適法性は保証されません。</p>

<p>カタログとランチャー。 外部ランチャーから作者のリリースページを開くことができます。ファイルの再配布には各ライセンスが適用されます。更新とサポートの提供元を明記し、追加コンポーネント、ネットワーク通信、データの取り扱いについては別途説明してください。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> のプライバシーに関する説明はアプリ本体のみが対象です。</p>

<p>改変版。 コードを再利用する前に、<a href="https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository">リポジトリのライセンス</a>と各ファイルの条件を確認し、変更内容、日付、作者を明記してください。<a href="https://choosealicense.com/licenses/gpl-2.0/">GNU GPL v2</a> の対象となるバイナリについては、対応するソースコードに関する第3条の要件を満たしてください。変更内容を含まない元のプロジェクトのアーカイブだけでは不十分な場合があります。改変版を <a href="https://github.com/VasyanVC"><picture><img src="../author-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> のリリースとして表示しないでください。</p>

<sub>関連項目 · <a href="#証明書デジタル署名ファイル検証">証明書、デジタル署名、ファイル検証</a> · <a href="#配布とサードパーティ製パッケージ">配布とサードパーティ製パッケージ</a> · <a href="#プロジェクトのメンテナンスとアップデート">プロジェクトのメンテナンスとアップデート</a></sub>

### 配布とサードパーティ製パッケージ

<p>アプリケーションとゲーム。 ゲームの起動にはお手持ちのゲームから取得したファイルが必要です。<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> は無許可のコピーへのリンクを提供しません。ゲームを購入しただけで、その内容を再配布する権利が得られるわけではありません。</p>

<p>作業ファイル。 このビルドには再コンパイルしたコード、ミッションのスクリーンショット、画面用の画像、ゲームのロゴ、音声サンプルが含まれます。これらの配布には別途法的根拠が必要です。作業用ライブラリにはゲーム素材、システムソフトウェア、個人データが含まれる場合もあります。</p>

<p>サードパーティ製パッケージ。 <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> の作者は第三者のゲーム、システムソフトウェア、セーブデータの同梱を許可していません。プロジェクト名やロゴだけではパッケージの真正性を確認できません。各当事者の責任はその行為と適用法によって異なります。</p>

<sub>関連項目 · <a href="#ファイルの共有やビルドの公開前に">公開前</a> · <a href="#利用保証および責任">利用、保証および責任</a> · <a href="#個人利用と共有">個人利用と共有</a></sub>

### 利用、保証および責任

<p>ゲームを起動する前に。 素材は利用する権限のある範囲でのみ使用してください。条件は地域、エディション、更新内容によって異なる場合があります。このアプリは、アクセス制御の回避、他の利用者のデータの取得、保護されたファイルの共有を許可するものではありません。</p>

<p>互換性。 法令で認められる範囲で、本ソフトウェアは現状のまま提供されます。不具合のない動作、ゲームの全バージョンとの互換性、すべてのドライバーや機器への対応、バージョン変更時の進行状況の引き継ぎは保証されません。</p>

<p>責任。 適用法で認められる範囲で、作者はプログラムの利用に伴うデータの消失やその他の損害について責任を負いません。契約で排除できない権利や保証はすべて引き続き有効です。</p>

<sub>関連項目 · <a href="#クレジット権利ライセンス">クレジット、権利、ライセンス</a> · <a href="#ファイルの共有やビルドの公開前に">公開前</a></sub>

<sub><b>法令と判例</b></sub>

### 相互運用性とコードの利用範囲

<p>このプロジェクトは有志による非営利の取り組みです。作者はランチャーやその更新に料金を請求しません。自作の MOD も無料で提供する予定です。寄付による限定アクセスはありません。ゲームのインストールパッケージ、更新データ、ゲーム機のシステムソフトウェアは別途適法に入手してください。</p>

<p>ロシア。<a href="https://www.consultant.ru/document/cons_doc_LAW_64629/3cbc9e0590122df6ade6baf1d39f9ee34411c24a/">ロシア民法第1280条</a>は、許可された利用中にプログラムの動作を調べることと逆コンパイルを区別しています。同条第3項は、逆コンパイルの条件としてプログラムの複製物を適法に所持し、独自に開発したプログラムの相互運用性を確保するために逆コンパイルが必要であることを求めています。必要な情報が他の情報源から入手できなかったことも条件で、解析の対象は必要なコード部分に限られます。</p>

<p>得た情報は相互運用性の確保にのみ使用でき、第三者に伝えられるのもその目的に必要な範囲に限られます。表現が実質的に類似するプログラムの作成や、その他の排他的権利を侵害する行為に利用することはできません。これらの条件はゲーム全体の移植を一律に認めるものではありません。技術的保護手段については<a href="https://www.consultant.ru/document/cons_doc_LAW_64629/b308f637fbec133fdf6e9aa889f9f06620285695/">ロシア民法第1299条</a>が別に定めています。</p>

<p>EU と米国。EU <a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX%3A32009L0024">指令 2009/24/EC</a> 第6条と <a href="https://www.law.cornell.edu/uscode/text/17/1201">17 USC § 1201</a>(f) では、相互運用性を確保するための要件が異なります。<a href="https://law.justia.com/cases/federal/appellate-courts/F3/203/596/474793/">Sony v. Connectix</a> では米国の裁判所がエミュレーター開発時の BIOS の中間的な複製を検討しました。この判決はゲーム自体のロジックを変換したコードの配布に自動的に適用されるものではありません。</p>

<p>不具合の報告には、エディション ID、ゲームとランチャーのバージョン、再現手順、期待した結果、実際の結果を記載してください。ログから個人情報を削除し、ゲームのイメージファイル、メモリダンプ、ファームウェア、逆コンパイルしたコードの断片は添付しないでください。</p>

<sub>関連項目 · <a href="#個人利用と共有">個人利用と共有</a> · <a href="#リバースエンジニアリングと静的再コンパイル">リバースエンジニアリングと静的再コンパイル</a> · <a href="#国際規範と判例">判例</a> · <a href="#ファイルの共有やビルドの公開前に">公開前</a> · <a href="#アドオンの権利と公開条件">追加機能の権利</a></sub>

### 判例に見る再コンパイルと相互運用性

<p>目的。 静的再コンパイルでは、実行前に命令を別のアーキテクチャ向けに変換します。新しい機器でもソフトウェアを使い続けたり、操作や表示の選択肢を増やしたりできる場合があります。法的な評価は、開発に使う資料、生成物が再現する内容、利用者に提供するものによって異なります。</p>

<p>米国における相互運用性。 <a href="https://law.justia.com/cases/federal/appellate-courts/F2/977/1510/305345/">Sega v. Accolade</a> と <a href="https://law.justia.com/cases/federal/appellate-courts/F3/203/596/474793/">Sony v. Connectix</a> では、機能上の互換性要件を調べるための中間的な複製が、各事件の事情の下でフェアユースに当たると判断されました。分析の必要性と完成した製品の性質が考慮されました。変換したゲームコードの配布を一律に認めた判決ではありません。</p>

<p>EU における機能と表現。 <a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX:62010CJ0406">SAS Institute v. World Programming</a> では、プログラムの機能と保護される表現が区別されました。<a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX%3A32009L0024">指令 2009/24/EC</a> 第5条第3項は、許可された操作を行う際にプログラムの動作を観察することについて定めています。第6条は、独自に作成したプログラムの相互運用に必要で、それまで容易に入手できなかった情報を得るための限定的な例外を定めています。分析の範囲と、その後の情報の利用には制限があります。</p>

<p><a href="https://law.justia.com/cases/federal/appellate-courts/F3/387/522/532493/">Lexmark International v. Static Control Components</a>, 387 F.3d 522 (US, 2004). 米国第6巡回区控訴裁判所は仮差止命令を取り消し、事件を原審に差し戻しました。トナーの使用量を管理するプログラムについて、実装方法の選択を狭める技術的制約を検討しました。互換性の要件と、特定の実装方法を選んだ理由を分けて記録することの重要性を示す例です。</p>

<p>特定のビルドの確認。 独自に作成したランタイムのコード、変換した命令、ゲームの素材は区別してください。利用者にゲームの所有を求めても、配布物に含まれるファイルの権利関係は解決しません。リリースごとに内容、出所、配布の根拠を記録してください。無償提供や作者の明記だけでは必要な許諾に代えられません。</p>

<sub>関連項目 · <a href="#リバースエンジニアリングと静的再コンパイル">リバースエンジニアリングと静的再コンパイル</a> · <a href="#ソフトウェアとライセンスに関する判例">ソフトウェアとライセンスに関する判例</a></sub>

### 国際規範と判例

<p>条約。 <a href="https://www.wipo.int/edocs/pubdocs/en/wipo_pub_287-accessible1.pdf">ベルヌ条約</a>（第5条、第9条、第12条）は複製と翻案を扱います。<a href="https://www.wto.org/ENGLISH/docs_e/legal_e/31bis_trips_04_e.htm">TRIPS</a> 協定（第9条、第10条、第13条）はソースコードとオブジェクトコードを保護します。<a href="https://www.wipo.int/edocs/mdocs/diplconf/en/crnr_dc/crnr_dc_94.html">WIPO 著作権条約</a>（第2条、第4条、第10条、第11条）はアイデアと表現を区別し、例外と技術的手段について定めています。許される利用の範囲は適用法によって決まります。</p>

<p>欧州連合。 <a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX%3A32009L0024">指令 2009/24/EC</a> の第4条から第6条では、排他的権利、プログラムの動作の観察、逆コンパイルを区別しています。独自に作成したプログラムの相互運用性を確保するための逆コンパイルには、特定の条件があります。特に、必要な情報が容易に入手できず、作業が必要な部分に限られることが条件です。得た情報の利用や開示にも制限があります。</p>

<p><a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX:62010CJ0406">SAS Institute v. World Programming</a>, C‑406/10 (2012). EU 司法裁判所は機能と保護される表現を区別しました。同じ動作を再現するという理由だけでコードの複製が認められるわけではありません。</p>

<p><a href="https://eur-lex.europa.eu/legal-content/en/TXT/?uri=CELEX%3A62012CJ0355">Nintendo v. PC Box</a>, C‑355/12 (2014). 裁判所はゲーム独自の画像と音声が保護対象になり得ると認め、技術的保護手段の相当性を検討しました。コードとゲーム素材は別々に評価する必要があります。</p>

<p><a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX:62023CJ0159">Sony Computer Entertainment Europe v. Datel</a>, <a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX:62023CJ0159">C‑159/23</a> (2024). EU 司法裁判所は 2024 年 10 月 17 日の判決の第 50～52 段落で、データの性質と元のプログラムを同時に実行する必要性がなぜ判断の鍵となったのかを説明しています。判決の適用範囲については「アドオンの権利と公開条件」を参照してください。</p>

<p><a href="https://law.justia.com/cases/federal/appellate-courts/F2/977/1510/305345/">Sega v. Accolade</a>, 977 F.2d 1510 (US, 1992). 米国第9巡回区控訴裁判所は、正当な目的で保護対象外の機能要素を調べる唯一の手段が逆アセンブルだった場合に、フェアユースを認めました。完成品に関する別の論点については判断を留保しました。</p>

<p><a href="https://law.justia.com/cases/federal/appellate-courts/F3/203/596/474793/">Sony v. Connectix</a>, 203 F.3d 596 (US, 2000). 米国第9巡回区控訴裁判所は、エミュレーター開発中の中間的な複製をフェアユースと認めました。完成したエミュレーターには <a href="https://www.sony.com/en/"><picture><img src="../marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> が著作権を持つ素材は含まれていませんでした。変換後のゲームコードの配布は別途検討が必要です。米国ではアクセス制御に <a href="https://www.law.cornell.edu/uscode/text/17/1201">17 USC § 1201</a> も適用されます。</p>

<p>適用範囲。 これらの判決は個別の紛争に関するものであり、<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> について判断したものはありません。特定のビルドの評価は内容、配布方法、適用法によって異なります。</p>

<sub>関連項目 · <a href="#相互運用性とコードの利用範囲">相互運用性とコードの利用範囲</a> · <a href="#互換性改変ライセンス">互換性、改変、ライセンス</a> · <a href="#ソフトウェアとライセンスに関する判例">ソフトウェアとライセンスに関する判例</a> · <a href="#インターフェース表現方法利用目的に関する判例">インターフェース、表現方法、利用目的に関する判例</a></sub>

### 互換性、改変、ライセンス

<p><a href="https://law.justia.com/cases/federal/appellate-courts/F2/964/965/341457/">Lewis Galoob Toys v. Nintendo</a>, 964 F.2d 965 (US, 1992). 米国第9巡回区控訴裁判所は <a href="https://law.justia.com/cases/federal/appellate-courts/F2/964/965/341457/">Game Genie</a> のメーカーを勝訴とした原判決を維持しました。表示の変更は原作に依存しており、独立して固定された別の版を作るものではありませんでした。この判断が改変版ゲームのアーカイブにも当然に及ぶわけではありません。</p>

<p><a href="https://law.justia.com/cases/federal/appellate-courts/F3/154/1107/625110/">Micro Star v. FormGen</a>, 154 F.3d 1107 (US, 1998). 有料のステージ集をめぐる訴訟で、米国第9巡回区控訴裁判所は権利者が勝訴する可能性が高いと判断し、仮差止命令を出すよう指示しました。マップファイルは既存のゲーム画像を使って新たなエピソードを構成していました。パッケージからテクスチャを除いただけでは問題は解決しませんでした。</p>

<p><a href="https://law.justia.com/cases/federal/appellate-courts/F2/975/832/163650/">Atari Games v. Nintendo</a>, 975 F.2d 832 (US, 1992). 米国連邦巡回区控訴裁判所は仮差止命令を維持しました。ソースコードの入手経緯と、保護される表現を複製した状況が重視されました。相互運用を目的としても、どのような出所の資料でも利用できるわけではありません。</p>

<p><a href="https://law.justia.com/cases/federal/appellate-courts/F3/422/630/569453/">Davidson &amp; Associates v. Jung</a>, 422 F.3d 630 (US, 2005). 米国第8巡回区控訴裁判所は、代替ネットワークサービスをめぐる訴訟で <a href="https://www.blizzard.com/">Blizzard</a> と <a href="https://www.vivendi.com/"><picture><img src="../marks/vivendi.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vivendi</a> の勝訴判決を維持しました。争点は同意した規約と保護手段の回避でした。ローカルでの実行とネットワークサービスの再現では論点が異なります。</p>

<p><a href="https://curia.europa.eu/site/upload/docs/application/pdf/2012-07/cp120094en.pdf#page=1">UsedSoft v. Oracle</a>, C‑128/11 (EU, 2012). 裁判所は、無期限のライセンスで有償提供されたダウンロード版ソフトウェアの頒布権の消尽を検討しました。転売時には最初の購入者が自分のコピーを使用できない状態にする必要がありました。ゲームの追加コピーを公開できるという判断ではありません。</p>

<p><a href="https://www.supremecourt.gov/opinions/20pdf/18-956_new_o7jp.pdf#page=5">Google v. Oracle America</a>, 593 U.S. 1 (US, 2021). 米国最高裁は著作権による保護が成立すると仮定し、Java API の宣言を再利用した特定の事例についてフェアユースを認めました。利用目的、著作物の性質、利用量、市場への影響を考慮しました。この判断が実装全体やゲームの画像にも当然に適用されるわけではありません。</p>

<sub>関連項目 · <a href="#判例に見る再コンパイルと相互運用性">判例に見る再コンパイルと相互運用性</a> · <a href="#アドオンの権利と公開条件">追加機能の権利</a></sub>

### ソフトウェアとライセンスに関する判例

<p><a href="https://eur-lex.europa.eu/legal-content/EN/TXT/PDF/?uri=CELEX%3A62020CJ0013#page=13">Top System v. Belgian State</a>, C‑13/20 (EU, 2021). 裁判所は、適法にプログラムを入手した人が動作に影響する不具合を修正するために必要な逆コンパイルを検討しました。必要性、作業範囲、適用される契約条件が重要です。得られたコードを無制限に公開できるという判断ではありません。</p>

<p><a href="https://law.justia.com/cases/federal/appellate-courts/cafc/08-1001/08-1001-2011-03-27.html">Jacobsen v. Katzer</a>, 535 F.3d 1373 (US, 2008). 米国連邦巡回区控訴裁判所は Artistic License の該当条項を著作権ライセンスの条件と判断し、事件を原審に差し戻しました。無償提供でも作者の明記やライセンス上の義務はなくなりません。<a href="https://choosealicense.com/licenses/gpl-2.0/"><picture><img src="../marks/gnu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL</a> はその条項に基づいて個別に評価する必要があります。</p>

<p><a href="https://law.justia.com/cases/federal/appellate-courts/ca9/09-15932/09-15932-2011-02-25.html">MDY Industries v. Blizzard Entertainment</a>, 629 F.3d 928 (US, 2010). 米国第9巡回区控訴裁判所は契約上の約束と著作権ライセンスの範囲を限定する条件を区別しました。技術的保護手段は別に検討されました。オンラインゲームの自動化に関する訴訟から、ローカルの変更機能に一律に適用できる規則は導けません。</p>

<sub>関連項目 · <a href="#相互運用性とコードの利用範囲">相互運用性とコードの利用範囲</a> · <a href="#コードの出所と開発ツール">コードの出所と開発ツール</a></sub>

### インターフェース、表現方法、利用目的に関する判例

<p><a href="https://eur-lex.europa.eu/legal-content/EN/TXT/?uri=CELEX%3A62009CJ0393">BSA v. Ministerstvo kultury</a>, C‑393/09 (EU, 2010). 裁判所はプログラムの保護とグラフィカルユーザーインターフェースの保護を区別しました。独創的なインターフェースは独立した著作物として認められる場合があります。プログラムのライセンスがすべての画像や画面表示に及ぶとは限りません。</p>

<p><a href="https://law.justia.com/cases/federal/district-courts/new-jersey/njdce/3%3A2009cv06115/235418/61/">Tetris Holding v. Xio Interactive</a>, 863 F. Supp. 2d 394 (US, 2012). 米国ニュージャージー地区連邦地方裁判所はゲームの視覚表現と特徴的な見せ方を検討し、原告側に有利な略式判決を下しました。視覚表現の模倣を評価する際には、ルールとその表現を区別することが重要です。</p>

<p><a href="https://supreme.justia.com/cases/federal/us/510/569/case.pdf#page=1">Campbell v. Acuff-Rose Music</a>, 510 U.S. 569 (US, 1994). 音楽のパロディーをめぐる訴訟で、米国最高裁は商業性だけで結論を出す考え方を退けました。フェアユースの判断要素は総合的に評価されます。すべての無料アプリが条件を満たすという判決ではありません。</p>

<p><a href="https://www.supremecourt.gov/opinions/22pdf/21-869_87ad.pdf?os=vb_#page=7">Andy Warhol Foundation v. Goldsmith</a>, 598 U.S. 508 (US, 2023). 米国最高裁は雑誌向けの特定の画像利用許諾について、フェアユースの第1の判断要素を検討しました。問題となった利用の目的と文脈が重視されました。画風を変えただけでは公開する権利の有無は決まりません。</p>

<sub>関連項目 · <a href="#スクリーンショットロゴサウンドhud素材">スクリーンショット、ロゴ、サウンド、HUD素材</a> · <a href="#ゲームプラットフォーム商標">ゲーム、プラットフォーム、商標</a></sub>

### ファイルの共有やビルドの公開前に

<p>目的と影響。 米国著作権法（17 USC § 107）では、利用目的、著作物の性質、利用した部分の量、市場への影響を考慮します。無償配布や作者の明記だけでフェアユースが認められるとは限りません。例外の規定は国や地域によって異なります。</p>

<p>パッケージの内容。 実行ファイル、埋め込み画像、音声サンプル、キャッシュ、アーカイブ、ドキュメントを確認してください。各項目の出所と配布権限を調べ、再配布の根拠を確認できないものは除外してください。</p>

<p>フリーソフトウェア。 <a href="https://choosealicense.com/licenses/gpl-2.0/"><picture><img src="../marks/gnu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL</a> の対象となるコンポーネントについては、適用されるライセンスの版と、必要なビルドスクリプトを含む対応するソースコードの提供方法を確認してください。元のプロジェクトへのリンクだけでは変更部分のソースコードの代わりになりません。依存コンポーネントごとの条件も確認してください。</p>

<p>個人情報。 スクリーンショットやログを公開する前に、プレイヤー名、フォルダー名、パス、システム情報を確認してください。公開する報告にはプロフィールのアーカイブ一式やゲームファイルを添付しないでください。初回の報告では通常、バージョン番号、問題が起きた項目、再現手順があれば十分です。</p>

<sub>関連項目 · <a href="#相互運用性とコードの利用範囲">相互運用性とコードの利用範囲</a> · <a href="#配布とサードパーティ製パッケージ">配布とサードパーティ製パッケージ</a> · <a href="#データプライバシーネットワーク通信">データ、プライバシー、ネットワーク通信</a></sub>

↑ [目次](#目次)

## 10 ライセンス本文と注意事項

<sub><picture><img src="../marks/github.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;GitHub · <a href="../../i18n/ja/docs/Notices.md">各コンポーネントの権利表記</a> · <a href="../../i18n/ja/docs/Rights.md">権利と配布</a></sub>

<p>ここではプロジェクトとビルドに使用するコンポーネントの資料を原文で掲載しています。リリースごとに内容が異なる場合があります。</p>

1. [Project Nativ · GNU GPL v2+](../NOTICES.txt#L30)
2. [Onest · SIL OFL 1.1](../NOTICES.txt#L372)
3. [Roboto Condensed · SIL OFL 1.1](../NOTICES.txt#L468)
4. [Outfit · SIL OFL 1.1](../NOTICES.txt#L564)
5. [Dear ImGui](../NOTICES.txt#L660)
6. [LibAtrac9](../NOTICES.txt#L684)
7. [Kenney · Input Prompts](../NOTICES.txt#L708)
8. [Monocypher](../NOTICES.txt#L738)
9. [AMD FidelityFX](../NOTICES.txt#L908)
10. [AMD FSR 3.1.6](../NOTICES.txt#L932)
11. [AMD FSR 2.3.4](../NOTICES.txt#L956)
12. [LLVM · Apache 2.0 with LLVM Exceptions](../NOTICES.txt#L980)
13. [Python 3.14 · llvm-mingw](../NOTICES.txt#L1262)
14. [libffi · llvm-mingw](../NOTICES.txt#L1542)
15. [Microsoft WebView2 SDK 1.0.4370.26 · License](../NOTICES.txt#L1566)
16. [Microsoft WebView2 SDK 1.0.4370.26 · Notice](../NOTICES.txt#L1596)
17. [.NET 8.0.34 · License](../NOTICES.txt#L1684)
18. [.NET 8.0.34 · Third-party notices](../NOTICES.txt#L1710)
19. [7-Zip 26.05 · External](../NOTICES.txt#L2985)
20. [zlib 1.3.1](../NOTICES.txt#L3134)
21. [vgmstream · HE-VAG · ISC](../NOTICES.txt#L3157)
22. [stb_image](../NOTICES.txt#L3173)
23. [stb_image_write](../NOTICES.txt#L3211)
24. [SDL3](../NOTICES.txt#L3249)
25. [SMAA](../NOTICES.txt#L3270)

↑ [目次](#目次) · [プロジェクト](../../i18n/ja/README.md)
