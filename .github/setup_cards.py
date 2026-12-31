"""Build the edition checklist from published metadata, without reading player files."""
import csv
import re
from urllib.parse import urlencode
import os
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
with (root / "docs/Compatibility.csv").open(encoding="utf-8-sig", newline="") as stream:
    rows = list(csv.reader(stream))[1:]

sources = {
    "Folder": "Select the game folder containing `sce_sys` or the parent folder containing `app0`. Include `patch0` only for an update with the same title ID. **0.0.2** · Outer folder names can vary. The launcher finds `sce_sys/param.sfo` in subfolders and checks the region and version. Once the import is confirmed, the game is saved in the library. You no longer need the original copy to play. You can delete the source files or game image outside the installation. Keep a backup for reinstallation. Keep the full installation, including Data for direct launches or recompdata when using RecompLauncher.",
    "PKG": "Select Package to import a supported PKG file. You can select the base and matching update in either order. The launcher installs the base before the update. There is no need to wrap the PKG in a ZIP.",
    "Archive": "The portable build includes 7-Zip for ZIP, 7z and RAR archives. Each archive must contain a single edition, with no more than 50,000 entries and a total uncompressed size of up to 8 GiB. Reserve the unpacked size plus 256 MiB on the temporary drive in addition to library space. **0.0.1** · Extract nested archives separately before importing. Extraction times out after five minutes. **0.0.2** · ZIP, 7z and RAR archives can be nested two levels deep. The entire import is limited to 16 archives, 50,000 entries and 8 GiB of unpacked data.",
}


def report_links(code, version):
    """Offer the same edition context in Markdown and manual workflow summaries."""
    tracker = 'https://github.com/VasyanVC/Reclassified/issues'
    pair = f"{code} {version}"
    query = urlencode({"q": f'is:issue "{code}" "{version}"'})
    edition = urlencode({"q": f'is:issue "{code}" sort:updated-desc'})
    links = [f"Find reports · [This version]({tracker}?{query}) · [All versions]({tracker}?{edition})"]
    for form, prefix, label in [
        ("bug", "Bug", "Report a bug"),
        ("test-report", "Test", "Share a test result"),
    ]:
        params = urlencode({"template": form + ".yml", "title": f"[{prefix}] {pair} — "})
        links.append(f"[{label}]({tracker}/new?{params})")
    return " · ".join(links)


def space_note(source, raw):
    raw = raw.strip()
    if not raw:
        return ""
    if source != "Archive" or not re.fullmatch(r"[1-9][0-9]{0,18}", raw):
        raise ValueError("For Archive, enter the uncompressed size in bytes as a positive integer without separators. Otherwise, leave the size blank.")
    size = int(raw)
    if size > 8 * 1024**3:
        return ("**Archive exceeds 8 GiB unpacked.** More free space cannot raise the import limit. "
                "Check the contents and use a supported game folder or standalone PKG instead.")
    mib = 1024**2
    needed = size + 256 * mib
    return (f"**Temporary drive** · {needed:,} bytes required "
            f"({(needed + mib - 1) // mib:,} MiB rounded up). "
            "This includes the 256 MiB reserve. Allow additional room for the library, even on the same drive. "
            "This estimate checks size only.")


