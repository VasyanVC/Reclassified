"""Check GitHub CSV views against the English guides."""
import csv
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]


def table(name, header):
    path = root / "docs" / name
    with path.open(encoding="utf-8-sig", newline="") as stream:
        rows = list(csv.reader(stream, strict=True))
    if not rows or rows[0] != header.split("|") or len(rows) < 2:
        raise ValueError(f"{name} needs a header and data rows")
    seen = set()
    for line, row in enumerate(rows[1:], 2):
        if len(row) != len(rows[0]) or any(not v.strip() or v.lstrip()[0] in "=+-@" or "\n" in v or "\r" in v for v in row):
            raise ValueError(f"{name} line {line} has an invalid cell")
        key = tuple(v.casefold() for v in row[:2])
        if key in seen:
            raise ValueError(f"{name} line {line} has a duplicate key")
        seen.add(key)
    return rows[1:]


# The two English labels share a name but belong to different regional editions.
LANGUAGE_FLAGS = {
    "Russian": "ru", "Polish": "pl", "German": "de", "French": "fr",
    "Italian": "it", "Spanish": "es", "Japanese": "jp",
}
ENGLISH_FLAGS = {"PCSE00097": "us", "PCSB00213": "gb"}


def language_names(code, cell, prefix=""):
    """Verify every flag before comparing the visible labels with plain CSV data."""
    names = []
    # The homepage uses native names. Edition test tables use CSV labels.
    native = {"Русский": "Russian", "English": "English", "Deutsch": "German",
              "Français": "French", "Español": "Spanish", "Italiano": "Italian",
              "Polski": "Polish", "日本語": "Japanese"}
    if prefix:
        items = cell.split(" · ")
    elif cell.startswith("<kbd>") and cell.endswith("</kbd>"):
        items = cell[5:-6].split("</kbd> <kbd>")
    else:
        raise ValueError(f"Check the language labels for {code}")
    for item in items:
        _, _, visible = item.partition("</picture>&nbsp;")
        label = native[visible] if prefix else visible
        flag = ENGLISH_FLAGS.get(code) if label.split(" (")[0] == "English" else LANGUAGE_FLAGS.get(label)
        icon = (f'<picture><img src="{prefix}marks/{flag}.svg" width="21" height="14" '
                'align="absmiddle" alt=""/></picture>&nbsp;')
        if not flag or item != icon + visible:
            raise ValueError(f"Check the language flag for {code} ({label or 'missing label'})")
        names.append(label)
    return ", ".join(names)


def editions():
    readme = (root / "README.md").read_text(encoding="utf8")
    guide = (root / "docs/Editions.md").read_text(encoding="utf8")
    output = []
    for line in readme.splitlines():
        if not line.startswith("| PCS"):
            continue
        code, languages, links = [x.strip() for x in line.strip("|").split("|")]
        if not re.fullmatch("PCS[BEG][0-9]{5}", code) or links != " · ".join(f"[{v}](docs/Setup.md#{code.lower()}-{v.replace('.', '')})" for v in ("1.00","1.02")):
            raise ValueError("Check README edition status")
        languages = language_names(code, languages, "docs/")
        section = guide.partition("## " + code + "\n")[2].split("\n## ", 1)[0]
        # Only strip the decorative region flags for comparison with the plain CSV.
        section = re.sub(r'<picture><img src="marks/(?:ru|pl|us|eu|jp)\.svg" width="21" height="14" '
                         r'align="absmiddle" alt=""/></picture>&nbsp;', '', section)
        identity = re.search(r"^\*\*(.+?)\*\* · (.+)$", section, re.M)
        if not identity or identity[2] != languages:
            raise ValueError(f"Check edition and languages for {code}")
        region = identity[1]
        for version in ("1.00", "1.02"):
            source = [r for r in section.splitlines() if r.startswith("| " + version + " |")]
            if len(source) != 1:
                raise ValueError(f"Missing or duplicate guide row for {code} {version}")
            _, files, evidence = [x.strip() for x in source[0].strip("|").split("|")]
            if files != code + " base" + (" and " + code + " patch" if version == "1.02" else ""):
                raise ValueError(f"Check file requirements for {code} {version}")
            package, _, rest = evidence.partition(". ")
            startup, _, mission = rest.partition(". ")
            if startup not in ("Launch and return verified", "No launch record"):
                raise ValueError(f"Check launcher evidence for {code} {version}")
            if package != "Package verified":
                raise ValueError(f"Review package status for {code} {version}")
            group = code if version == "1.00" else ("US update" if code == "PCSE00097" else "Shared update")
            output.append([code, version, region, languages, files, package, startup, mission or "No mission record", group])
    if len(output) != 8 or len({r[-1] for r in output}) != 6:
        raise ValueError("Review title IDs and runtime groups")
    return output


