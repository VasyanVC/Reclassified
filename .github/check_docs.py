from pathlib import Path
from html import unescape
from urllib.parse import unquote
from functools import lru_cache
import re

@lru_cache(maxsize=None)
def resolve(parent, file):
    return (parent / file).resolve()


root=Path(__file__).resolve().parents[1]
# Check image paths on the original Markdown. For semantic checks, only
# remove decorative inline miniatures, preserving every label and status.
def without_marks(text):
    return re.sub(r'<picture><img src="(?:docs/)?(?:marks/[a-z0-9-]+|[a-z0-9-]+-mini)\.svg" '
                  r'width="\d+" height="\d+" align="absmiddle" alt=""/></picture>(?:&nbsp;)?', '', text)

def slug(name):
    name = without_marks(name)
    return re.sub(r'[^\w -]','',name.lower()).replace(' ','-')
docs={p:p.read_text(encoding='utf-8-sig') for p in root.rglob('*.md') if '.git' not in p.parts}
anchors = {page:{slug(title) for title in re.findall(r'^#{1,6} (.+)$', text, re.M)}
           for page, text in docs.items()}
errors=[]
refs=0
for page,text in docs.items():
    lines = text.splitlines()
    for i, line in enumerate(lines):
        if i and re.fullmatch(r'\|[ |:-]+\|', line) and '-' in line:
            header = lines[i - 1].replace(r'\|', '')
            if header.count('|') != line.count('|'):
                errors.append((page.name, f'table header and divider differ at line {i + 1}'))
    for ref in re.findall(r'(?:\]\(|(?:href|src|srcset)=")([^")]+)', text):
        if ref.startswith('https://'):
            continue
        file,_,anchor=unquote(ref).partition('#')
        dest=resolve(page.parent,file) if file else page
        if not dest.is_relative_to(root) or not dest.is_file():
            errors.append((str(page.relative_to(root)),ref))
        elif anchor and dest.suffix=='.txt':
            lines=dest.read_text(encoding="utf-8-sig").splitlines()
            if not re.fullmatch(r'L[1-9][0-9]*',anchor) or int(anchor[1:])>len(lines) or not lines[int(anchor[1:])-1].startswith('=== '):
                errors.append((str(page.relative_to(root)),ref))
        elif anchor and anchor not in anchors.get(dest, set()):
            errors.append((str(page.relative_to(root)),ref))
        refs+=1
for f in ['README.md','docs/ROADMAP.md','SECURITY.md','SUPPORT.md']:
    if root/f not in docs:errors.append(('Missing',f))
# Validate issue destinations without making network requests.
from urllib.parse import urlsplit, parse_qs
tracker = "https://github.com/VasyanVC/Reclassified/issues"
templates = {f.name for f in (root/'.github/ISSUE_TEMPLATE').glob('*.yml') if f.name != 'config.yml'}
seen = set()
for page, content in docs.items():
    for ref in re.findall(r'\]\((https://github\.com/[^ )]+/issues[^ )]*)\)',content):
        if not ref.lower().startswith(tracker.lower()):
            continue
        url = urlsplit(ref)
        args = parse_qs(url.query)
        if ref.startswith(tracker+'/new?') and set(args) in ({'template'}, {'template','title'}) and len(args['template'])==1 and args['template'][0] in templates:
            if 'title' in args:
                prefix = {'bug.yml':'Bug','test-report.yml':'Test'}.get(args['template'][0])
                if not prefix or len(args['title'])!=1 or not re.fullmatch(r'\['+prefix+r'\] PCS[BEG][0-9]{5} 1\.0[02] — ',args['title'][0]):
                    errors.append((str(page.relative_to(root)),ref))
            if page == root/'SUPPORT.md':
                seen.add(args['template'][0])
        elif ref.startswith(tracker+'?') and set(args)=={'q'} and len(args['q'])==1 and 'is:issue' in args['q'][0].split():
            continue
        else:
            errors.append((str(page.relative_to(root)),ref))
if templates != seen:
    errors.append(('Missing form links in SUPPORT.md',sorted(templates-seen)))
# All label-based searches must also work in a fresh repository after label setup.
import ast
label_declaration = next(node for node in ast.parse((root/'.github/labels.py').read_text(encoding="utf8")).body
                         if isinstance(node, ast.Assign) and any(isinstance(t, ast.Name) and t.id == "LABELS" for t in node.targets))
