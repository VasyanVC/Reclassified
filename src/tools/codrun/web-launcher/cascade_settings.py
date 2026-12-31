"""Native-only adjustments to the approved settings markup."""
def transform(html):
    def replace(before, after):
        nonlocal html
        if html.count(before) != 1:
            raise ValueError(f"Cascade settings reference changed around {before[:70]}")
        html = html.replace(before, after, 1)
    # Keep user labels intact even if they coincide with a dictionary entry.
    # Localize stock names and the accessible prefix before rendering the control.
    replace("function imagePresetName(record) {", """function presetLabel(key) {
  const text=homeText(key);
  return typeof translateLauncher==='function' ? translateLauncher(text) : text;
}

function imagePresetName(record) {""")
    replace("if (!record) return homeText('calibrationOriginal');",
            "if (!record) return presetLabel('calibrationOriginal');")
    replace("if (record.id==='grade-current') return homeText('calibrationCurrent');",
            "if (record.id==='grade-current') return presetLabel('calibrationCurrent');")
    replace("const title=homeText('calibrationPreset');", "const title=presetLabel('calibrationPreset');")
    replace("homeText('calibrationPreset')+' · '+name", "presetLabel('calibrationPreset')+' · '+name")
    replace('data-preset-toggle aria-controls=', 'data-preset-toggle data-preset-name aria-controls=')
    replace('type="button" data-preset-select=', 'type="button" data-preset-name data-preset-select=')
    replace('class="calibration-badge calibration-badge-end" title=',
            'class="calibration-badge calibration-badge-end" data-preset-name title=')
    replace("  const id='grade-'+crypto.randomUUID();",
            "  const slot=cascadeSettings.nextSlot();\n  if (!slot) return;\n  const id='grade-slot-'+slot;")
    replace('class="grade-menu-add" type="button" data-preset-add>',
            '''class="grade-menu-add" type="button" '+(cascadeSettings.nextSlot()?'':'disabled')+' data-preset-add>''')
    replace("  if (!name) return 'calibrationNameRequired';", """  if (!name) return 'calibrationNameRequired';
  if (/\\p{Cc}/u.test(name) || new TextEncoder().encode(name).length>64) return 'calibrationNameLength';""")
    replace("  calibrationNameRequired:['Введи название','Enter a name'],",
            "  calibrationNameLength:['До 64 байт UTF-8, без управляющих символов','Up to 64 UTF-8 bytes, without control characters'],\n  calibrationNameRequired:['Введи название','Enter a name'],")
    replace("\n    +group(homeText('gameLanguage'),[row(homeText('gameLanguage'),button(homeText('chooseGameLanguage'),'game-options'))])", "")
    return html