CAMPAIGN = "Level|Build|Entry|Frames|FPS|Mean ms|P95 ms|P99 ms|Within budget|GPU 3D %|RSS MiB"


def language_index(games):
    """Compare the language picker with every edition in the compatibility CSV."""
    guide = (root / "docs/Editions.md").read_text(encoding="utf8")
    picker = guide.split("## Find a game language\n", 1)[-1].split("\n### ", 1)[0]
    choices = {}
    for line in picker.splitlines():
        if not line.startswith("| ") or "Setup.md#" not in line:
            continue
        languages, title, versions = (cell.strip() for cell in line.strip("|").split("|"))
        match = re.fullmatch(r"\[(PCS[BEG]\d{5})\]\(#([a-z0-9]+)\)", title)
        if not match or match[1].lower() != match[2] or match[1] in choices:
            raise ValueError("Check the title ID links in the language picker")
        code = match[1]
        links = [f"[{v}](Setup.md#{code.lower()}-{v.replace('.', '')})"
                 for game, v, *_ in games if game == code]
        if versions != " · ".join(links):
            raise ValueError(f"Check setup links for {code} in the language picker")
        choices[code] = sorted(language_names(code, languages).split(", "))
    if choices != {r[0]: sorted(r[3].split(", ")) for r in games}:
        raise ValueError("Language picker differs from Compatibility.csv")


def launch_checks(games):
    """Match the published test matrix to the supported editions and language choices."""
    guide = (root / "docs/Editions.md").read_text(encoding="utf8")
    readme = (root / "README.md").read_text(encoding="utf8")
    section = guide.partition("### Launch checks\n")[2].split("\n## ", 1)[0]
    variants = {"PCSE00097": "English (US)", "PCSB00213": "English (UK)"}
    editions = {}
    for code, version, _, names, _, _, status, *_ in games:
        if status != "Launch and return verified":
            raise ValueError(f"Review the launch coverage claim for {code} {version}")
        languages = [variants.get(code, name) if name == "English" else name for name in names.split(", ")]
        editions.setdefault(code, {})[version] = languages

    seen = set()
    total = selected = 0
    for line in section.splitlines():
        if not line.startswith("| PCS"):
            continue
        cells = [v.strip() for v in line.strip("|").split("|")]
        if len(cells) != 5:
            raise ValueError(f"Expected five cells in launch row {cells[0]}")
        code, names, initial, practice, starts = cells
        if code in seen or code not in editions:
            raise ValueError(f"Unexpected or duplicate launch row for {code}")
        seen.add(code)
        versions = editions[code]
        names = language_names(code, names)
        practice = language_names(code, practice)
        if initial != "Both versions" or set(versions) != {"1.00", "1.02"}:
            raise ValueError(f"Check the initial selection tests for {code}")
        if any(names.split(", ") != languages for languages in versions.values()) or practice not in versions["1.02"]:
            raise ValueError(f"Check selected and practice languages for {code}")
        choices = sum(map(len, versions.values()))
        # One default launch per version and a separate practice run on 1.02.
        expected = choices + len(versions) + 1
        if starts != str(expected):
            raise ValueError(f"Expected {expected} launches for {code}")
        selected += choices
        total += expected
    counts = [int(n) for n in re.findall(r"^- \*\*(\d+)\*\* ", section, re.M)]
    if seen != set(editions) or f"**{total} sessions**" not in section or counts != [selected, len(games), len(editions)]:
        raise ValueError("Check the session totals in the edition guide")
    claim = re.search(r"\[All (\d+) [^\]]+\]\(docs/Editions.md#launch-checks\)", readme)
    if not claim or int(claim[1]) != len(games):
        raise ValueError("Check the launch coverage summary in README.md")
    return total