def card(row, source=None, space=""):
    code, version, region, languages, files, package, startup, evidence, group = row
    updated = version == "1.02"
    result = [
        f"## {code} {version}", "",
        f"**{region}** · {languages}", "",
        *([space, ""] if space else []),
        f"**Required game files** · {files}", "",
        ("**Offline practice** requires this matching 1.02 update." if updated else
         "**Normal play** works on 1.00. Offline practice requires the matching 1.02 update."), "",
        f"**Earlier build tests** · {package}. {startup}. " + (
            "The tester reached Operation 1. The test did not cover the full campaign." if evidence == "Operation 1 observed"
            else "Gameplay for this combination remains unconfirmed."
        ), "",
        "1. In the Windows launcher, create or select a local profile and open **Game setup**.",
        f"2. Import your own legally purchased **{code} 1.00** base game. " + (sources[source] if source else "[Choose an import method](#import-methods)."),
        f"3. Add the **{code} 1.02** update. " + (
            "Even if two editions share an executable, use the update that matches your title ID." if group == "Shared update"
            else "Use the US update for this edition."
        ) if updated else "3. For 1.00, import just the base game into a fresh installation. Importing it again in the same library keeps an existing 1.02 update.",
        "4. Use **Download** to install official PS Vita system software from Sony or select an unmodified local PUP. The launcher installs it first. Support for 3.74 or later is planned. This build accepts 3.74 only. In 0.0.2, use \"3.74 folder\" only for system files extracted by a previous installation.",
        f"5. Check that the launcher detected **{code} {version}**. Choose a game language and select **Check and apply**. During initial setup, **Next** also applies changes. If nothing has changed, select **Check**.",
        "6. The launcher automatically selects the prebuilt Windows executable for your title ID and game version. Your game files are still required.",
        "7. Prepare shaders separately if prompted. Check for any remaining steps below **Play**.",
        "",
    ]
    result.extend([report_links(code, version), ""])
    if not source:
        result.extend([f"[Edition details](Editions.md#{code.lower()}) · [Set up system software](Installation.md#4-set-up-system-software) · [Change version](#choose-your-copy) · [Report a setup issue](../SUPPORT.md#setup-reports)", ""])
        result.extend(["<details><summary>Copy a bug report for this version</summary>", "",
                       "```text", incident(row).rstrip(), "```", "", "</details>", ""])
    return "\n".join(result)


def incident(row):
    return "\n".join([
        f"[Bug] {row[0]} {row[1]} — briefly describe the problem", "",
        "Build or approximate date:", "Scene or menu and last action:",
        "Expected result:", "Actual result:", "Frequency or number of attempts:",
        "Windows version, device, and driver (if relevant):", "Earlier working build, if known:", "",
        "You can report a problem after a single occurrence. Never repeat a step that could put your saves at risk.",
        "Omit account names, private paths, profiles, logs, game files and firmware.",
        "Review your notes before copying them into the issue form.", "",
    ])


def kit_files(row, source, space=""):
    import hashlib
    steps = re.sub(r"^\d+\. ", "- [ ] ", card(row, source, space), flags=re.MULTILINE)
    text = (
        "# Reclassified · First launch\n\nWindows x64 · Release 0.0.1 · Source 0.0.2 · Documentation only\n\n"
        f"Import format · {source}\n\n" + steps +
        "\n## Before changing anything\n\n"
        "- [ ] Keep a private backup of each existing profile.\n"
        "- [ ] Check the selected edition and player before starting a session.\n"
        "- [ ] Confirm one save, a HUD preset and trophy progress before retiring the old copy.\n\n"
        "Search Settings.csv for a control. Use Bug-report.txt for private notes. "
        "If a matching issue exists, add a comment there. Links to GitHub require a connection.\n"
    )
    files = {
        "Checklist.md": text.encode("utf-8"),
        "Bug-report.txt": incident(row).encode("utf-8"),
        "Settings.csv": (root / "docs/Settings.csv").read_bytes(),
    }
    manifest = "".join(f"{hashlib.sha256(data).hexdigest()}  {name}\n" for name, data in files.items())
    files["SHA256SUMS.txt"] = manifest.encode("ascii")
    return files


def export_kit(row, source, space):
    folder = root / "setup-kit"
    folder.mkdir(exist_ok=False)
    files = kit_files(row, source, space)
    for name, data in files.items():
        (folder / name).write_bytes(data)
    return (
        "\n### Offline checklist\n\n"
        "After the run succeeds, download the artifact whose name starts with **Reclassified-setup-** from this run. "
        "Check the extracted files against these SHA-256 values before editing.\n\n"
        "```text\n" + files["SHA256SUMS.txt"].decode("ascii") + "```\n"
    )


