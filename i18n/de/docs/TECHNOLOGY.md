# Von der PS Vita zu Windows

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/TECHNOLOGY.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/TECHNOLOGY.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="TECHNOLOGY.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/TECHNOLOGY.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/TECHNOLOGY.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/TECHNOLOGY.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/TECHNOLOGY.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/TECHNOLOGY.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#erste-schritte"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="README.md#projektreferenz">🧩 Projektreferenz</a></sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Dateien und Build-Schritte</summary>

Lokal wurden mit SDK-Parametern die Auswahl aller vier Regionen, ungültige Eingaben, getrennte Profile und der Start von PCSB00232 mit Update 1.02 getestet. Die Installation über den Katalog wurde noch nicht getestet.

Der Quellcode für Launcher, Rekompilierer und Laufzeitumgebung steht unter src. Ein vollständiger Build benötigt weitere Abhängigkeiten und lokale Dateien. Spiel, Firmware und Schlüssel sind nicht enthalten.

Für die lokale Vorschau von 0.0.2 wird auch das ursprüngliche Windows-ZIP-Archiv von 0.0.1 benötigt. Es enthält Ressourcen und vorkompilierte Programme.

Öffne in [RecompLauncher](https://recomplauncher.com/sdk) die Funktion **Easy Setup** für Reclassified 0.0.2 und wähle den Ordner des Hauptspiels. Optional kannst du den separaten Ordner des Updates 1.02 für dieselbe Region und die offizielle PS Vita-Systemsoftware 3.74 als Original-PUP oder geprüften Systemordner angeben.

Warte auf die Bestätigung des Imports. RecompLauncher importiert die ausgewählten Dateien einmalig bei der Vorbereitung. Mit **Play** öffnest du Reclassified. Falls du die Systemsoftware übersprungen hast, füge sie dort hinzu. Bereite die Shader vor und starte das Spiel.

Du kannst Reclassified.exe direkt starten, ohne RecompLauncher zu installieren. Beim direkten Start oder nach Auswahl von **Skip Easy Setup** importierst du die Dateien manuell in der Spieleinrichtung. Den Installationsordner von RecompLauncher musst du in Reclassified nicht auswählen.

Nach bestätigtem Import ist das Spiel in der Bibliothek gespeichert. Zum Spielen brauchst du die Originalkopie nicht mehr. Die Quelldateien oder das Spielabbild außerhalb der Installation kannst du löschen. Behalte eine Sicherung für die Neuinstallation.

Behalte die gesamte Reclassified-Installation samt Daten. Beim direkten Start liegen sie in `Data`, beim Start über [RecompLauncher](https://recomplauncher.com/sdk) in `recompdata`. Profile werden nicht automatisch zwischen den Ordnern übertragen.

Ein Eintrag im Katalog von [RecompLauncher](https://recomplauncher.com/sdk) ist noch nicht bestätigt.

Der eigene Code von Reclassified und die Automatisierung der Dokumentation stehen unter [GPL-3.0-only](../../../LICENSE). Für Fremdkomponenten gelten eigene Lizenzen. Rechte am Spiel, an Firmware, Grafiken oder Marken werden nicht eingeräumt.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 📦 **<a href="../../../docs/guide/de.md#03-einrichtung-und-start">03 Einrichtung und Start</a>** — <a href="../../../docs/guide/de.md#so-funktioniert-die-shader-kompilierung">So funktioniert die Shader-Kompilierung</a>
- ⚙️ **<a href="../../../docs/guide/de.md#08-technologie-und-daten">08 Technologie und Daten</a>** — <a href="../../../docs/guide/de.md#statische-rekompilierung-schritt-für-schritt">Statische Rekompilierung Schritt für Schritt</a> · <a href="../../../docs/guide/de.md#speicher-systemaufrufe-und-kompatibilität">Speicher, Systemaufrufe und Kompatibilität</a> · <a href="../../../docs/guide/de.md#vom-zeichenbefehl-zum-bild">Vom Zeichenbefehl zum Bild</a> · <a href="../../../docs/guide/de.md#so-funktioniert-reclassified">So funktioniert <picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>

</details>

[Sprachen und Werkzeuge](#sprachen-und-werkzeuge) · [Ablaufdiagramm zum Spielstart](#ablaufdiagramm-zum-spielstart) · [Glossar](#glossar) · [Originalspiel](#originalspiel) · [Mitwirkende und verwandte Projekte](Projects.md#mitwirkende)

<sub>Diese Seite beschreibt die <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version. Die [Plattform-Roadmap](ROADMAP.md#reihenfolge-der-plattformen) informiert über geplante Portierungen.</sub>

Der Launcher ermittelt die Region und Version deiner Kopie und wählt automatisch die passende vorab erstellte <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>-Datei aus. Dein PC muss den Spielcode nicht kompilieren.

## Sprachen und Werkzeuge

| Sprache oder Format | Einsatzbereich |
| --- | --- |
| <picture><img src="../../../docs/marks/chip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C | Neu kompilierter Spielcode, native Laufzeitumgebung und Darstellung mit <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| <picture><img src="../../../docs/marks/cplusplus.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C++ | Kommunikation zwischen Launcher und Laufzeitumgebung sowie das Overlay im Spiel. |
| <picture><img src="../../../docs/marks/csharp.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C# · <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET 8 | Die <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows-Anwendung und ihre Anbindung an <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2. |
| <picture><img src="../../../docs/marks/html5.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;HTML · <picture><img src="../../../docs/marks/css3.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;CSS · <picture><img src="../../../docs/marks/javascript.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;JavaScript | Aufbau, Gestaltung und Verhalten der Launcher-Oberfläche. |
| <picture><img src="../../../docs/marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLSL | Shader für Grafikeffekte, die beim Erstellen des Spiels in SPIR-V übersetzt werden. |
| <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python | Werkzeuge für die statische Rekompilierung und mitgelieferte Hilfsprogramme für den Dateiimport und die Profilverwaltung. |
| <picture><img src="../../../docs/marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell | Skripte zum Erstellen und Testen der Anwendung während der Entwicklung. |
| Markdown · YAML | Anleitungen, Workflows für <picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Actions, Formulare für Fehlermeldungen und Diskussionsvorlagen. |

> ℹ️ Der Bereich [Languages](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-repository-languages) wertet die Dateien im Standardbranch aus. Der Quellcode für Launcher, Rekompilierer und Laufzeitumgebung steht unter src. Ein vollständiger Build benötigt weitere Abhängigkeiten und lokale Dateien. Spiel, Firmware und Schlüssel sind nicht enthalten. Der Code im ZIP-Archiv des Releases fließt nicht in diese Statistik ein.

## Ablaufdiagramm zum Spielstart

Der Launcher ermittelt anhand der Titel-ID und Spielversion den benötigten Build. Für die [Systemsoftware](Installation.md#4-systemsoftware-einrichten) wird Version 3.74 oder neuer angestrebt. Jede Version benötigt eine geprüfte Originaldatei von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Dieser Build akzeptiert ausschließlich die unveränderte PUP-Datei von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony für Version 3.74. Der Launcher bereitet die Grafikpipelines auf deinem PC vor.

```mermaid
flowchart TD
    subgraph Dev["Build beim Entwickler"]
        A["Vita-Code in C übersetzen"] --> B["Für Windows x64 kompilieren"]
    end
    subgraph PC["Einrichtung beim Spieler"]
        C["Spiel und Patch prüfen"] --> D["Passende Laufzeitumgebung auswählen"]
        D --> E["PS Vita 3.74 · Sony / PUP / 📂"]
        E --> F["Grafikpipelines vorbereiten"]
        F --> G["Mit lokalem Profil starten"]
    end
    B --> C
```

[Edition prüfen](Setup.md) · [Ablauf als Tabelle anzeigen](#einen-spielstart-schritt-für-schritt-verfolgen) · [Shader-Vorbereitung](#shader-vorbereitung)

## Einen Spielstart Schritt für Schritt verfolgen

**📦 Version 0.0.1 · <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 31. Dezember 2026**

<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> 3.15.2 · <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06

Die portable Version 0.0.1 verwendet <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 aus dem Ordner <code>App/WebView2</code>. Ein Update der systemweiten Laufzeitumgebung ändert diese Kopie nicht. Die Lizenz für das mitgelieferte <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06 findest du in <code>App/Nativ/7zip/License.txt</code>.

Die portable Version enthält <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> und <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Bleibt das Fenster leer, prüfe, ob der Ordner <code>App</code> vorhanden ist, und entpacke das Archiv erneut in einen neuen Ordner. Das Spiel benötigt einen <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>-Treiber vom Hersteller deiner Grafikkarte oder deines PCs.

📦 [Installation](Installation.md) · 👤 [Profil übertragen](Profiles.md) · 🛟 [Starthilfe](../SUPPORT.md)

| Phase | Was passiert | Prüfpunkte |
| --- | --- | --- |
| **Schnellstart** | Der Launcher ermittelt die Region und Version deiner Kopie und wählt automatisch die passende vorab erstellte <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>-Datei aus. Dein PC muss den Spielcode nicht kompilieren. | [Build-Komponenten](Projects.md#was-reclassified-verwendet) |
| Editionsauswahl | Der Launcher ermittelt anhand der Titel-ID und Spielversion den benötigten Build. | [1.00 · 1.02](Editions.md) |
| Lokale Vorbereitung | Spieldateien und Systemsoftware werden separat verifiziert. | [Import und Firmware](Installation.md) |
| Grafik vorbereiten | Die ausgewählten Grafikeinstellungen bestimmen, welche Pipelines bereit sein müssen. | [Shader-Cache](#shader-vorbereitung) |
| Gameplay | Die Laufzeitumgebung verarbeitet Aufrufe des Spiels und übermittelt Grafikbefehle. | [Bildzeiten und Speicherverbrauch](Performance.md) |

## Was wird auf meinem PC kompiliert?

Prüfe nach einem Wechsel der Grafikkarte oder einem Treiberupdate, ob die Shader bereit sind.

| Frage | Antwort |
| --- | --- |
| Was ist der statische Recompiler? | Das [Werkzeug in <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ), das die Maschinenbefehle der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-CPU in C übersetzt. |
| Was ist <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Der Launcher ermittelt die Region und Version deiner Kopie und wählt automatisch die passende vorab erstellte <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>-Datei aus. Dein PC muss den Spielcode nicht kompilieren. |
| Kann ich das Spiel aus diesem Repository kompilieren? | Für die lokale Vorschau von 0.0.2 wird auch das ursprüngliche Windows-ZIP-Archiv von 0.0.1 benötigt. Es enthält Ressourcen und vorkompilierte Programme. |

<details><summary>🔎 Praktisches Beispiel · Was ändert sich, wenn ich ein Spiel-Update installiere?</summary>

Nimm als Beispiel eine <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US-Ausgabe mit der Titel-ID PCSE00097. Die Titel-ID bleibt bei einem Wechsel der Spielversion gleich.

| Deine Spielkopie | Was der Launcher auswählt | Checkliste |
| --- | --- | --- |
| Nur Basisspiel | Die Laufzeitumgebung für PCSE00097 in Version 1.00 | [Basisspiel](Setup.md#pcse00097-100) |
| Basisspiel mit passendem Update auf 1.02 | Die <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US-Laufzeitumgebung für Version 1.02 | [Aktualisiertes Spiel](Setup.md#pcse00097-102) |

Warte, bis der Import abgeschlossen ist. Bereite die Shader für deine Grafikkarte vor, wenn du dazu aufgefordert wirst, und wähle dann „Spielen“.

</details>

## Vor dem Spiel

1. **Auswahl der Eingabedatei.** Titel-ID und Version bestimmen, welche ausführbare Spieldatei für einen Test verwendet wird.
2. **Statische Übersetzung.** Die Toolchain übersetzt <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM- und Thumb-Code vorab in C.
3. **Schnellstart** · Prüfe nach einem Wechsel der Grafikkarte oder einem Treiberupdate, ob die Shader bereit sind.

## Während des Spiels

[📊 Bildzeiten messen](Performance.md#einen-test-auswählen) · [💡 Beleuchtungsergebnisse vergleichen](Performance.md#beleuchtungstest-in-mission-1) · [🎛️ Grafik anpassen](PLAYER.md#grafik-und-leistung)

| Komponente | Aufgabe |
| --- | --- |
| Laufzeitumgebung | Stellt die <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Dienste bereit, die das übersetzte Programm aufruft |
| Grafikschicht | Setzt die <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM-Grafikbefehle der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita über <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU und <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan für die GPU des Hostsystems um |
| Desktop-Launcher | Wählt ein Profil aus und verwaltet lokale Einstellungen |
| Menü im Spiel | Macht Einstellungen während des Spiels zugänglich und tauscht sie mit dem Launcher aus |

Eine erfolgreiche Kompilierung prüft die Übersetzung und die Toolchain. Eine Paketprüfung bestätigt, dass die erwarteten Dateien vorhanden sind. Ein [Starttest](Editions.md#startprüfungen) überprüft die gewählte Laufzeitumgebung, die Erfassung der Sitzung und die Rückkehr zum Launcher. In einer Mission werden Eingabe und Rendering während des Spiels geprüft. Jedes Ergebnis beantwortet eine andere Frage.

## Shader-Vorbereitung

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ übersetzt unterstützte <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP-Programme in <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Eine Grafikpipeline verbindet die Shader mit dem für einen Zeichenaufruf benötigten Renderzustand. Der Launcher prüft die vorbereiteten Varianten für das gewählte Spiel und die Rendereinstellungen. Nach Änderungen am Treiber oder Cache kann es trotzdem länger dauern, eine Szene zum ersten Mal aufzurufen.

## Lokale Daten und Netzwerkzugriff

| Aktion | Datenfluss |
| --- | --- |
| „Informationen“ durchsuchen oder eigenes Profil ansehen | Die <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2-Oberfläche liest lokale Inhalte. |
| Offline spielen | Das aktive Profil speichert Einstellungen, Spielstände und lokale Ergebnisse auf dem PC. |
| [Ehrentafel](Projects.md#ehrentafel) aktualisieren | Der Launcher liest ohne Anmeldung eine öffentliche JSON-Datei von <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub und speichert die letzte gültige Liste lokal. |
| Systemsoftware herunterladen | Der Download von <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> erfordert eine Internetverbindung. Eine Original-PUP-Datei oder einen vorbereiteten Ordner für 3.74 kannst du offline prüfen. |
| Nach Updates suchen | Dieser Build ermittelt die installierte Version lokal. Ist ein Update-Repository eingerichtet, kann der Launcher auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub nach der neuesten öffentlich verfügbaren Version suchen. Die Download-Schaltfläche öffnet die Veröffentlichung im Browser. |
| Externe Anleitung öffnen | Der Standardbrowser verbindet sich mit der gewählten Website. |
| Profil exportieren | Der Launcher speichert am gewählten Ziel ein unverschlüsseltes ZIP-Archiv. |

Der Launcher prüft die Liste beim ersten Öffnen des Startbildschirms, danach etwa stündlich, solange er sichtbar ist, und sobald deine Verbindung wieder besteht. Schlägt eine Prüfung fehl, folgt der erste neue Versuch nach einer Minute. Die Abstände zwischen weiteren Versuchen betragen bis zu 15 Minuten. Bei ausgeblendetem Startbildschirm pausieren die Prüfungen.

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Offizielle Liste · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) · Der Launcher ruft die Liste nur von der vom Entwickler festgelegten Adresse ab. Änderungen an einer lokalen Kopie wirken sich nicht auf die Anzeige bei anderen Spielern aus.

Die lokale Kopie enthält Spitznamen, [Abonnementstufen](https://boosty.to/vasyanvc) und [einmalige Beiträge](https://boosty.to/vasyanvc/donate) in Rubel. Während du suchst oder einen QR-Code scannst, bleibt die angezeigte Liste unverändert. Schließe die vergrößerte Ansicht des Codes und die aufgeklappte Ehrentafel, um eine ausstehende Aktualisierung zu sehen.

Die Anfrage enthält weder deinen lokalen Spitznamen noch Spieldateien, Profil oder Zahlungsdaten. Der Serverbetreiber kann die Netzwerkadresse und die Kopfzeilen der Anfrage sehen. Eine fehlende oder ungültige Antwort verhindert das Spielen nicht.

Lokale Profile trennen die Einstellungen der einzelnen Spieler. Andere <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Benutzer mit Zugriff auf die zugrunde liegenden Dateien können sie möglicherweise lesen.

## Mitwirkende und Geltungsbereich

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified basiert auf [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Informationen zu den Technologien des Hostsystems findest du unter [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) und [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/). Dieses Dokumentationsrepository verbreitet weder eine Laufzeitumgebung noch Spielinhalte Dritter.

<details>
<summary><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ nach Themen erkunden</summary>

| Frage | Dokumentation von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| Wie wird <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Code zu einem nativen Programm? | [Architektur](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Was stellt die Dienste bereit, die das Spiel von der Konsole erwartet? | [Laufzeitumgebung](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Wie übersetzt der Compiler Grafikprogramme? | [Shader-Compiler](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Wie überprüft <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ seine Ergebnisse? | [Überprüfung](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Diese Anleitungen beziehen sich auf den Hauptbranch von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Welche Builds und Editionen hier getestet wurden, siehst du im [Testverlauf von <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#testergebnisse).

</details>

## Glossar

| Begriff | Bedeutung in diesem Projekt |
| --- | --- |
| AOT | Übersetzung und Kompilierung des Spielcodes im Voraus, noch vor dem Spielstart. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM und Thumb | Befehlssätze, die vom ursprünglichen CPU-Programm verwendet werden. |
| ABI | Aufrufkonventionen, die festlegen, wie Funktionen Argumente erhalten und Ergebnisse zurückgeben. |
| HLE | High-Level-Emulation eines Systemdienstes, der vom übersetzten Programm benötigt wird. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Grafikschnittstelle der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita zur Übermittlung von Renderbefehlen. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Das bei der Übersetzung verarbeitete Format für GPU-Programme der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Eine Zwischendarstellung für Shader-Programme, die mit <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan verwendet werden. |
| Titel-ID | Eine regionsspezifische Kennung wie PCSE00097. Sie bleibt bei passenden Spielupdates unverändert. |
| PKG und PUP | Ein Spiel- oder Patchpaket bzw. ein Systemsoftware-Update. |

---

[Erste Schritte](../README.md#erste-schritte) · [Benchmark-Ergebnisse](Performance.md) · [Rechtliche Hinweise zu den Komponenten](../../../docs/NOTICES.txt)

## Über Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ übersetzt die <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM- und Thumb-Befehle des Spiels vorab in C. Ein nativer Compiler erzeugt daraus die ausführbare PC-Datei. Beim Start wählt <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified die zur Edition passende Laufzeitumgebung, prüft die Dateien und lädt dein Profil. Du kannst lokal spielen, ohne einen separaten <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Emulator zu installieren oder ein Onlinekonto anzulegen.

**Was sich am PC ändert.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) hat die Laufzeitumgebung mit einem Desktop-Launcher und einem Overlay im Spiel verbunden. Mehrere Spieler können dieselbe Installation nutzen, jeweils mit eigenen Spielständen, eigener Steuerung, eigenem HUD und eigenem Trophäenverlauf. Wechsle von der Maus zum Controller, verschiebe ein HUD-Element oder vergleiche die Bildzeit vor und nach einer Grafikänderung. Bei der Rückkehr zum Launcher kannst du dasselbe Profil prüfen.

<details open><summary><strong>🖥️ Von der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita zum PC</strong></summary>

#### Was sich seit der Version für PlayStation Vita geändert hat

<p><strong>Das Original.</strong> Auf der <picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita spielst du mit zwei Sticks, dem Touchscreen und dem rückseitigen Touchpad. Die PC-Version behält die ursprünglichen Missionen und Trophäenziele bei. Der Mehrspielermodus ist noch nicht verfügbar. Der Start ist für 2027 geplant.</p>

<p><strong>Launcher.</strong> Erstelle Profile mit eigenen Spielständen und Einstellungen. Durchsuche die Hilfe, steuere die Hintergrundmusik und sieh dir die Ehrentafel an. Die Update-Suche ist verfügbar, wenn eine Quelle eingerichtet ist. Wähle aus 27 Avataren und behalte deine Spielzeit im Blick. Du kannst dein Profil samt Einstellungen und Spielfortschritt als ZIP-Datei übertragen. Beim ersten Profil sind Bildschirm, Grafik, Ton, Steuerung und HUD bereits eingerichtet.</p>

<p><strong>Spieleinrichtung.</strong> Importiere deine eigenen Dateien und wähle das passende Update für deine Edition sowie eine für diese Region verfügbare Spielsprache. In der Datenbank findest du Spieldateien, Spielstände und Protokolle.</p>

<p><strong>Shader.</strong> Bereite bekannte Shader vor dem Spielstart für deine GPU vor. Einige Effekte muss der Treiber eventuell noch verarbeiten, wenn du sie zum ersten Mal siehst.</p>

<p><strong>Audio.</strong> Wähle ein kabelgebundenes oder per <picture><img src="../../../docs/marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth verbundenes Ausgabegerät, das <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows erkennt. Teste die Kanäle und passe die Audioverzögerung an. Regle die Gesamtlautstärke sowie die Lautstärke von Effekten, Stimmen und Musik getrennt.</p>

<p><strong>Anzeige.</strong> Wähle Monitor, Fenstermodus, VSync und Sichtfeld. Auf dem PC sind 60 FPS voreingestellt. Du kannst auch die ursprünglichen 30 FPS wählen. Höhere Obergrenzen werden noch geprüft.</p>

<p><strong>Farbe.</strong> Vergleiche dasselbe Bild vor und nach der Kalibrierung. Passe Helligkeit, Kontrast, Gamma, Sättigung, Farbtemperatur, Farbton, Schatten und Lichter an.</p>

<p><strong>Grafik.</strong> Wähle GPU und Renderauflösung. Passe Schatten, Texturfilterung, Glanzlichter, Lichthöfe und Bloom an. In Version 1.02 kannst du auch die Detailstufen für Texturen und Modelle einstellen.</p>

<p><strong>Bildqualität.</strong> Nutze <picture><img src="../../../docs/marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR zur Kantenglättung oder zum Hochskalieren ohne Zwischenbildberechnung. Schalte die Funktion aus, um SMAA und die CAS-Schärfe getrennt einzustellen.</p>

<p><strong>Überwachung.</strong> Behalte im Spiel FPS, Framezeit, CPU-Auslastung und Audiowiedergabe im Blick. Die Vorschau im Launcher zeigt Beispielwerte.</p>

<p><strong>Steuerung.</strong> Passe Tastatur, Maus und Controller an. Statt per Touch kannst du per Tastendruck Granaten werfen oder die Luft anhalten. Die Hinweise im Spiel folgen deinem Layout und deiner Belegung.</p>

<p><strong>Controller.</strong> Wähle ein Controllerlayout oder lege eine eigene Belegung fest. Lass das Spiel automatisch zwischen Maus und Controller wechseln. Teste die Sticks und passe die Totzone an. Kompatible Controller unterstützen das Zielen per Gyroskop und Vibration. Auf den vom Entwickler getesteten Controllern funktionierte die Vibration.</p>

<p><strong>HUD und Overlay.</strong> Sieh dir die HUD-Layouts verschiedener Spielmodi an. Verschiebe Elemente, ändere ihre Größe oder blende sie aus und speichere deine Voreinstellungen. Lege eine Taste fest, um Einstellungen im laufenden Spiel ohne Pause zu ändern. In Version 1.02 bestätigt ein kurzes rotes Aufleuchten, dass du einen Gegner ausgeschaltet hast. Die Haltungsanzeige zeigt, ob du stehst, hockst oder liegst.</p>

<p><strong>Trophäen.</strong> Filtere die 34 ursprünglichen Trophäen nach Rang oder Status, prüfe den Fortschritt, sofern er angezeigt wird, und öffne einen Leitfaden. Freigeschaltete Trophäen bleiben im Profil und werden nicht mit dem <picture><img src="../../../docs/marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network synchronisiert.</p>

<p><strong>Training und Cheats.</strong> Überspringe Missionsvideos oder probiere in Version 1.02 einen der acht Kampfmodifikatoren aus, etwa unbegrenzte Munition. Das Überspringen allein startet kein Training. Fortschritt und Trophäen aus dem Training werden nicht ins Hauptprofil übernommen.</p>

<p><strong>Was gespeichert wird.</strong> Wenn du das Training regulär beendest, bleiben die Einstellungen für automatisches Sprinten und Untertitel erhalten. Änderst du über Cheats Punktestände oder schaltest du Trophäen frei, wird das im gewählten Profil gespeichert.</p>

#### Vor dem ersten Start

<p>Erstelle ein Profil und prüfe die Menüsprache. Öffne „Spiel einrichten“. Sind mehrere Editionen verfügbar, vergleiche zuerst den Regionscode mit dem deiner Spielkopie. Wähle dann die Spielsprache.</p>

<p>Prüfe Spieldateien und Systemsoftware getrennt. Schlägt eine Prüfung fehl, wähle auf der entsprechenden Karte die richtigen Dateien aus und wiederhole die Prüfung. Prüfe anschließend, ob die Shader bereit sind.</p>
</details>

## Originalspiel

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) erschien 2012 für <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita. Die kurzen Missionen waren für das Spielen unterwegs ausgelegt. „Operationen“ umfasst zehn Missionen, „Zeitprüfungen“ bietet fünf Herausforderungen gegen die Uhr und in „Feinde“ zeigt sich, wie lange du aufeinanderfolgenden Angriffswellen standhältst. Das Original hatte auch einen Mehrspielermodus.

Die aktuelle Version unterstützt lokales Spielen. [Der Mehrspielermodus ist für 2027 geplant.](ROADMAP.md#mehrspielermodus) Das Projekt verbindet sich derzeit weder mit offiziellen Spielservern noch meldet es sich bei einem Onlinekonto an oder synchronisiert <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation-Trophäen. Siehe die [ursprünglichen Spielmodi](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) und die [<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Trophäenliste](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Launcher-Referenz

<details open><summary><strong>⚙️ Von <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM-Befehlen zum gerenderten Bild</strong></summary>

#### Statische Rekompilierung Schritt für Schritt

<p>Das Analysewerkzeug ermittelt die Grenzen der Funktionen und die Sprünge zwischen ihnen. Der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Prozessor unterstützt zwei Befehlskodierungen, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> und Thumb. Zum korrekten Lesen einer Anweisung braucht man ihre Adresse und den Ausführungsmodus.</p>

<p>Der Recompiler beschreibt in C, wie sich die einzelnen Befehle auf Register, Flags und Verzweigungen auswirken. Ein bedingter Sprung kann etwa von den Flags abhängen, die der vorherige Befehl gesetzt hat. Die Übersetzung erhält diese Abhängigkeit. Die ursprünglichen Kommentare und Variablennamen der Entwickler lassen sich damit nicht wiederherstellen.</p>

<p>Der PC-Compiler erstellt aus dem C-Code und der Laufzeitumgebung vorab ein Programm für x64. Daher spricht man von statischer Rekompilierung. Beim Spielstart müssen die Funktionen nicht erneut übersetzt werden. Die Vorbereitung der GPU-Shader erfolgt separat.</p>

#### Speicher, Systemaufrufe und Kompatibilität

<p>Die Laufzeitumgebung ordnet Adressen im Speicher des <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Spiels den entsprechenden Speicherbereichen auf dem PC zu. Wo sie die Argumente eines Funktionsaufrufs findet und den Rückgabewert ablegt, ist in der Binärschnittstelle (ABI) festgelegt.</p>

<p>Die übersetzten Module verarbeiten einige der Aufrufe. Für andere bildet die Laufzeitumgebung die nötige Systemfunktion auf hoher Ebene nach (HLE). Beim Lesen einer Datei erwartet das Spiel zum Beispiel Daten und einen Ergebniscode im gewohnten Format.</p>

<p>Dieser Ansatz verbindet vorkompilierten Code mit der Emulation einzelner Systemdienste. Die Funktionen und ihre Zuordnungen sind auf ein einziges Spiel zugeschnitten. Bei einer anderen ausführbaren Datei können Adressen, Verzweigungen und Importe abweichen.</p>

#### Vom Zeichenbefehl zum Bild

<p>Die Spiellogik legt fest, was zu sehen sein soll. Die Grafikschicht verarbeitet die <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM-Befehle und bereitet Ressourcen für die GPU vor. Shader übernehmen einzelne Berechnungen wie die Transformation von Eckpunkten und die Bestimmung der Pixelfarben.</p>

<p>Dank des Caches kann das Spiel bereits vorbereitete Daten wiederverwenden. Prüfe nach einem Wechsel der GPU oder des Treibers im Launcher, ob die Shader einsatzbereit sind. Wenn du die Shader erneut vorbereitest, bleiben deine Spielstände erhalten.</p>
</details>

<details open><summary><strong>🎨 <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM-Übersetzung, Shader-Vorbereitung und Cache</strong></summary>

#### Reverse Engineering und statische Rekompilierung

<p>Beim Reverse Engineering wird untersucht, wie ein Programm mit seiner Laufzeitumgebung zusammenarbeitet. Die Controller-Unterstützung hängt zum Beispiel davon ab, wann das Spiel Eingaben abfragt, in welcher Reihenfolge es die Tastenzustände liest und welchen Wertebereich die Achsen haben.</p>

<p>Bei der Dekompilierung werden Maschinenbefehle in einer höheren Programmiersprache dargestellt. Ursprüngliche Namen, Kommentare und die Projektstruktur können dabei verloren gehen. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified benötigt die Originalquelldateien des Entwicklerstudios nicht, bearbeitet sie nicht und liefert sie nicht mit.</p>

<p><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified übersetzt <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a>-Anweisungen vorab in C und kompiliert den Code für x64. Der erzeugte Code setzt die Spiellogik um. Die Rechte zur Vervielfältigung, Bearbeitung und Verbreitung sind gesondert zu prüfen, auch wenn das ursprüngliche Quellprojekt im Paket fehlt.</p>

<p>Ein universeller Konsolenemulator ist für mehrere Programme ausgelegt. Diese Laufzeitumgebung bildet ausgewählte Systemdienste für ein einziges Spiel nach. Der Launcher prüft, ob die Spielausgabe unterstützt wird, bereitet lokale Dateien vor und übergibt die Profileinstellungen. Das Umbenennen des Ordners eines anderen Spiels macht dieses nicht kompatibel.</p>

#### So funktioniert Reclassified

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> und die Mitwirkenden von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ haben den statischen Recompiler und die Laufzeitumgebung entwickelt.</p>

<p><strong>Rekompilierung.</strong> Beim Erstellen der Anwendung übersetzt der Recompiler <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a>-Anweisungen in C-Quellcode. Ein Compiler erzeugt daraus eine ausführbare Datei für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Die Übersetzung muss nicht bei jedem Start wiederholt werden.</p>

<p><strong>Lokale Vorbereitung.</strong> Der Launcher prüft und entpackt die ausgewählten Daten, bereitet die Bibliothek vor und wendet das aktive Profil an. Er erstellt Arbeitsdateien, Konfigurationsdateien und Caches. Level, Texturen und Ton benötigen weiterhin deine Spieldaten.</p>

<p><strong>Zur Laufzeit.</strong> Die Laufzeitumgebung verarbeitet Systemaufrufe, Eingaben und Ton. Die PC-Version verwendet <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> und die Grafikschnittstelle <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Die Shader-Vorbereitung verringert den Aufwand beim Rendern. Die Leistung hängt von GPU, Treiber und Auflösung ab.</p>

#### Shader, Cache und Startbereitschaft

<p><strong>Zweck.</strong> Shader beschreiben die Rechenschritte, mit denen die GPU das Bild erzeugt. Die Vorbereitung verarbeitet bekannte Varianten im Voraus, damit beim ersten Anzeigen einer Szene weniger Arbeit anfällt. Die Übersetzung von CPU-Anweisungen erfolgt separat.</p>

<p><strong>Prüfung der Startbereitschaft.</strong> Starte nach der Prüfung von Spiel und Systemsoftware die Shader-Kompilierung. Der Launcher prüft das Ergebnis und vermerkt den Abschluss lokal. Warte, bis „Spielen“ verfügbar ist. Nach einer Unterbrechung musst du den Vorgang eventuell wiederholen.</p>

<p><strong>Verzögerungen beim ersten Start.</strong> Auch nach der Vorbereitung muss der Grafiktreiber manche Szenen beim ersten Aufruf eventuell noch verarbeiten, besonders nach einem Update oder dem Leeren des Caches.</p>

#### So funktioniert die Shader-Kompilierung

<p><strong>GPU-Programme.</strong> Bei unterstützten <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP-Programmen übersetzt <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> die Grafikanweisungen in <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. Unter <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows verarbeitet das <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a>-Backend diese Zwischendarstellung. Die integrierten Bildverarbeitungsprogramme und die aus Spieldaten abgeleiteten Shader haben unterschiedliche Ursprünge.</p>

<p><strong>Vorbereitung von Pipelines.</strong> Zum Zeichnen eines Objekts sind Shader und ein passender Renderzustand erforderlich. Zusammen bilden sie eine Grafikpipeline. Der Launcher erstellt bekannte Kombinationen im Voraus. Bei späteren Starts kann der Grafiktreiber frühere Kompilierungsergebnisse wiederverwenden.</p>

<p><strong>Was „Shader bereit“ bedeutet.</strong> Die Prüfung vergleicht die bekannten Module mit den erfolgreich kompilierten Modulen. Bei der gewählten Skalierung übersprungene Varianten werden gesondert berücksichtigt. Geprüft werden der Abschluss der Pipeline-Vorbereitung, mögliche Fehler und der lokale Eintrag in warm.txt. Die Bereitschaft gilt für die geprüfte Konfiguration.</p>

<p><strong>Wann eine erneute Vorbereitung nötig ist.</strong> Der Bereitschaftsnachweis erfasst Angaben zu den ausführbaren Dateien, zur Shader-Liste und zur Renderskalierung. Einige lokale Einträge enthalten Dateipfade, Größen und Änderungszeiten. Treiber können Einträge aus dem Cache entfernen. Bereite die Shader auf dem Ziel-PC vor, statt den Bereitschaftsnachweis zu kopieren. Erscheint eine Versionswarnung, öffne „Grafik“ und wähle <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 oder 2.3.4, auch wenn der Effekt ausgeschaltet ist. Speichere die Änderungen und prüfe erneut, ob die Shader bereit sind.</p>
</details>

<details open><summary><strong>🧰 Build-Werkzeuge, Schriften und Komponentenversionen</strong></summary>

#### Herkunft des Codes und Entwicklungswerkzeuge

<p><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version. <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a>- und <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a>-Skripte koordinieren die Vorbereitung und den Build. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> und <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> aus <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> kompilieren nativen Code. Die <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a>-Shell verwendet <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET 8</a> und <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> stellt die lokale Oberfläche aus <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> und <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a> dar.</p>

<p><strong>Grafik und Medien.</strong> Das Projekt nutzt <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> und <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> greift auf veröffentlichten Shader-Code und Nachschlagetabellen zurück. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> nutzt Informationen aus früheren Bildern. Die aktuelle Version unterstützt FSR 3.1.6 und 2.3.4 ohne Frame Generation. Die Bestandsliste von <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> nennt außerdem die Mediendekodierung mit <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> und <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a>-Koeffizienten aus <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Der tatsächliche Paketinhalt hängt von Plattform und Build ab.</p>

<p><strong>Quellen und Hinweise.</strong> Die Datei <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md"><code>THIRD_PARTY.md</code></a> des Ursprungsprojekts nennt Beiträge aus <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, der Kennungsdatenbank von <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> und unterstützenden Bibliotheken. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL steht unter der <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a>-Lizenz, <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 unter der <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>-Lizenz. Prüfe bei jeder Komponente die geltende Version, die Bedingungen und den Wortlaut der Hinweise.</p>

#### Schriften für Launcher, HUD und Tasten

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> Die Hauptoberfläche verwendet die im Launcher eingebettete variable Schriftart <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. Einige Einblendungen nutzen dieselbe Schriftfamilie. Die Tastenbeschriftungen verwenden einen aus <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest erstellten Zeichensatz. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Systemschriften.</strong> Editionskennungen und einige Zahlenwerte erscheinen in nichtproportionalen Schriften wie <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a>, sofern verfügbar. Als Ersatz dienen <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> und eine serifenlose Standardschrift. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows kann fehlende Zeichen ergänzen. Der Verweis auf eine installierte Schriftfamilie verleiht keine Rechte zur Weitergabe der Schriftdatei.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> und <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. Der Quellbaum enthält <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed mit lateinischen und kyrillischen Zeichen für die native Oberfläche sowie <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit für das Markendesign. Diese Schriften kommen nicht zwangsläufig in jeder Ansicht zum Einsatz. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Beide stehen unter der <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Benutzeroberfläche des Originalspiels.</strong> Für einige HUD-Beispiele liest das Build-Werkzeug die Glyphenkonturen und Vorschubbreiten aus der Spielressource fonts.gfx unter dem internen Namen <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed aus. Diese separate Quelle fällt nicht unter die freien Schriftlizenzen des Launchers. Die Nutzung und Veröffentlichung der Beispiele sind gesondert zu prüfen.</p>

#### Versionen und Lizenzbedingungen der Komponenten

<p><strong>Build-Werkzeuge.</strong> Die <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a>-Toolchain enthält <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> und <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. Die Hinweise zu diesen Entwicklungspaketen sind hier aufgeführt, darunter <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> mit den <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM-Ausnahmen. Zum Ausführen der fertigen Anwendung musst du diese Entwicklungswerkzeuge nicht separat installieren.</p>

<p><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Shell. Die x64-Version verwendet <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> 8.0.34 und das <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. Das SDK verbindet die Shell mit der Benutzeroberfläche. Die installierte <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> wird separat aktualisiert und kann eine andere Versionsnummer haben. Versionen und Lizenztexte findest du in den <a href="Notices.md">Hinweisen zu den Komponenten</a>.</p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Der Hinweis bezieht sich auf das externe Archivprogramm <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip 26.05. Der größte Teil des Codes steht unter der <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>, einzelne Teile unter <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Für Teile des Codes gilt die <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;unRAR-Beschränkung. Sie schränkt insbesondere die Verwendung dieser Teile zur Entwicklung eines kompatiblen <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR-Kompressors ein. Lies bei einer abweichenden Version die Datei License.txt der installierten Version.</p>

<p><strong>Bilder, Kompression und Audio.</strong> Der Quellbaum enthält <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> und <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write zum Lesen und Schreiben von Bildern, wahlweise unter der <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>-Lizenz oder als gemeinfreie Software. Der Hinweis zu <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 enthält die Bedingungen von Jean-loup Gailly und Mark Adler. Für die <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a>-Koeffizienten aus <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream gilt die <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>-Lizenz.</p>
</details>

---

<sub>[↑ Zurück zur Projektreferenz](README.md#projektreferenz) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