def campaign():
    rows = table("Campaign.csv", CAMPAIGN)
    levels = "01 01 11 06 15 02 05 13 07 04 16".split()
    if len(rows) != len(levels):
        raise ValueError("Expected one baseline and ten updated entries")
    for i, row in enumerate(rows):
        if row[:4] != ["Mission_" + levels[i], "Updated" if i else "Baseline", str(max(i, 1)), "240"]:
            raise ValueError("Unexpected capture order or sample size")
        fps, mean, p95, p99, count, gpu, rss = map(float, row[4:])
        if not (0 < mean < 130 and 0 < p95 <= p99 <= 130 and abs(fps - 1000 / mean) < .002
                and count.is_integer() and 0 <= count <= 240 and 0 <= gpu <= 100 and 0 < rss < 1e6):
            raise ValueError("Invalid campaign measurements for " + row[0])
    data = rows[1:]
    avg = sum(float(r[5]) for r in data) / len(data)
    hits = sum(int(r[8]) for r in data)
    summary = f"**{1000/avg:.2f} FPS** across 2,400 frames · **{avg:.2f} ms** per frame · **{hits} frames** within the 16.67 ms target."
    svg = ['<svg xmlns="http://www.w3.org/2000/svg" width="680" height="438" viewBox="0 0 680 438" role="img">',
           '<title>Radeon campaign entry times in milliseconds, updated build</title>',
           '<rect width="680" height="438" rx="14" fill="#101419"/>',
           '<g font-family="Arial,sans-serif" font-size="17" fill="#edf1f6">',
           '<text x="20" y="31" font-weight="bold">Frame time · ms</text>',
           '<text x="664" y="31" text-anchor="end" fill="#b9c5d1">Lower is better</text>',
           '<text x="20" y="65">Level</text><text x="590" y="65" text-anchor="end" fill="#ff923e">Mean</text>',
           '<text x="658" y="65" text-anchor="end">P99</text>']
    for tick in (0, 40, 80, 120):
        x = 89 + tick * 3.3
        svg.append(f'<path d="M{x} 78V392" stroke="#39414c"/><text x="{x}" y="65" text-anchor="middle" fill="#b9c5d1">{tick}</text>')
    svg.append('<path d="M144 78V395" stroke="#6ce2bc" stroke-width="2" stroke-dasharray="4 4"/><text x="144" y="421" text-anchor="middle" fill="#6ce2bc">60 FPS · 16.67 ms</text>')
    for i, r in enumerate(data):
        mean, tail = float(r[5]), float(r[7])
        y = 93 + i*32
        a, b = 89+mean*3.3, 89+tail*3.3
        svg.extend([f'<text x="30" y="{y+6}">{r[0][-2:]}</text>',
                    f'<path d="M{a:.2f} {y}H{b:.2f}" stroke="#8895a4" stroke-width="3"/>',
                    f'<circle cx="{a:.2f}" cy="{y}" r="6" fill="#ff923e"/><path d="M{b:.2f} {y-7}v14" stroke="white" stroke-width="4"/>',
                    f'<text x="590" y="{y+6}" text-anchor="end" fill="#ff923e">{mean:.1f}</text>',
                    f'<text x="658" y="{y+6}" text-anchor="end">{tail:.1f}</text>'])
    return summary, "\n".join(svg + ["</g></svg>", ""])



HEADER = "Title ID|Version|Edition|Game languages|Required game files|Package|Launcher test|Gameplay evidence|Runtime group"
if __name__ == "__main__":
    try:
        summary, graphic = campaign()
        if graphic != (root / "docs/Campaign.svg").read_text(encoding="utf8") or summary not in (root / "docs/Performance.md").read_text(encoding="utf8"):
            raise ValueError("Check campaign chart and summary against Campaign.csv")
        print("Checked 11 campaign samples and frame-time chart")
        games = table("Compatibility.csv", HEADER)
        settings = table("Settings.csv", "Section|Search terms|Where to look|What to do")
        if games != editions():
            raise ValueError("Compatibility.csv differs from README.md or docs/Editions.md")
        language_index(games)
        print(f"Reconciled the documented counts for {launch_checks(games)} launches")
        print(f"Checked {len(games)} version pairs and {len(settings)} settings entries")
    except (ValueError, csv.Error, OSError) as exc:
        sys.exit(str(exc))