available_labels = set(ast.literal_eval(label_declaration.value))
for page, content in docs.items():
    for query in re.findall(re.escape(tracker) + r'\?([^ )"]+)', content):
        for search in parse_qs(query).get('q', []):
            for label in re.findall(r'(?:^|\s)-?label:([\w-]+)', search):
                if label not in available_labels:
                    errors.append((page.name, 'search label missing from labels.py', label))

# Category pages are hosted by GitHub. Verify the matching local templates.
categories = {f.stem for f in (root/'.github/DISCUSSION_TEMPLATE').glob('*.yml')}
for name in ['docs/Community.md']:
    linked = set(re.findall(r'https://github\.com/VasyanVC/Reclassified/discussions/categories/([a-z0-9-]+)',docs.get(root/name,'')))
    if linked != categories or not linked:
        errors.append((name,'discussion categories differ from templates'))
chooser = (root/'.github/ISSUE_TEMPLATE/config.yml').read_text(encoding='utf8')
targets = re.findall(r'^\s*url: https://github\.com/VasyanVC/Reclassified/blob/HEAD/(\S+)',chooser,re.M)
if not targets or any((root/name.split('#', 1)[0]).resolve() not in docs for name in targets):
    errors.append(('Issue chooser','missing help page'))
# Keep the minimum distinct from the version accepted by the current launcher.
for name in ("README.md", "SUPPORT.md", "docs/Editions.md", "docs/Installation.md",
             "docs/Setup.md", "docs/Settings.csv", "docs/Rights.md", "docs/Feedback.md",
             "docs/TECHNOLOGY.md", ".github/ISSUE_TEMPLATE/setup.yml"):
    text = (root/name).read_text(encoding="utf8").lower().replace("*", "")
    if not all(term in text for term in ("3.74 or later", "3.74 only", "unmodified")):
        errors.append((name, "check firmware target, accepted version and originality"))
for name in ("README.md", "SUPPORT.md", "docs/Installation.md", "docs/Editions.md", "docs/Setup.md"):
    if "legally purchased" not in docs[root/name]:
        errors.append((name, "check original game requirement"))
for form in (root/".github").glob("*TEMPLATE/*.yml"):
    for file, target in re.findall(r'/Reclassified/blob/(?:main|HEAD)/([-\w./]+\.md)#([-\w]+)',form.read_text(encoding="utf8")):
        headings = re.findall(r"^#{1,6} (.+)$", docs.get(root/file, ""), re.M)
        if target not in {slug(title) for title in headings}:
            errors.append((form.name, "missing guide section " + target))

# Every numbered task must appear in exactly one matching status row.
roadmap = without_marks(docs[root/'docs/ROADMAP.md'])
summary = roadmap.partition('## Current build')[0]
tasks = re.findall(r'^### (\d+ .+)\n\n\*\*(.+?)\*\* · ', roadmap, re.M)
listed = []
for line in summary.splitlines():
    if line.startswith('| ') and '**' in line:
        status = line.split('**')[1]
        listed.extend((anchor, status) for anchor in re.findall(r'\]\(#([^)]+)\)', line))
if not tasks or sorted(listed) != sorted((slug(title), status) for title, status in tasks):
    errors.append(('docs/ROADMAP.md', 'task links or statuses differ from summary'))

# Cross-check the visible platform table, installation guide, and roadmap.
platforms = {
    'Windows x64': ('0.0.1', '0.0.1', None),
    'Linux x86-64': ('Planned', 'Planned', '7'),
    'Android': ('Planned', 'Planned alongside Linux and mods', '11'),
    'macOS': ('Planned', 'Planned with Vita Sync', '8'),
    'Nintendo Switch': ('Planned', 'after the macOS port', '9'),
    'Wii U': ('Tentative', 'Tentative', 'possible-wii-u-port'),
}
def platform_rows(name, section):
    block = without_marks(docs[root/name]).partition('## ' + section + '\n')[2].split('\n## ', 1)[0]
    rows = {}
    for line in block.replace('‑', '-').splitlines():
        if not line.startswith('| '):
            continue
        cells = [part.strip() for part in line.strip('|').split('|')]
        match = re.search(r'\*\*([^*]+)\*\*', cells[0])
        if match:
            platform = match[1].split(' · ')[0]
            if platform in platforms:
                if platform in rows:
                    errors.append((name, 'duplicate platform', platform))
                rows[platform] = cells[1:]
    return rows

