#ifndef CASCADE_STORAGE_H
#define CASCADE_STORAGE_H

// Read the launcher-owned pointer before either the library or active profile is resolved.
static std::string cascade_storage_config() {
    const auto path=codbod_profile_env("ATIV_CASCADE_STORAGE_CONFIG");
    if (!path.empty()) return path;
    const auto baseline=codbod_profile_env("ATIV_CODBOD_LEGACY_PROFILE");
    return baseline.empty() ? "" : baseline+"/launcher/cascade-storage.ini";
}

static void cascade_resolve_storage() {
    namespace fs = std::filesystem;
    const auto config=cascade_storage_config();
    if (config.empty()) return;
    set_env("ATIV_CASCADE_STORAGE_CONFIG",config);
    const auto file=fs::u8path(config);
    std::ifstream input(file);
    if (!input) return;
    std::string library, legacy, store, line;
    bool portable=false;
    while (std::getline(input,line)) {
        if (!line.empty() && line.back()=='\r') line.pop_back();
        const auto eq=line.find('=');
        if (eq==std::string::npos) continue;
        const auto key=line.substr(0,eq),value=line.substr(eq+1);
        if (value.empty()) continue;
        if (key=="portable") { portable=value=="1"; continue; }
        const auto target=(file.parent_path()/fs::u8path(value)).lexically_normal().u8string();
        if (key=="library") library=target;
        else if (key=="legacy") legacy=target;
        else if (key=="store") store=target;
    }
    std::error_code error;
    if (library.empty() || legacy.empty() || store.empty() || (!fs::is_directory(fs::u8path(library)/"decrypted"/"PCSB00232",error) &&
        !fs::is_directory(fs::u8path(library)/"decrypted"/"PCSE00097",error) &&
        !fs::is_directory(fs::u8path(library)/"decrypted"/"PCSB00213",error) &&
        !fs::is_directory(fs::u8path(library)/"decrypted"/"PCSG00135",error)) ||
        !fs::is_regular_file(fs::u8path(legacy)/"settings.ini",error)) return;
    set_env("ATIV_DUMP",library);
    set_env("ATIV_CODBOD_LEGACY_PROFILE",legacy);
    set_env("ATIV_CODBOD_PROFILE_STORE",store);
    set_env("ATIV_PREFS",legacy+"/launcher");
    set_env("ATIV_CASCADE_PORTABLE",portable ? "1" : "0");
    if (portable) set_env("RECOMP_SHADER_CACHE",legacy+"/shader_cache");
}

#endif
