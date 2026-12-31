"""Adapt the interactive Cascade HUD and binding editors to the desktop bridge."""
def transform(html):
    def section(start, end):
        nonlocal html
        a = html.index(start)
        b = html.index(end, a + len(start))
        html = html[:a] + html[b:]

    def replace(src, dest):
        nonlocal html
        if html.count(src) != 1:
            raise ValueError(f"Unexpected Cascade controls template near {src[:70]}")
        html = html.replace(src, dest, 1)

    # Translate the two parts independently and refresh the menu even in manual mode.
    replace("function vitaToolbar() {", """function autoInputLabel(source) {
  return translateLauncher(homeLanguage==='en'?'Auto':'Авто')+' ('+
    translateLauncher(homeText(vitaSources[source]))+')';
}
function vitaInputIcon(source) {
  return icon(source==='kbm'?'controls':'game','vita-source-icon');
}
function vitaToolbar() {""")
    replace("  const currentLabel=auto?(homeLanguage==='en'?'Auto':'Авто')+' · '+editorLabel:editorLabel;",
            """  const autoSource=detectedGamepad()?'pad':'kbm';
  const autoLabel=autoInputLabel(autoSource);
  const currentLabel=auto?autoLabel:editorLabel;""")
    replace("  const deviceIcon=source=>icon(source==='kbm'?'controls':'game','vita-source-icon');",
            "  const deviceIcon=source=>vitaInputIcon(source==='auto'?autoSource:source);")
    replace("deviceChoice('auto',homeLanguage==='en'?'Automatic':'Авто',auto)", "deviceChoice('auto',autoLabel,auto)")
    replace("function refreshVitaDevices() {", """function refreshVitaDevices() {
  const option=main.querySelector('[data-vita-input=auto] .vita-device-option-name');
  if(option){
    const source=detectedGamepad()?'pad':'kbm';
    const label=autoInputLabel(source);
    if(option.textContent!==label) {
      option.querySelector('span').textContent=label;
      option.querySelector('svg').outerHTML=vitaInputIcon(source);
    }
  }""")
    replace("+(touchAction?'':vitaGlyphChip(vitaParts[part][2],original,true))",
            "+(touchAction || Number(index)===(bindSource==='kbm'?cascadeKeyboardActions:cascadePadActions).length-1?'':vitaGlyphChip(vitaParts[part][2],original,true))")
    section('  <section class="home-preview-controls" id="hud-review"', '  <section class="home-preview-controls" aria-labelledby="preview-title"')
    section('const hudLayouts=[', 'function hudCategoryControls')
    section('function hudEditor() {', 'function updateHud() {')
    html = html.replace('  syncHudReview(page);', '')
    section('function persistVitaControls(source,controls,part) {', 'function vitaOptionRows(')
    section('function hudDefaults(index) {', 'function hudState(index=')
    section('function hudRead(index) {', 'function hudMarkStyle(')
    section('function setHudValues(values) {', 'function replaceHudEditor(')
    section('function changeHudPreset(save) {', 'const simulatedTasks =')
    replace("hudEditor()+group(homeText('qol'),['kill','posture','equip','weapon'].map(id=>setting(id,undefined,homeText('qol-'+id))))",
            "hudEditor()")
    replace('  vitaCaptureSession=null;\n  cancelAnimationFrame(session.frame);',
            '  if (!cascadeCaptureValue(value,session,controls)) return;\n  vitaCaptureSession=null;\n  cancelAnimationFrame(session.frame);')
    replace("      finishVitaCapture(next);\n      return;",
            "      if (session.finish ? session.finish(next) : (finishVitaCapture(next), vitaCaptureSession!==session)) return;\n"
            "      snapshot.set(pad.index,pressed);\n      session.frame=requestAnimationFrame(()=>pollVitaGamepads(session,snapshot));\n      return;")
    replace("  const custom=source==='custom';","  const custom=source==='custom' && pad.mapping!=='standard';")
    replace("pressed.add('axis:'+index+':'+(value<0?'-':'+'));",
            "pressed.add((custom?'rawaxis:':'axis:')+index+':'+(value<0?'-':'+'));")
    replace("    const axis=/^axis:(\\d+):([+-])$/.exec(value);", "    const axis=/^rawaxis:(\\d+):([+-])$/.exec(value);")
    replace("return axis?['',homeText('vitaCustomAxis')+' '+(Number(axis[1])+1)+axis[2]]:['','—'];",
            "return axis?['',homeText('vitaCustomAxis')+' '+(Number(axis[1])+1)+axis[2]]:vitaAssignedGlyph(value,'pad');")
    replace("const preferred=session.source==='custom'\n    ? devices.filter(pad=>pad.mapping!=='standard'||!vitaControllerFamily(pad))",
            "const preferred=session.source==='custom'\n    ? devices.filter(pad=>pad.mapping!=='standard')")
    replace("  return preferred.length?preferred:devices;", "  return (preferred.length?preferred:devices).slice(0,1);")
    replace("function vitaGlyph(glyph,label) {\n  const key=escapeHtml(glyph);",
            "function vitaGlyph(glyph,label) {\n  if(glyph.startsWith('key:'))return cascadeKeyMarkup(glyph.slice(4));\n  const key=escapeHtml(glyph);")
    replace("if (event.key==='Escape') {\n    event.preventDefault();\n    event.stopPropagation();\n    finishVitaCapture();",
            "if (event.key==='Escape' && session.source!=='kbm') {\n    event.preventDefault();\n    event.stopPropagation();\n    finishVitaCapture();")
    replace("function vitaPadGlyph(value) {", "function vitaPadGlyph(value, layout=vitaPadLayout()) {")
    replace("  if (stored) return stored;\n  const direction=source==='pad'?",
            "  if (stored) return stored;\n"
            "  const paired=cascadeContextBindings[source]?.[index];\n"
            "  if (paired!==undefined) return vitaEffectiveBinding(assignments,source,paired);\n"
            "  const direction=source==='pad'?")
    replace("  const layout=vitaPadLayout();\n  if (layout==='playstation' && psGlyph)", "  if (layout==='playstation' && psGlyph)")
    replace("  const picture=touchAction?", """  if (touchAction==='throwback' && value==='—' && bindSource==='kbm') {
    const fallback=vitaBinding(12)[1];
    if (fallback!=='—') hint=hudCopy(['Кнопка броска, если гранату можно отбросить','Throw button when a grenade can be returned'])+' · '+vitaAssignedGlyph(fallback,bindSource)[1];
  }
  const picture=touchAction?""")
    replace("['dpad',14,15,16,17],['moveGroup',0,2,3,1,10]",
            "['dpad',14,15,16,10],['moveGroup',0,2,3,1]")
    replace("const vitaGroupCopy={", "const vitaGroupCopy={\n  shooting:['Прицеливание и стрельба','Aim and fire'],")
    replace("  const indices=[...vitaTouchBindings[mode].keys()];",
            """  const screenActions=[...vitaTouchBindings[mode]];
  const from=screenActions.findIndex(([,action])=>action.id==='throwback');
  const before=screenActions.findIndex(([,action])=>action.id==='streak');
  screenActions.splice(before,0,...screenActions.splice(from,1));
  const indices=screenActions.map(([index])=>index);""")
    replace("    shape.dataset.active=String(!touchAction && shape.dataset.vitaPart===part);",
            "    shape.dataset.active=String(shape.dataset.vitaPart===part);")
    replace("  const touchAction=Boolean(control?.dataset.vitaTouchAction);\n", "")
    replace("    if (choices[0]) revealSetting(choices[0]);\n    if (choices.length===1) choices[0].click();\n    else choices[0]?.focus();",
            """    const target=control.dataset.vitaPart==='front'?main.querySelector('[data-vita-touch-action]'):choices[0];
    if (target) {
      revealSetting(target);
      if (choices.length===1) target.click();
      else target.focus();
    }""")
    replace("function vitaRail(side) {\n  const groups=vitaRails[vitaDeviceMode()][side].map(([group,...indices])=>{", """function vitaRail() {
  const {left,right}=vitaRails[vitaDeviceMode()];
  const groups=new Map();
  for(const [group,...indices] of [...left,...right]){
    const existing=groups.get(group)??[];
    groups.set(group,[...existing,...indices]);
  }
  groups.set('shooting',[...groups.get('leftTop'),...groups.get('rightTop')]);
  groups.get('shooting').push(vitaDeviceMode()==='kbm'?25:32);
  const order=['shooting','face','dpad','moveGroup','cameraGroup','systemGroup','overlayGroup'];
  const markup=order.filter(group=>groups.has(group)).map(group=>{
    const indices=groups.get(group);""")
    replace('  return \'<div class="vita-rail" data-vita-side="\'+side+\'">\'+groups+\'</div>\';',
            '  return \'<div class="vita-rail" data-vita-side="left">\'+markup+\'</div>\';')
    replace("""  const diagrams='<div class="vita-center">'+vitaView('front')+vitaTouchBindingsPanel()+vitaView('rear')+vitaCameraSettings()+'</div>';""", """
  const diagrams='<div class="vita-center">'+vitaView('front')+vitaView('rear')+vitaCameraSettings()+'</div>';
  const diagnostics=bindSource==='kbm' || typeof gamepadDiagnosticsMarkup!=='function'?'':
    gamepadDiagnosticsMarkup('sticks')+(vitaShowsGyro()?gamepadDiagnosticsMarkup('gyro'):'');
  const special='<div class="vita-rail" data-vita-side="right">'+vitaTouchBindingsPanel()
    +'<div class="vita-device-stack">'+vitaRumbleSettings()+vitaDeviceSettings()+'</div>'+diagnostics+'</div>';""")
    replace("vitaRail('left')+diagrams+vitaRail('right')", """diagrams+'<div class="vita-sides">'+vitaRail()+special+'</div>'""")
    replace("""    +'<div class="vita-device-stack">'+vitaRumbleSettings()+vitaDeviceSettings()+'</div>'
""", "")
    replace("</head>", """<style>
#launcher .vita-page .cascade-keycap {
  display:inline-grid; place-items:center; box-sizing:border-box; min-width:17px; min-height:16px;
  padding:0 4px; border-radius:3px; background:#b8cdda; color:#182128;
  font:700 10px/1 Onest, sans-serif; letter-spacing:.015em; white-space:nowrap;
}
#launcher .vita-page .cascade-keycap.function-key {
  min-width:22px; min-height:19px; font:600 12px/1 Onest,sans-serif;
  letter-spacing:.04em; font-variant-numeric:tabular-nums; font-kerning:none;
}
.vita-page .vita-sides { display:contents; }
.vita-page .vita-center {
  position:sticky; inset-block-start:7px; align-self:start; z-index:1;
}
@container (max-width:640px) {
  #content .vita-page .vita-board { display:flex; flex-direction:column; align-items:stretch; }
  .vita-page .vita-center { align-self:stretch; grid-template-columns:repeat(2,minmax(0,1fr)); }
  .vita-page .vita-center:has(.vita-device-parameters) { position:relative; inset-block-start:auto; }
  .vita-page .vita-sides {
    display:grid; gap:9px; grid-template-columns:repeat(2,minmax(0,1fr)); grid-template-areas:"left right";
  }
}
@media (max-height:570px) {
  .vita-page .vita-center { grid-template-columns:repeat(2,minmax(0,1fr)); }
}
@container (min-width:641px) {
  #content .vita-page .vita-board {
    grid-template-columns:minmax(0,1.05fr) minmax(0,1.55fr) minmax(0,1.1fr);
  }
  .vita-page .vita-touch-list { padding:5px; }
  .vita-page .vita-touch-list .vita-bind[data-vita-touch-action] {
    grid-template-columns:30px minmax(0,1fr) max-content; gap:5px; padding-inline:5px;
  }
  .vita-page .vita-touch-icon { width:30px; }
  .vita-page .vita-touch-icon img { width:25px; }
}
@container (max-width:455px) {
  .vita-page .vita-sides {
    grid-template-columns:minmax(0,1fr); grid-template-areas:"left" "right";
  }
  .vita-page:has(.vita-diagnostics:not([hidden])) :is(.vita-sides,[data-vita-side="right"]) { display:contents; }
  .vita-page:has(.vita-diagnostics:not([hidden])) [data-vita-side="left"] { order:1; }
  .vita-page:has(.vita-diagnostics:not([hidden])) [data-vita-side="right"] > :not(.vita-diagnostics) { order:2; }
}
#launcher[data-home-design="lower"][data-page="hud"] #content[data-settings-panel] {
  /* Reserve header, controls and margins. The preview uses 73% of the
     editor width, with a 960:544 frame and a single filmstrip below. */
  --hud-fit:calc(67px + (100dvh - 228px) * 2.19);
  width:min(clamp(880px,var(--hud-fit),1480px),calc(100% - 2 * var(--profile-edge)));
  align-self:start;
}

.hud-editor .cascade-hud-inspector {display:grid; gap:0; padding:10px 14px; min-width:0}
.cascade-hud-inspector .hud-selection-bar {display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:7px; padding:0 0 7px}
.cascade-hud-inspector .hud-picker {position:relative; min-width:0}
.cascade-hud-inspector .hud-picker[open] {z-index:4}
.cascade-hud-inspector .hud-options {position:absolute;inset-inline:0;top:calc(100% + 3px);background:#242529; max-height:172px;overflow:auto; border:1px solid #ffffff26; border-radius:7px}
@container(max-width:420px) { .cascade-hud-inspector .hud-selection-bar {grid-template-columns:1fr} }
</style></head>""")
    return html