overview = platform_rows('README.md', 'Compatibility')
guide = platform_rows('docs/Installation.md', 'Platforms')
if list(overview) != list(platforms) or list(guide) != list(platforms):
    errors.append(('Platform order', 'check the compatibility and installation tables'))
planned_ids = [task for status, _, task in platforms.values() if status == 'Planned']
if [title.split()[0] for title, status in tasks if status == 'Planned'] != planned_ids:
    errors.append(('Platform order', 'check the order of the roadmap tasks'))
diagram = roadmap.partition('## Platform sequence')[2].partition('```mermaid')[2].partition('```')[0]
edges = re.findall(r'^    (\w+)(?:\[.*?\])? (-->|-\.->) (\w+)', diagram, re.M)
if edges != [('W', '-->', 'P'), ('P', '-->', 'M'), ('M', '-->', 'S'),
             ('S', '-.->', 'U'), ('W', '-.->', 'MP')]:
    errors.append(('Platform order', 'check the roadmap diagram and tentative branch'))
for platform, (status, phrase, task) in platforms.items():
    row = overview.get(platform, [])
    if len(row) != 2 or row[0] != status or phrase not in ' '.join(guide.get(platform, [])):
        errors.append(('Platform status', platform))
    if task:
        anchor = next((slug(t) for t, s in tasks if t.split()[0] == task and s == status), task)
        if 'docs/ROADMAP.md#' + anchor + ')' not in ' '.join(row):
            errors.append(('Platform roadmap link', platform))
if '**Tentative** · Wii U' not in roadmap.partition('## Possible Wii U port')[2].split('\n## ', 1)[0]:
    errors.append(('Roadmap', 'review tentative Wii U status'))

# Keep the current build, planned work and possible launch windows distinct.
for page, terms in {
    'README.md': ['alongside Linux and mods', 'Vita Sync', 'Multiplayer is planned for 2027.'],
    'docs/Installation.md': ['alongside Android and mods', 'integration', 'Vita Sync', 'Native Sync'],
    'docs/Profiles.md': ['new campaign modes', 'improved cutscenes', 'alongside the Linux and Android ports'],
    'docs/ROADMAP.md': ['Linux x86-64 + Android + mods', 'Apple Silicon + Vita Sync',
                        'At every stage', 'improving stability', 'launcher and its interface',
                        'Launch is planned for 2027.'],
    'SUPPORT.md': ['Launch is planned for 2027.'],
}.items():
    content = without_marks(docs[root / page])
    for term in terms:
        if term not in content:
            errors.append((page, 'review roadmap wording', term))
for path, text in docs.items():
    plain = re.sub(r'\[([^\]]+)\]\([^)]+\)', r'\1', without_marks(text))
    if re.search(r'Android (?:is )?(?:planned )?after (?:the )?Linux|Linux(?: first)?, followed by Android', plain, re.I):
        errors.append((path.name, 'Linux and Android share a phase'))
    if re.search(r'multiplayer[^\n]{0,180}(?:macOS phase|two development phases)', plain, re.I):
        errors.append((path.name, 'remove the obsolete phase-based multiplayer plan'))
    if path.name == 'ROADMAP.md' and (re.search(r'(?m)^ +[PM] -\.-> MP', text) or
                                      not re.search(r'(?m)^ +W -\.-> MP.*2027', text)):
        errors.append((path.name, 'check the separate multiplayer milestone'))

# Keep the guide index reachable in both directions, including generated checklists.
index = root / 'docs/README.md'
def linked_pages(page):
    return {resolve(page.parent, unquote(ref))
            for ref in re.findall(r'(?:\]\(|href=")([^)"#]+)', docs.get(page, ''))
            if not ref.startswith('https://')}

indexed = linked_pages(index)
for page in docs:
    if page == index or page.parent not in (root, index.parent):
        continue
    if page not in indexed or index not in linked_pages(page):
        errors.append((str(page.relative_to(root)), 'missing link to or from the guide index'))

