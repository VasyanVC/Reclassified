#ifndef CODBOD_WEB_SETTINGS_H
#define CODBOD_WEB_SETTINGS_H

#include "cascade_bindings.h"

namespace codbod_web {

struct Option { const char *key, *fallback, *choices; double low, high; };
static constexpr Option options[] = {
    {"render_scale","1","1|2|3|4",0,0}, {"fullscreen","0","0|1",0,0},
    {"vsync","off","off|on",0,0}, {"aspect","fit","fit|fill|stretch",0,0},
    {"codbod_smaa_quality","1","0|1|2|3|4",0,0},
    {"codbod_world_grid","1","1|2|4|5",0,0},
    {"codbod_model_lod","5","1|2|3|4|5",0,0},
    {"codbod_fsr_mode","0","0|1|2|3|4",0,0},
    {"codbod_fsr_version","3.1.6","3.1.6|2.3.4",0,0},
    {"codbod_specular","1","0|0.25|0.5|0.75|1",0,0},
    {"codbod_halo","1","0|0.25|0.5|0.75|1",0,0},
    {"codbod_bloom","0","0|0.25|0.5|0.75|1",0,0},
    {"codbod_shadow_atlas","1","1|2|3",0,0},
    {"codbod_texture_lod","1","1|1.5|2|3|4",0,0},
    {"codbod_prompt_size","85",nullptr,60,100},
    {"codbod_prompt_alpha","95",nullptr,50,100},
    {"codbod_skip_size","85",nullptr,60,100},
    {"anisotropy","16","1|2|4|8|16",0,0},
    {"sharpen","0.35",nullptr,0,1}, {"full_res_world","1","0|1",0,0},
    {"shadow_filter","1","0|1|2",0,0}, {"osd","0","0|1|2|3|4|5",0,0},
    {"codbod_display_brightness","0",nullptr,-50,50}, {"codbod_display_contrast","0",nullptr,-35,35},
    {"codbod_display_gamma","1",nullptr,.65,1.6}, {"codbod_frame_rate","60","30|60",0,0},
    {CODBOD_FOV_KEY,"67.21",nullptr,40,120}, {"codbod_edition","PCSB00232","PCSB00232|PCSE00097|PCSB00213|PCSG00135",0,0}, {"game_language","auto","auto|russian|polish|english|english_us|english_gb|german|french|italian|spanish|japanese",0,0},
    {"input_mode","kbm","kbm|pad|auto",0,0}, {"codbod_menu_cursor","1","0|1",0,0},
    {"mouse_look","1","0|1",0,0}, {"mouse_sens","1",nullptr,.1,5}, {"mouse_invert","0","0|1",0,0},
    {"raw_look","1","0|1",0,0}, {"shoulder_buttons","triggers","triggers|bumpers",0,0},
    {"touch_cursor_speed","1",nullptr,.25,3}, {"gyro","1","0|1",0,0},
    {"gyro_pose","upright","upright|flat",0,0}, {"gyro_sens","1",nullptr,.25,3},
    {"codbod_gamepad_rumble","1","0|1",0,0}, {"codbod_gamepad_rumble_strength","85",nullptr,0,100},
    {"stick_deadzone","0",nullptr,0,.5},
    {"codbod_gamepad_look_x","1",nullptr,.25,3}, {"codbod_gamepad_look_y","1",nullptr,.25,3},
    {CODBOD_HUD_SLOT_LINES_KEY,"0","0|1",0,0},
    {CODBOD_KILL_MARKER_KEY,"1","0|1",0,0}, {CODBOD_QOL_POSTURE_KEY,"1","0|1",0,0},
    {CODBOD_QOL_EQUIP_KEY,"1","0|1",0,0}, {CODBOD_QOL_WEAPON_KEY,"1","0|1",0,0},
    {"volume","1",nullptr,0,1}, {"audio_sync_trim_ms","0",nullptr,-100,100},
    {"codbod_audio_effects","100",nullptr,0,100}, {"codbod_audio_music","100",nullptr,0,100},
    {"codbod_audio_voice","100",nullptr,0,100}, {"codbod_osd_size","100",nullptr,75,150}, {"codbod_osd_x","0",nullptr,0,10000}, {"codbod_osd_y","0",nullptr,0,10000},
    {"codbod_display_saturation","100",nullptr,0,160}, {"codbod_display_temperature","0",nullptr,-50,50},
    {"codbod_display_tint","0",nullptr,-50,50}, {"codbod_display_shadows","0",nullptr,-50,50},
    {"codbod_display_highlights","0",nullptr,-50,50}, {"codbod_grade_active","-1","-1|0|1|2|3|4|5",0,0},
    {"audio_buffers","1","1|2|3|4",0,0}, {"online","0","0|1",0,0},
    {"launcher_language","","ru|en|de|es|fr|it|pl|ja",0,0},
    {"codbod_mouse_aim_button","right","left|right|middle|x1|x2|none",0,0},
    {"codbod_mouse_fire_button","left","left|right|middle|x1|x2|none",0,0},
};

static Ini merge_settings(const std::string &path) {
    auto settings=ini_load(shared_path());
    for (const auto &entry : ini_load(path).kv) ini_set(settings,entry.first,entry.second);
    return settings;
}

static std::string get(const Ini &settings,const std::string &key,const char *fallback) {
    const auto *value=ini_find(settings,key);
    return value ? *value : fallback;
}

static bool fits(const std::string &value,double low,double high) {
    char *end=nullptr;
    const double count=strtod(value.c_str(),&end);
    return end!=value.c_str() && !*end && std::isfinite(count) && count>=low-1e-8 && count<=high+1e-8;
}

static bool contains_choice(const char *choices,const std::string &value) {
    const std::string list="|"+std::string(choices)+"|";
    return !value.empty() && value.find('|')==std::string::npos && list.find("|"+value+"|")!=std::string::npos;
}

static bool keyboard(const std::string &key) {
    for (const auto &binding : cod_keyboard) if (key==binding.key) return true;
    return false;
}

static int pad_action(const std::string &key) {
    for (int action=0;action<PBA_N;++action) {
        char name[24];
        if (key==pb_key(action,name,sizeof name)) return action;
    }
    return -1;
}

static bool cheat(const std::string &key) {
    for (const auto &option : codbod_cheat_ui::options) if (key==option.key) return true;
    return false;
}

static bool accepted(const std::string &key,const std::string &value) {
    if (value.size()>70 || std::any_of(value.begin(),value.end(),[](unsigned char ch){ return ch<32 || ch==127; })) return false;
    for (const auto &option : options) if (key==option.key)
        return option.choices ? contains_choice(option.choices,value) : fits(value,option.low,option.high);
    if (key=="online_id") return online_name_ok(value);
    if (cascade_is_key(key.c_str())) return cascade_accepts(key.c_str(),value.c_str());
    for (int slot=1;slot<=5;++slot) {
        const auto n=std::to_string(slot);
        if (key=="codbod_grade_name_"+n) return !value.empty() && value.size()<=64;
        for (int i=0;i<CODBOD_DISPLAY_OPTIONS;++i) if (key=="codbod_grade_"+n+"_"+std::to_string(i)) {
            const auto &opt=codbod_display_options[i];
            return fits(value,opt.low,opt.high);
        }
    }
    if (keyboard(key)) return value=="none" || SDL_GetKeyFromName(value.c_str())!=SDLK_UNKNOWN;
    if (pad_action(key)>=0) return pb_input_parse(value.c_str())!=-2;
    if (cheat(key)) return value=="0" || value=="1";
    if (key.rfind("codbod_hud_",0)==0) for (int i=0;i<CODBOD_HUD_COUNT;++i) {
        if (key==cod_hud_key(i)) return value=="0" || value=="1";
        if (key==cod_hud_key(i,"_x") || key==cod_hud_key(i,"_y")) return fits(value,-100,100);
        if (key==cod_hud_key(i,"_scale")) return fits(value,CODBOD_HUD_MIN_SCALE,CODBOD_HUD_MAX_SCALE);
    }
    return false;
}

// Resolve legacy proportional values against the old scale exactly once.
static void materialize_graphics(Ini &values) {
    auto scale=get(values,"render_scale","1");
    if (scale=="5" || scale=="6") scale="4";
    if (!accepted("render_scale",scale)) scale="1";
    if (!accepted("codbod_shadow_atlas",get(values,"codbod_shadow_atlas","")))
        ini_set(values,"codbod_shadow_atlas",scale=="4" ? "3" : scale);
    if (!accepted("codbod_texture_lod",get(values,"codbod_texture_lod","")))
        ini_set(values,"codbod_texture_lod",scale);
    if (get(values,"codbod_world_grid","") == "3") ini_set(values,"codbod_world_grid","4");
    if (!accepted("codbod_world_grid",get(values,"codbod_world_grid",""))) {
        int n=scale[0]-'0';
        int grid=get(values,"full_res_world","1")=="1" ? (4*n+1)/3 : n;
        ini_set(values,"codbod_world_grid",std::to_string(grid==3 ? 4 : grid));
    }
}

static Ini settings_snapshot(Ini &settings,bool with_presets=true) {
    materialize_graphics(settings);
    auto result=cod_hud_snapshot(settings);
    for (const auto &option : options) {
        auto value=get(settings,option.key,option.fallback);
        if (strcmp(option.key,"render_scale")==0 && (value=="5" || value=="6")) value="4";
        if (strcmp(option.key,"codbod_smaa_quality")==0 && (value=="8" || value=="16")) value="4";
        // An absent version inherits the default. Keep a damaged explicit
        // choice distinguishable so the picker can offer a repair.
        const char *invalid=strcmp(option.key,"codbod_fsr_version")==0 ? "" : option.fallback;
        ini_set(result,option.key,accepted(option.key,value) ? value : invalid);
    }
    cascade_each_key([&](const char *key,const char *fallback){ ini_set(result,key,get(settings,key,fallback)); });
    if (with_presets) {
        const auto title=g_dump+"/decrypted/PCSB00232";
        const auto version=codbod_profile_line(title+"/version");
        const auto assets=title+(version=="1.00" ? "/app0" : "/app0_patched");
        const bool europe2=(version=="1.00" || version=="1.02") &&
            read_file(assets+"/misc/commandlineargs.txt").find("-platformRegion Europe2")!=std::string::npos;
        if (europe2 && exists(assets+"/audio/vo/vo_ops_ru.fsb") && exists(assets+"/audio/vo/vo_ops_pl.fsb"))
            ini_set(result,"game_languages","russian,polish");
    }
    ini_set(result,"online_id",online_name(settings));
    for (const auto &option : codbod_cheat_ui::options) ini_set(result,option.key,get(settings,option.key,"0"));
    Ini local_channels;
    bool loaded_channels=false;
    if (with_presets) for (int slot=1;slot<=5;++slot) {
        const auto n=std::to_string(slot);
        const auto name_key="codbod_grade_name_"+n;
        const auto *name=ini_find(settings,name_key);
        const auto legacy=ini_load(game_settings_path("PCSB00232")+".image-"+n+".ini");
        if (!name && legacy.kv.empty()) {
            // A partial import can leave channel values without a name. Let Undo
            // put those local values back without turning them into a preset.
            for (int i=0;i<CODBOD_DISPLAY_OPTIONS;++i) {
                const auto key="codbod_grade_"+n+"_"+std::to_string(i);
                if (!ini_find(settings,key)) continue;
                if (!loaded_channels) {
                    local_channels=ini_load(game_settings_path("PCSB00232"));
                    loaded_channels=true;
                }
                const auto *old=ini_find(local_channels,key);
                if (old && accepted(key,*old)) ini_set(result,key,*old);
            }
            continue;
        }
        const auto label=name && accepted(name_key,*name) ? *name : "Свой "+n;
        ini_set(result,name_key,label);
        for (int i=0;i<CODBOD_DISPLAY_OPTIONS;++i) {
            const auto &opt=codbod_display_options[i];
            const auto key="codbod_grade_"+n+"_"+std::to_string(i);
            const auto *saved=ini_find(settings,key);
            const auto value=saved ? *saved : get(legacy,opt.key,"");
            ini_set(result,key,fmt_g(codbod_display_parse(i,value.c_str())));
        }
    }
    // Imported settings can refer to an empty slot. Treat that selection as
    // automatic until a named preset is actually assigned to it.
    if (with_presets) {
        const auto active=get(result,"codbod_grade_active","-1");
        if (active.size()==1 && active[0]>='1' && active[0]<='5' &&
            !ini_find(result,"codbod_grade_name_"+active))
            ini_set(result,"codbod_grade_active","-1");
    }
    const SetTarget target{&settings,"",GAME_HEADER,true};
    for (const auto &item : cod_keyboard) {
        const auto name=SDL_GetKeyName(cod_key_code(target,item));
        ini_set(result,item.key,name && *name ? name : "none");
    }
    const auto pad=cod_pad_binds(target);
    for (int action=0;action<PBA_N;++action) {
        char key[24];
        ini_set(result,pb_key(action,key,sizeof key),pb_input_name(pad.in[action]));
    }
    return result;
}

static void print_pairs(const Ini &settings) {
    putchar('{');
    bool first=true;
    for (const auto &entry : settings.kv) {
        printf("%s%s:%s",first ? "" : ",",profile_json_string(entry.first).c_str(),profile_json_string(entry.second).c_str());
        first=false;
    }
    putchar('}');
}

// A new preset is written live. Roll back only the exact slot created by this
// edit, in the same profile and the same atomic save as the display settings.
// The command carries eight prior values (empty means absent), eight expected
// values, then the exact name. The name may itself contain commas or '='.
static bool undo_new_grade(Ini &disk,const std::string &slot,const std::string &value) {
    const auto *owner=getenv("ATIV_EXPECTED_PROFILE");
    if (!owner || !*owner) return false; // task_cli has already checked the ID.
    const auto label="codbod_grade_name_"+slot;
    const auto name=get(disk,label,"");
    if (!accepted(label,name) || ini_find(ini_load(shared_path()),label) ||
        !ini_load(game_settings_path("PCSB00232")+".image-"+slot+".ini").kv.empty()) return false;
    std::string expected;
    size_t pos=0;
    for (int i=0;i<CODBOD_DISPLAY_OPTIONS;++i) {
        const auto key="codbod_grade_"+slot+"_"+std::to_string(i);
        const auto current=get(disk,key,"");
        const auto end=value.find(',',pos);
        if (!accepted(key,current) || end==std::string::npos) return false;
        expected+=current+",";
        const auto prior=value.substr(pos,end-pos);
        if (prior.empty()) ini_erase(disk,key);
        else if (accepted(key,prior)) ini_set(disk,key,prior);
        else return false;
        pos=end+1;
    }
    if (value.substr(pos)!=expected+name) return false;
    ini_erase(disk,label);
    return true;
}

static bool persist(const std::string &path,const std::string &payload) {
    if (payload.empty() || payload.size()>16000 || payload.find('\0')!=std::string::npos) return false;
    auto disk=ini_load(path);
    const auto previous=disk.kv;
    auto live=merge_settings(path);
    // Recheck the UI's preconditions against this read, even when the file
    // changed between the UI's refresh and the start of this operation.
    const bool guarded=payload.rfind("expect-grade-",0)==0;
    auto arranged=settings_snapshot(live,guarded);
    bool freeze_grid=false;
    bool own_bindings=get(disk,"bindings_own","0")=="1";
    const auto take_bindings=[&] {
        if (own_bindings) return;
        for (const auto &entry : arranged.kv) if (binding_key(entry.first))
            ini_set(disk,entry.first,entry.second=="none" && keyboard(entry.first) ? "" : entry.second);
        ini_set(disk,"bindings_own","1");
        own_bindings=true;
    };
    bool ordinary=false,has_removal=false;
    bool removed[6]={};
    for (size_t start=0;start<payload.size();) {
        const size_t end=payload.find('\n',start);
        const auto line=payload.substr(start,end==std::string::npos ? end : end-start);
        const size_t equal=line.find('=');
        if (equal==std::string::npos) return false;
        const auto key=line.substr(0,equal), value=line.substr(equal+1);
        start=end==std::string::npos ? payload.size() : end+1;
        if (key.rfind("expect-grade-",0)==0) {
            const auto *owner=getenv("ATIV_EXPECTED_PROFILE");
            const auto field=key.substr(13);
            if (!guarded || ordinary || has_removal || !owner || !*owner ||
                (field.rfind("codbod_grade_",0)!=0 && field.rfind("codbod_display_",0)!=0) ||
                !accepted(field,value) || get(arranged,field,"")!=value) return false;
            continue;
        }
        if (key.rfind("undo-grade-",0)==0) {
            if (ordinary || key.size()!=12 || key.back()<'1' || key.back()>'5') return false;
            const int slot=key.back()-'0';
            if (removed[slot] || !undo_new_grade(disk,std::to_string(slot),value)) return false;
            removed[slot]=true;
            has_removal=true;
            continue;
        }
        ordinary=true;
        if (!accepted(key,value)) return false;
        if (key.rfind("codbod_grade_",0)==0) {
            for (int i=1;i<=5;++i) if (removed[i] &&
                (key=="codbod_grade_name_"+std::to_string(i) || key.rfind("codbod_grade_"+std::to_string(i)+"_",0)==0))
                return false;
        }
        if (key=="render_scale" || key=="full_res_world") freeze_grid=true;
        if (binding_key(key)) take_bindings();
        ini_set(disk,key,keyboard(key) && value=="none" ? "" : value);
    }
    if (!ordinary && !has_removal) return false;
    for (int i=1;i<=5;++i) if (removed[i] && get(disk,"codbod_grade_active","")==std::to_string(i)) return false;
    if (freeze_grid) for (auto k : {"codbod_world_grid","codbod_shadow_atlas","codbod_texture_lod"})
        if (!accepted(k,get(disk,k,""))) ini_set(disk,k,get(arranged,k,"1"));
    return disk.kv==previous || ini_save(disk,path,GAME_HEADER);
}

static Ini preset_values(const Ini &source,bool hud,bool standard=false) {
    if (hud) {
        auto values=cod_hud_snapshot(source);
        if (standard) {
            ini_set(values,CODBOD_HUD_SLOT_LINES_KEY,"1");
            ini_set(values,cod_hud_key(CODBOD_RAIL),"1");
        }
        return values;
    }
    Ini values;
    for (int i=0;i<CODBOD_DISPLAY_OPTIONS;++i) {
        const auto &opt=codbod_display_options[i];
        ini_set(values,opt.key,fmt_g(codbod_display_parse(i,get(source,opt.key,"").c_str())));
    }
    return values;
}

static bool preset(const std::string &path,const std::string &arg,bool save) {
    const bool hud=arg.rfind("hud:",0)==0;
    const size_t size=hud ? 4 : 6;
    if ((!hud && arg.rfind("image:",0)!=0) || arg.size()!=size+1 || arg.back()<'0' || arg.back()>(hud?'6':'5')) return false;
    const int slot=arg.back()-'0';
    const auto preset_path=path+(hud?".hud-":".image-")+std::to_string(slot)+".ini";
    if (save && (!slot || (hud && slot==1))) return false;
    if (save || (hud && slot==1 && !exists(preset_path))) {
        if (!ini_save(preset_values(merge_settings(path),hud),preset_path,"# Reclassified preset")) return false;
        if (save) return true;
    }
    const auto stored=slot ? ini_load(preset_path) : Ini{};
    if (slot && stored.kv.empty()) return false;
    const auto values=preset_values(stored,hud,hud && !slot);
    auto disk=ini_load(path);
    for (const auto &entry : values.kv)
        if (accepted(entry.first,entry.second)) ini_set(disk,entry.first,entry.second);
    return ini_save(disk,path,GAME_HEADER);
}

} // namespace codbod_web

#endif