def coverage_table():
    """Keep the version links and the evidence shown beside them in sync."""
    by_edition = {}
    stages = {"Operation 1 observed": "🎮 Mission", "Launch and return verified": "🚀 Launch", "No launch record": "📦 Package"}
    for code, version, region, _, _, package, startup, evidence, _ in rows:
        if (package != "Package verified" or startup not in ("Launch and return verified", "No launch record")
                or evidence not in ("Operation 1 observed", "No mission record")):
            raise ValueError(f"Review coverage labels for {code} {version}")
        anchor = code.lower() + "-" + version.replace(".", "")
        stage = startup if evidence == "No mission record" else evidence
        by_edition.setdefault((code, region), {})[version] = f"[{stages[stage]}](#{anchor})"
    result = ["| Title ID | Edition | Base 1.00 | Updated 1.02 |", "| --- | --- | --- | --- |"]
    for (code, region), versions in by_edition.items():
        result.append(f"| [{code}](Editions.md#{code.lower()}) | {region} | {versions['1.00']} | {versions['1.02']} |")
    return result


def guide_marks(text):
    """Add local images only to the repository guide. Offline kits stay self-contained."""
    marks = {
        "Reclassified": "reclassified", "Windows": "windows-mini", "PS Vita": "playstationvita",
        "Sony": "sony", "PowerShell": "powershell", "7z": "7zip", "7-Zip": "7zip", "RAR": "winrar",
    }
    regions = {"Russia": "ru", "Poland": "pl", "United States": "us", "US": "us",
               "Europe": "eu", "Japan": "jp"}
    names = "|".join(map(re.escape, [*marks, *regions]))

    def insert(match):
        label = match[1]
        if label is None:
            return match[0]
        if label in regions:
            filename, width, height = "marks/" + regions[label], 21, 14
        elif label == "Reclassified":
            filename, width, height = "marks/reclassified", 15, 15
        else:
            filename = marks[label] if marks[label].endswith("-mini") else "marks/" + marks[label]
            width = height = 18
        return (f'<picture><img src="{filename}.svg" width="{width}" height="{height}" '
                f'align="absmiddle" alt=""/></picture>&nbsp;{match[0]}')

    # Keep copyable report examples and commands unchanged.
    pattern = re.compile(r"<[^>]+>|(?<![\w/])(?:\*\*)?(" + names + r")(?!\w)")
    blocks = text.split("```")
    blocks[::2] = [pattern.sub(insert, part) for part in blocks[::2]]
    return "```".join(blocks)


def language_buttons():
    codes = "ru en de fr es it pl ja".split()
    flags = "ru gb de fr es it pl jp".split()
    names = "Русский English Deutsch Français Español Italiano Polski 日本語".split()
    links = []
    for code, flag, name in zip(codes, flags, names):
        flag_image = (f'<img src="marks/{flag}.svg" width="21" height="14" '
                      'align="absmiddle" alt=""/>')
        ref = "Setup.md" if code == "en" else f"../i18n/{code}/docs/Setup.md"
        square = '✅' if code == 'en' else '⬜'
        label = name.replace("日本語", "日&#8288;本&#8288;語")
        link = f'<a href="{ref}">{flag_image}&nbsp;{square}<br>&nbsp;{label}&nbsp;</a>'
        links.append(f'<td align="center" valign="top" width="77">{link}</td>')
    return ('<table align="center"><thead><tr><th colspan="8" align="center">'
            '🌐 Select a language</th></tr></thead><tbody><tr>'
            + ''.join(links) + '</tr></tbody></table>')