# Cross-check the in-app topic index against the live Markdown headings.
# The guide uses the launcher's English titles even where a page has a shorter heading.
guide = without_marks(docs[root / 'docs/Information.md'])
sections = {
    'Overview and first steps': 4,
    'Compatibility and performance': 6,
    'Setup and launch': 15,
    'PC game settings': 10,
    'In-game overlay and settings': 6,
    'Profile and progress': 9,
    'My work on the project': 1,
    'Technology and data': 14,
    'Rights and terms': 23,
    'License texts and notices': 0,  # Linked separately via Notices.md.
}
aliases = {
    'How the PC version differs from the PS Vita original': 'What changed since PlayStation Vita',
    'Troubleshooting and reporting bugs': 'When results differ',
    'My work on the project': 'Project background',
}
blocks = re.split(r'^## (.+)$', guide, flags=re.M)
if blocks[1::2] != ['Sections', *sections]:
    errors.append(('Information.md', 'check the launcher sections and their order'))
destinations = set()
for section, body in zip(blocks[1::2], blocks[2::2]):
    links = re.findall(r'^\| \[([^\]]+)\]\(([^)#]+)#([^)]+)\) \|', body, re.M)
    if len(links) != sections.get(section, 0):
        errors.append(('Information.md', section, 'check topic count'))
    for title, path, anchor in links:
        if anchor != slug(aliases.get(title, title)) or (path, anchor) in destinations:
            errors.append(('Information.md', title, 'duplicate or mismatched topic destination'))
        destinations.add((path, anchor))

# Line links in the illustrated guide must reach the right plain-text chapters.
reader = (root / 'docs/Information.txt').read_text(encoding='utf8')
chapters = [(n, line[4:-4]) for n, line in enumerate(reader.splitlines(), 1)
            if line.startswith('=== ') and line.endswith(' ===')]
if [title for _, title in chapters] != [*sections, 'Reference links']:
    errors.append(('Information.txt', 'review the order of the sections'))
for section, body, (number, _) in zip(blocks[3::2], blocks[4::2], chapters):
    if re.findall(r'\(Information\.txt#L(\d+)\)', body) != [str(number)]:
        errors.append(('Information.md', section, 'incorrect plain-text chapter link'))
topics = re.findall(r'^\| \[([^\]]+)\]\([^)]+#[-\w]+\) \|', guide, re.M)
headings = re.findall(r'^\d{2}  (.+)$', reader.partition('=== License texts and notices ===')[0], re.M)
if [' '.join(t.split()) for t in topics] != headings:
    errors.append(('Information.txt', 'check the topic order against Information.md'))
plain_reader = ' '.join(reader.split())
for phrase in ['Linux x86‑64 and Android ports', 'We plan to integrate Vita Sync while developing the macOS port.',
               'new campaign modes and improved cutscenes', 'Launch is planned for 2027.',
               'Multiplayer is currently unavailable', 'A Wii U port is a possibility']:
    if phrase not in plain_reader:
        errors.append(('Information.txt', 'review the plan', phrase))
if 'app/PCSB00232' not in plain_reader or 'patch/PCSB00232' not in plain_reader:
    errors.append(('Information.txt', 'check the folder import example'))

# The guide index links each chapter to all eight translations.
languages = ('ru', 'en', 'de', 'fr', 'es', 'it', 'pl', 'ja')
guides = root / 'docs/guide'
# Each page opens its own translations. A normal article link must stay in the
# chosen language, even when it targets a section rather than a whole file.
import csv

# An inline command or path must be safe to copy verbatim.
def literals(content):
    body = re.sub(r'^```[^\n]*\n.*?^```$', '', content, flags=re.M | re.S)
    return set(re.findall(r'`([^`\n]+)`', body))

def localized(code, name):
    return root / name if code == 'en' else root / 'i18n' / code / name

flags = "ru gb de fr es it pl jp".split()
names = "Русский English Deutsch Français Español Italiano Polski 日本語".split()

def language_rows(content):
    return [line for line in content.splitlines()
            if '🌐' in line and 'width="21" height="14"' in line and 'marks/ru.svg' in line]

captions = {
    "ru": "Выберите язык",
    "en": "Select a language",
    "de": "Sprache auswählen",
    "fr": "Choisir une langue",
    "es": "Selecciona un idioma",
    "it": "Seleziona una lingua",
    "pl": "Wybierz język",
    "ja": "言語を選択",
}


