const pendingRequests = new Map();
let requestId = 0;
let lastRequest = Promise.resolve();
window.chrome.webview.addEventListener('message', ({data}) => {
  if (data.closeRequested) { nativeAction('close'); return; }
  const pending = pendingRequests.get(data.id);
  if (!pending) return;
  pendingRequests.delete(data.id);
  if (data.ok) pending.resolve(data.result);
  else pending.reject(new Error(data.error));
});

function nativeRequest(action, value) {
  const id = ++requestId;
  const operation = lastRequest.then(() => new Promise((resolve, reject) => {
    pendingRequests.set(id, {resolve,reject});
    window.chrome.webview.postMessage({id,action,value});
  }));
  lastRequest = operation.catch(() => {});
  return operation;
}

function readNativeState(snapshot) {
  if (!snapshot) return false;
  const selectedPreset=state.profiles[state.selected]?.settings;
  nativeSnapshot=snapshot;
  onlineName=snapshot.settings.online_id;
  const types = Object.keys(avatarTypes), tones = Object.keys(avatarTones);
  state.profiles = snapshot.profiles.map(entry => ({
    ...entry, avatarType:types[entry.shape], tone:tones[entry.tone],
    playSeconds:entry.id === snapshot.active ? snapshot.playSeconds : null,
    earnedTrophies:entry.id === snapshot.active ? snapshot.earnedTrophies : [],
    gameStats:entry.id === snapshot.active ? snapshot.gameStats : {},
  }));
  state.selected = state.profiles.findIndex(entry => entry.id === snapshot.active);
  if (state.selected>=0) {
    profile().settings=Object.fromEntries(Object.keys(fields).map(id=>[id,normalizedSetting(id,snapshot.settings[mappedSettings[id]?.key])]));
    Object.assign(profile().settings,{grade:selectedPreset?.grade ?? 'Оригинал',preset:selectedPreset?.preset ?? 'Современный'});
    profile().hud={};
    profile().shaders=shaderReady;
  }
  return state.selected >= 0;
}

async function nativeAction(action, value, success) {
  try {
    await flushSettings();
    if (readNativeState(await nativeRequest(action,value))) {
      if (action==='prepare') profile().shaders=shaderReady=true;
      render();
      if (success) notice(success);
    }
  } catch (error) { notice(error.message); }
}

async function startShell() {
  try {
    if (!readNativeState(await nativeRequest('state'))) throw new Error('Профиль недоступен.');
    render();
  } catch (error) { notice(error.message); }
}