def guide():
    parts = [
        "# First launch by edition", "",
        language_buttons(), "",
        '<p align="center"><sub><a href="../README.md#start-here">Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#first-launch">🎮 First launch</a></sub></p>', "",
        '📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Source and build instructions](../src/BUILD.txt) · [GPL-3.0-only](../LICENSE)',
        '',
        'Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.',
        '',
        # Direct links to the same five topics in the launcher's Information panel.
        '<details>',
        '<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>',
        '',
        'Open Information in the launcher and choose a section, or follow a link below to read the same topic here.',
        '',
        '- 📦 **<a href="guide/en.md#03-setup-and-launch">03 Setup and launch</a>** — <a href="guide/en.md#first-launch-and-personalization">First launch and personalization</a> · <a href="guide/en.md#game-setup-and-version-checks">Game setup and version checks</a> · <a href="guide/en.md#importing-zip-7z-rar-and-pkg">Importing ZIP, 7z, RAR and PKG</a> · <a href="guide/en.md#import-limits-and-temporary-files">Import limits and temporary files</a> · <a href="guide/en.md#launcher-language-game-language-and-region">Launcher language, game language and region</a>',
        '',
        '</details>',
        "",
        "**Windows x64 · 0.0.1 · December 31, 2026** Use your own legally purchased game and unmodified PS Vita system software from Sony. The project targets 3.74 or later. This build accepts 3.74 only. Keep all files on your PC.", "",
        "[📦 Import methods](#import-methods) · [📋 Offline checklist](#build-a-single-checklist) · [🛟 Setup help](../SUPPORT.md#setup-reports)", "",
        "## Choose your copy", "",
        "Normal play works on 1.00. Offline practice requires the matching 1.02 update. Find your title ID and select the link under your game version to open the corresponding checklist. Select the ID for [game languages](Editions.md#find-a-game-language) and file requirements.", "",
        *coverage_table(), "",
        "**Earlier build tests**<br>🚀 **Launch** · The game started and the player returned to the launcher. No mission results were recorded.<br>",
        "🎮 **Mission** · A tester reached gameplay. The developer confirms that players can finish the campaign in all four editions on both 1.00 and 1.02.", "",
        *(["📦 **Package** · Only the package was checked.", ""] if any(row[6] == "No launch record" for row in rows) else []),
        "<sub>[View test records](Compatibility.csv) · [Read the evidence](Editions.md#how-to-read-the-results) · [Share a result](Community.md#share-a-compatibility-result)</sub>",
    ]
    parts.extend(["", "## Import methods", ""])
    for source, note in sources.items():
        parts.append(f"- **{source}** — {note}")
    parts.extend(["", "A Content Manager backup is for recovery. A standalone patch cannot replace the base game. [Review the supported layouts](Installation.md#2-make-a-private-copy).", "",
                  "## Build a single checklist", "",
                  "If you have write access, open [Prepare a setup checklist](https://github.com/VasyanVC/Reclassified/actions/workflows/setup.yml) and select **Run workflow** on the default branch. Choose the title ID, version and import format. You can use the checklists below even if you don’t have access to Actions.", "",
                  "**Archive only** · Optionally enter the [uncompressed size in bytes](Installation.md#archive-space-check). Enter a positive integer with up to 19 digits, no leading zeros, and no separators. For example, enter `3221225472` for 3 GiB. If the size exceeds 8 GiB, the summary and offline checklist show a warning instead of a space estimate. Leave the field blank for Folder and PKG. The value is visible in the run. Never enter paths or upload files.", ""])
    parts.extend(["**Reporting a result?** Search for similar reports first. The links below suggest a title that includes your edition and version. Confirm both in the form and add the symptom or test scene. Keep files and logs private. [How to report](Reports.md).", ""])
    parts.extend(["<details><summary>Download and verify the offline files</summary>", "",
                  "After a successful run, sign in with an account that has access to the repository. Open **Actions → Prepare a setup checklist** and find the run for your title ID, version and import format. Download the ZIP under **Artifacts** before it expires. The artifact name includes all three choices. No playable build is included.", "",
                  "Extract the ZIP. Open **Checklist.md** in a text editor, search **Settings.csv** for a setting and keep **Bug-report.txt** for your own notes. Check the files before editing them. In PowerShell, from the extracted directory, run the following command.", "",
                  "```powershell", "Get-FileHash -Algorithm SHA256 -LiteralPath .\\Checklist.md, .\\Bug-report.txt, .\\Settings.csv", "```", "",
                  "Compare each checksum with the value listed for the same file in the run summary. Ignore differences in capitalization. The local **SHA256SUMS.txt** is a convenience copy. A match confirms only that the file is intact. If the values differ before editing, confirm the run and download again. Never upload game files, firmware, logs or profile archives to this workflow.", "",
                  "</details>", ""])
    parts.extend(card(row) for row in rows)
    parts.extend(["<sub>[↑ Back to editions](#choose-your-copy) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>", ""])
    return guide_marks("\n".join(parts))