def switches(row, code):
    title = f'🌐 {captions[code]}'
    start = '<table align="center"><thead><tr><th colspan="8" align="center">'
    start += title + '</th></tr></thead><tbody><tr>'
    end = '</tr></tbody></table>'
    if not row.startswith(start) or not row.endswith(end):
        return []
    items = re.findall(r'<td align="center" valign="top" width="77">(.*?)</td>', row[len(start):-len(end)])
    if len(items) != len(languages):
        return []
    refs = []
    for item, lang, name, flag in zip(items, languages, names, flags):
        current = code == lang
        match = re.fullmatch(
            r'<a href="([^"]+)"><img src="(?:\.\./|docs/)*marks/' + flag +
            r'\.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;' +
            ('✅' if current else '⬜') + '<br>&nbsp;' + name.replace('日本語', '日&#8288;本&#8288;語') + '&nbsp;</a>', item)
        if not match:
            return []
        refs.append(match[1])
    return refs

def check_controls(page, content, code):
    rows = language_rows(content)
    if len(rows) != 1 or content.splitlines()[2:3] != rows or not switches(rows[0], code):
        errors.append((page.name, code, 'expected one framed language selector and green check below the title'))
    return rows

articles = [p.relative_to(root) for p in docs if p.parent in (root, root / 'docs')]
for article in articles:
    original = docs[root / article]
    for code in languages:
        page = localized(code, article)
        text = docs.get(page, '')
        expected = [localized(lang, article) for lang in languages]
        rows = check_controls(page, text, code)
        links = switches(rows[0], code) if rows else []
        if [resolve(page.parent, unquote(ref)) for ref in links] != expected:
            errors.append((code, str(article), 'wrong language control'))
        if re.findall(r'^#{1,6} ', original, re.M) != re.findall(r'^#{1,6} ', text, re.M):
            errors.append((code, str(article), 'heading structure changed'))
        if [row.count('|') for row in text.splitlines() if row.startswith('|')] != [
                row.count('|') for row in original.splitlines() if row.startswith('|')]:
            errors.append((code, str(article), 'table structure changed'))
        for target in linked_pages(page) - set(expected):
            if target.suffix != '.md':
                continue
            if target.parent == guides:
                if target.stem != code:
                    errors.append((code, str(article), 'wrong Information language'))
            elif target not in {localized(code, name) for name in articles} and target in docs and '.github' not in target.parts:
                errors.append((code, str(article), 'unexpected language change', str(target)))
        if code != 'en':
            if any('<img ' in token or '<picture>' in token for token in literals(text)):
                errors.append((code, str(article), 'markup inside inline code'))
            for token in literals(original) - literals(text):
                if re.search(r'[a-zA-Z]', token):
                    errors.append((code, str(article), 'check literal', token))
            original_links = sorted(re.findall(r'(?:\]\(|href=")(https://[^")]+)', original))
            localized_links = sorted(re.findall(r'(?:\]\(|href=")(https://[^")]+)', text))
            if not set(original_links) <= set(localized_links):
                errors.append((code, str(article), 'different external links'))
            if text.count('2027') != original.count('2027'):
                errors.append((code, str(article), 'review the multiplayer plan'))
            for pattern in [r'PCS[BGE]\d{5}', r'(?<![\d.])(?:1\.00|1\.02|3\.74)(?!\d)']:
                if not set(re.findall(pattern, original)) <= set(re.findall(pattern, text)):
                    errors.append((code, str(article), 'check editions and versions'))
            if text == original:
                errors.append((code, str(article), 'untranslated copy'))

def table(code, filename):
    with localized(code, 'docs/' + filename).open(encoding='utf-8-sig', newline='') as stream:
        return list(csv.reader(stream))

