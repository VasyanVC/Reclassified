/* Translate the Cascade controls to the active title profile. Values in the UI
 * keep their display units. Disk values follow the game's settings schema. */
const cascadeSettings = (() => {
  const number = (key, divisor=1, origin=0) => ({
    key, read: raw => Number(raw)*divisor+origin,
    write: value => String(Number(((value-origin)/divisor).toFixed(5))),
  });
  const flag = key => ({key, read: raw=>raw==='1', write: value=>value?'1':'0'});
  const choice = (id,key,values,invalid) => ({
    key, read: raw=>fields[id][2][values.indexOf(raw)] ?? invalid ?? fields[id][1],
    write: value=>values[fields[id][2].indexOf(value)],
  });
  fields.latency[2]=[-100,100,1];
  const grade = {
    bright:number('codbod_display_brightness',1,100), contrast:number('codbod_display_contrast',1,100),
    gamma:number('codbod_display_gamma',100), saturation:number('codbod_display_saturation'),
    colorTemp:number('codbod_display_temperature'), colorTint:number('codbod_display_tint'),
    shadowLift:number('codbod_display_shadows'), highlightTone:number('codbod_display_highlights'),
  };
  const mappings = {
    scale:choice('scale','render_scale',['1','2','3','4']),
    shadowAtlas:choice('shadowAtlas','codbod_shadow_atlas',['1','2','3']),
    shadowEdge:choice('shadowEdge','shadow_filter',['0','1','2']),
    worldGrid:choice('worldGrid','codbod_world_grid',['1','2','4','5']),
    shadowMask:choice('shadowMask','full_res_world',['0','1']),
    modelLod:choice('modelLod','codbod_model_lod',['1','2','3','4','5']),
    fsrMode:choice('fsrMode','codbod_fsr_mode',['0','1','2','3','4']),
    fsrVersion:choice('fsrVersion','codbod_fsr_version',['3.1.6','2.3.4'],''),
    specular:choice('specular','codbod_specular',['0','0.25','0.5','0.75','1']),
    lampHalo:choice('lampHalo','codbod_halo',['0','0.25','0.5','0.75','1']),
    lightBloom:choice('lightBloom','codbod_bloom',['0','0.25','0.5','0.75','1']),
    textureLod:choice('textureLod','codbod_texture_lod',['1','1.5','2','3','4']),
    antiAlias:choice('antiAlias','codbod_smaa_quality',['0','1','2','3','4']),
    filter:choice('filter','anisotropy',['1','2','4','8','16']), sharp:number('sharpen',100),
    stats:choice('stats','osd',['0','1','2','3','4','5']), monitorSize:number('codbod_osd_size'), monitorX:number('codbod_osd_x'), monitorY:number('codbod_osd_y'),
    fullscreen:flag('fullscreen'), vsync:{key:'vsync',read:v=>v==='on',write:v=>v?'on':'off'},
    fps:choice('fps','codbod_frame_rate',['30','60']),
    fov:number('codbod_fov_degrees'),
    kill:flag('codbod_kill_marker'), posture:flag('codbod_qol_posture'), equip:flag('codbod_qol_equip'),
    weapon:flag('codbod_qol_weapon'), volume:number('volume',100), effectsVolume:number('codbod_audio_effects'),
    musicVolume:number('codbod_audio_music'), voiceVolume:number('codbod_audio_voice'), latency:number('audio_sync_trim_ms'),
    online:flag('online'),
  };
  for (const id of cheats) {
    const suffix=({rank:'account',bestTime:'best_time',resetTrophies:'reset_trophies',resetProgress:'reset_progress',resetMissions:'reset_missions'})[id] ?? id;
    mappings[id]=flag('codbod_cheat_'+suffix);
  }

  const slotFor = record => record?.id?.startsWith('grade-slot-') ? Number(record.id.slice(11)) : 0;
  let previous={};
  function nextSlot(entry=profile()) {
    const occupied=new Set(entry.imagePresets.map(slotFor));
    return [1,2,3,4,5].find(slot=>!occupied.has(slot));
  }
  function stored(entry) {
    const values={};
    for (const [id,codec] of Object.entries(mappings)) values[codec.key]=codec.write(entry.settings[id] ?? fields[id][1]);
    values.online_id=onlineName;
    const records=entry.imagePresets;
    const current=records.find(record=>record.id===entry.settings.grade);
    const active=current?.values ?? imagePresetValues();
    for (const [id,codec] of Object.entries(grade)) values[codec.key]=codec.write(active[id]);
    values.codbod_grade_active=String(current ? slotFor(current) || -1 : 0);
    for (const record of records) {
      const slot=slotFor(record);
      if (!slot) continue;
      values['codbod_grade_name_'+slot]=record.name;
      calibrationIds.forEach((id,index)=>{ values['codbod_grade_'+slot+'_'+index]=grade[id].write(record.values[id]); });
    }
    return values;
  }
  function read(snapshot,entry) {
    const raw=snapshot.settings;
    for (const [id,codec] of Object.entries(mappings)) {
      entry.settings[id]=raw[codec.key] == null ? fields[id][1] : codec.read(raw[codec.key]);
    }
    onlineName=raw.online_id ?? '';
    entry.imagePresets=[];
    const channels=Object.entries(grade);
    const current=Object.fromEntries(channels.map(([id,c])=>[id,raw[c.key]==null?fields[id][1]:c.read(raw[c.key])]));
    for (let slot=1;slot<=5;slot++) {
      const name=raw['codbod_grade_name_'+slot];
      if (!name) continue;
      const parsed={};
      channels.forEach(([id,c],i)=>{
        const value=raw['codbod_grade_'+slot+'_'+i];
        parsed[id]=value==null?fields[id][1]:c.read(value);
      });
      entry.imagePresets.push({id:'grade-slot-'+slot,name,values:parsed});
    }
    const matches=record=>channels.every(([id])=>Math.abs(record.values[id]-current[id])<.00001);
    const savedSlot=Number(raw.codbod_grade_active);
    let active=entry.imagePresets.find(record=>slotFor(record)===savedSlot && matches(record));
    if (!active && channels.some(([id])=>Math.abs(current[id]-fields[id][1])>.00001)) {
      if (savedSlot!==-1) active=entry.imagePresets.find(matches);
      if (!active) {
        active={id:'grade-current',name:'Текущая калибровка',values:current};
        entry.imagePresets.push(active);
      }
    }
    entry.settings.grade=active?.id ?? 'Оригинал';
    previous=stored(entry);
  }
  function patch(entry) {
    if (!entry?.imagePresets) return {};
    const current=stored(entry);
    const result=Object.fromEntries(Object.entries(current).filter(([k,v])=>v!==undefined && v!==previous[k]));
    previous=current;
    return result;
  }

  function accept(patch = {}) {
    for (const [key, value] of Object.entries(patch)) {
      if (key in previous) previous[key] = String(value);
    }
  }

  return {read,patch,nextSlot,accept};
})();