def check_offline_guides():
    """Exercise all edition, patch and import choices without touching user data."""
    import hashlib
    for raw, expected in [("1", "257 MiB"), ("3221225472", "3,328 MiB"),
                          ("8589934592", "8,448 MiB"), ("8589934593", "exceeds 8 GiB")]:
        note = space_note("Archive", raw)
        if expected not in note or note.encode() not in kit_files(rows[0], "Archive", note)["Checklist.md"]:
            raise ValueError("Check archive space calculation and offline checklist")
    for source, raw in [("Archive", "-1"), ("Archive", "0"), ("Archive", "1.5"), ("PKG", "10"), ("Folder", "5")]:
        try:
            space_note(source, raw)
        except ValueError:
            continue
        raise ValueError("Unexpected archive size input accepted")
    count = 0
    for row in rows:
        for source in sources:
            files = kit_files(row, source)
            if set(files) != {"Checklist.md", "Bug-report.txt", "Settings.csv", "SHA256SUMS.txt"}:
                raise ValueError("Unexpected offline kit contents")
            manifest = files.pop("SHA256SUMS.txt").decode("ascii").splitlines()
            if sorted(manifest) != sorted(f"{hashlib.sha256(data).hexdigest()}  {name}" for name, data in files.items()):
                raise ValueError("Incorrect offline manifest")
            text = files["Checklist.md"].decode("utf8")
            required = [source, " ".join(row[:2]), row[5], row[6], "legally purchased", "unmodified", "3.74 or later", "3.74 only",
                        "matching 1.02 update", "installs it first", "**Next**", '"3.74 folder"', "previous installation", "0.0.2",
                        "automatically selects the prebuilt Windows executable", "Your game files are still required.", "Prepare shaders separately", "Earlier build tests"]
            if source == "PKG":
                required.append("in either order")
            if source == "Archive":
                required.extend(["portable build includes 7-Zip", "five minutes"])
            if not all(token in text for token in required):
                raise ValueError(f"Check setup requirements for {row[:2]} {source}")
            count += 1
    print(f"Checked {count} offline kits and SHA-256 manifests")


if __name__ == "__main__":
    page = root / "docs/Setup.md"
    if sys.argv[1:] == ["--write"]:
        page.write_text(guide(), encoding="utf-8", newline="\n")
    elif sys.argv[1:] == ["--check"]:
        check_offline_guides()
        if page.read_text(encoding="utf-8") != guide():
            sys.exit("Refresh the checklists with python3 -I .github/setup_cards.py --write")
    elif sys.argv[1:] in ([], ["--pack"]):
        edition = os.environ.get("TITLE_ID")
        version = os.environ.get("GAME_VERSION")
        source = os.environ.get("SOURCE_FORMAT")
        row = next((r for r in rows if r[:2] == [edition, version]), None)
        if not row or source not in sources:
            sys.exit("Choose a supported edition, game version and import format.")
        try:
            space = space_note(source, os.getenv("UNPACKED_BYTES", ""))
        except ValueError as exc:
            sys.exit(str(exc))
        with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as output:
            output.write("**Windows x64 · Release 0.0.1 · Source 0.0.2** No player files were checked or uploaded. Keep your game and firmware private.\n\n" + card(row, source, space))
            if sys.argv[1:] == ["--pack"]:
                output.write(export_kit(row, source, space))
    else:
        sys.exit("Use --write, --check or --pack.")