for code in languages:
    for filename in ['Settings.csv', 'Campaign.csv', 'Compatibility.csv']:
        original = table('en', filename)
        translated = table(code, filename)
        if list(map(len, original)) != list(map(len, translated)):
            errors.append((code, filename, 'incomplete data table'))
            continue
        for n, (a, b) in enumerate(zip(original[1:], translated[1:]), 2):
            if filename == 'Campaign.csv' and a[:1] + a[2:] != b[:1] + b[2:]:
                errors.append((code, filename, n, 'different measurements'))
            if filename == 'Compatibility.csv' and a[:2] != b[:2]:
                errors.append((code, filename, n, 'different title or version'))
    txt = localized(code, 'docs/Information.txt').read_text(encoding='utf8')
    # Check the player workflow separately from registering a local developer build.
    player_pages = [localized(code, name) for name in (
        'README.md', 'CHANGELOG.md', 'CONTRIBUTING.md', 'SUPPORT.md', 'docs/README.md',
        'docs/Information.md', 'docs/Installation.md', 'docs/ROADMAP.md', 'docs/TECHNOLOGY.md')]
    player_pages.append(guides / (code + '.md'))
    for page in player_pages + [localized(code, 'docs/Information.txt')]:
        body = docs[page] if page in docs else txt
        # Skip Easy Setup alone does not describe the import path.
        required = ('0.0.2', 'Skip Easy Setup', 'Reclassified.exe', 'Play', '1.02', '3.74',
                    'PUP', 'Data', 'recompdata')
        if ('Easy Setup' not in body.replace('Skip Easy Setup', '') or
                not all(token in body for token in required)):
            errors.append((code, page.name, 'check setup, optional inputs and data locations'))
        development = page == localized(code, 'CONTRIBUTING.md')
        if ('Add a build' in body) != development or ('Developer tools' in body) != development:
            errors.append((code, page.name, 'reserve local build registration for contributors'))
    # Keep the homepage price snapshot and the project guide in sync.
    def tier_rows(article):
        table = docs[localized(code, article)]
        grids = [t for t in re.findall(r'<table[^>]*>.*?</table>', table, re.S) if 'RUB</th>' in t]
        if len(grids) != 1 or grids[0].count('<th align="center"') != 4:
            errors.append((code, article, 'center all four subscription headers'))
            return []
        return re.findall(
            r'<tr><td align="center"><strong>([^<]+)</strong></td><td align="center">([\d  ]+)</td>'
            r'<td align="center">(\d+[.,]\d{2})</td><td align="center">(\d+[.,]\d{2})</td></tr>',
            grids[0],
        )

    for article in ('README.md', 'docs/Projects.md'):
        section = docs[localized(code, article)]
        prefix = 'docs/' if article == 'README.md' else ''
        card = (
            '<a href="https://boosty.to/vasyanvc"><picture>'
            f'<source media="(max-width: 700px)" srcset="{prefix}support-card-mobile.svg">'
            f'<img src="{prefix}support-card.svg" width="100%"'
        )
        if section.count(card) != 1:
            errors.append((code, article, 'check linked Boosty QR banner'))
    # The QR code is shared. Only the single payment action should bypass the profile.
    creator = 'https://boosty.to/vasyanvc'
    donation = creator + '/donate'
    menus = [line for line in docs[localized(code, 'README.md')].splitlines()
             if line.startswith('<p align="center"><sub>') and 'href="#' in line]
    if len(menus) != 1 or len(set(re.findall(r'href="#([^"]+)"', menus[0]))) != 7:
        errors.append((code, 'keep one menu with seven distinct section links on the home page'))
    choices = re.findall(r'<th width="337" align="center"><a href="([^"]+)"', docs[localized(code, 'README.md')])
    if choices != [creator, donation]:
        errors.append((code, 'check monthly subscription and one-time donation destinations'))
    for article in ('README.md', 'CONTRIBUTING.md', 'SECURITY.md', 'SUPPORT.md',
                    'docs/Installation.md', 'docs/Projects.md', 'docs/TECHNOLOGY.md', 'docs/Information.md'):
        section = docs[localized(code, article)]
        urls = re.findall(r'(?:href="|\()(https://boosty\.to/[^")]+)', section)
        if set(urls) != {creator, donation}:
            errors.append((code, article, 'check both Boosty destinations'))
    guide = docs[guides / (code + '.md')]
    if guide.count(f'href="{donation}"') < 4 or txt.count(donation) < 4:
        errors.append((code, 'check one-time donations in both editions of Information'))
    rates = tier_rows('README.md')
    if len(rates) != 5 or rates != tier_rows('docs/Projects.md'):
        errors.append((code, 'check all five monthly tiers in RUB, USD and EUR'))
    else:
        for tier, rub, usd, eur in rates:
            row = f'{tier} — {rub} ₽ · {usd} USD · {eur} EUR'
            if row not in txt:
                errors.append((code, tier, 'check prices against launcher text'))

    if len(re.findall(r'^=== ', txt, re.M)) != 11:
        errors.append((code, 'Information.txt', 'expected ten chapters and a reference index'))
    help_page = guides / (code + '.md')
    if not {localized(code, name) for name in ('README.md', 'docs/README.md', 'docs/ROADMAP.md')} <= linked_pages(help_page):
        errors.append((code, 'Information', 'wrong return path'))
print('Checked', len(articles), 'articles in', len(languages), 'languages')

for code in languages:
    page = guides / (code + '.md')
    text = docs.get(page, '')
    controls = check_controls(page, text, code)
    if not controls or switches(controls[0], code) != [lang + '.md' for lang in languages]:
        errors.append((page.name, 'wrong guide language destination'))
    groups = re.split(r'^## (.+)$', text, flags=re.M)
    counts = [len(re.findall(r'^### ', block, re.M)) for block in groups[4::2]]
    if counts != list(sections.values()):
        errors.append((page.name, 'check chapter and topic counts'))
    if len(re.findall(r'\(\.\./NOTICES\.txt#L\d+\)', text)) != 25:
        errors.append((page.name, 'check original notices'))
    # Chapter-specific links live in one compact index near the top of each guide.
    chapter_refs = re.findall(r'\[([A-Z]{2})\]\(([a-z]+\.md#[^)]+)\)', groups[0])
    expected_refs = []
    for i in range(1, 11):
        for lang in languages:
            titles = re.findall(r'^## (.+)$', docs.get(guides / (lang + '.md'), ''), re.M)
            if i < len(titles):
                expected_refs.append((lang.upper(), lang + '.md#' + slug(titles[i])))
    if len(chapter_refs) != 80 or chapter_refs != expected_refs:
        errors.append((page.name, 'check all ten chapters in all eight languages'))
    if len(re.findall(r'(?<!\d)2027(?!\d)', text)) < 3 or 'app/PCSB00232' not in text or 'patch/PCSB00232' not in text:
        errors.append((page.name, 'review the multiplayer plan and game folder examples'))
    if code == 'en':
        for paragraph in re.findall(r'^<p>(.*?)</p>$', text, re.M):
            if paragraph.startswith('<strong>'):  # Search hints and shortcut menus
                continue
            paragraph = re.sub(r'<picture>.*?</picture>&nbsp;', '', paragraph)
            paragraph = re.sub(r'&nbsp;<img [^>]+/>', '', paragraph)
            plain = ' '.join(unescape(re.sub(r'<[^>]+>', '', paragraph)).split())
            if plain and plain not in plain_reader:
                errors.append((page.name, 'different wording in Information.txt', plain[:64]))

def guide_profile(text):
    # Compare references and facts by topic, even when the words around them change.
    groups = re.split(r'^### .+$', text, flags=re.M)
    facts = r'PCS[BGE][0-9]{5}|(?<![\d.])(?:1\.00|1\.02|3\.74)(?!\d)|Vita Sync|Native Sync|Wii U|Android|macOS'
    return (
        set(re.findall(r'href="(https://[^"]+)"', text)),
        [(block.count('<p>'), block.count('href="#'), sorted(re.findall(facts, block)))
         for block in groups],
    )

english = guide_profile(docs[guides / 'en.md'])
for code in languages:
    text = docs.get(guides / (code + '.md'), '')
    # Every Information topic should be reachable from at least one related topic.
    topics = {slug(t) for t in re.findall(r'^### (.+)$', text, re.M)}
    related = [s for s in text.splitlines() if s.startswith('<sub>') and 'href="#' in s]
    destinations = {target for s in related for target in re.findall(r'href="#([^"]+)"', s)}
    if destinations != topics or len(related) != len(topics):
        errors.append((code, 'review Information navigation and unreachable articles'))
    if guide_profile(text) != english:
        errors.append((code, 'compare topic paragraphs, links, builds and platform plans with English'))

notice_text = (root / 'docs/NOTICES.txt').read_text(encoding='utf8').splitlines()
headers = [str(n) for n, line in enumerate(notice_text, 1) if line.startswith('=== ')]
linked = re.findall(r'\(NOTICES\.txt#L([0-9]+)\)', docs[root / 'docs/Notices.md'])
if len(headers) != 25 or linked != headers:
    errors.append(('Notices.md', 'check component order and original text links'))
if '](Notices.md)' not in blocks[-1] or '](NOTICES.txt)' not in blocks[-1]:
    errors.append(('Information.md', 'missing notice index or original texts'))

# Every guide must remain reachable through ordinary repository links.
seen_pages = set()
pending = [root/'README.md']
while pending:
    page = pending.pop()
    if page in seen_pages:
        continue
    seen_pages.add(page)
    for target in linked_pages(page):
        if target in docs and target not in seen_pages:
            pending.append(target)
for page in set(docs)-seen_pages:
    errors.append((page.name,'unreachable from README'))
if errors:raise SystemExit(str(errors))
print('Checked',refs,'local references in',len(docs),'Markdown files')
