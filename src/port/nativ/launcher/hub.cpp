/*
 * nativ: Project Nativ's launcher, the front door. One window shows the player's games -- every per-game pack
 * (packs/<title>/pack.toml) and every title already under dump/decrypted/ -- as cover-art cards with
 * what state each is in, and runs the pipeline's stages for them: add a game and its update from a player's own
 * copy (a PKG with its licence file, a game folder, or a whole folder searched for them), install the firmware
 * from Sony's update file once, build, play. Each card says which version the copy is and whether its game pack
 * recommends another (the pack's VERSIONS / UPDATE_NOTE: Killzone's 1.12 update brings Botzone and online play).
 * First run (or no firmware yet) opens a short setup: welcome, firmware (with Sony's official download page),
 * games, the online name, ready. The work itself is the existing command line (./vitarecomp): the hub runs it as a
 * child process, shows the step it is on, and keeps its whole output in the activity drawer -- so the command
 * line and the hub never disagree about how a step is done.
 *
 * SDL3 + Dear ImGui on SDL_GPU, the same stack as the in-game overlay (runtime/ui/overlay.cpp). Cover art is the
 * game's own sce_sys/pic0.png and icon0.png (SDL_LoadPNG). Nothing here touches a game's code or data beyond
 * reading param-like facts (the pack's NAME=, which files exist).
 *
 * ATIV_PREFS=<dir>: the launcher's own files and the shared settings there instead of the user's app folder (a test).
 * ATIV_DUMP=<dir>: the library (games, firmware, licences, builds, saves) there instead of the usual one, library_dir (a
 * fresh library to try setup on; the stages it runs inherit it). ATIV_SHOT=f.ppm (a verification aid, no visible window): renders the hub once into f.ppm and exits;
 * ATIV_SHOT_UI=library|setup:<0-4>|add|settings:<0-4>|game:<title>|sac|sac:again|vplay:<title> picks what is on screen (ATIV_VSYNC_ANSWER=vita|pc|later
 * answers Vita sync's choice before a game starts, for a test), ATIV_SHOT_SIZE=WxH the size (1280x800),
 * ATIV_SHOT_SCAN=<rows> a folder search's results (vitarecomp scan's output) in the Add dialog.
 * ATIV_TASK=play:<title>|prepare:<title>|build:<title>|scan:<folder>|licences:<folder>|firmware:<file> (a verification aid, no window): that
 * task run as its button runs it, its log printed, the exit status its outcome; ATIV_TASK_CANCEL=<seconds>: Cancel then.
 */
#include "imgui.h"
#include "imgui_internal.h"
#include "fonts/onest.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlgpu3.h"
#include "ui_theme.h"   /* the look shared with the in-game overlay */
#include "languages.h"   /* the language list the runtime answers from */
#include "padbind.h"     /* the controller buttons' names and keys (the in-game menu rebinds them) */
#include "codbod_hud_layout.h"
#include "codbod_fov_limits.h"
#include "codbod_display_options.h"
#include "codbod_qol_hud.h"
#include "codbod_hud_art.h"
#include "codbod_trophy_progress.h"
#include "vitasync.h"    /* Vita sync: a paired Vita's saves kept the same as Nativ's */
#include <ctime>
#include <SDL3/SDL.h>
#include <algorithm>
#include <atomic>
#include <cctype>
#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <strings.h>
#include <dirent.h>
#include <fcntl.h>
#include <map>
#include <random>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <thread>
#include <vector>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <direct.h>
#include <io.h>
#else
#include <sys/wait.h>
#include <unistd.h>
#endif
#ifdef __APPLE__
#include <sys/mount.h>
#include <sys/xattr.h>
#endif

#ifndef REPO_ROOT
#define REPO_ROOT "."
#endif
static std::string g_root = REPO_ROOT;   /* the repository (ATIV_ROOT overrides; else found from where the launcher is) */
static std::string g_dump;               /* the player's library: games, firmware, licences, builds, saves (library_dir) */
static std::string g_codbod_profile_id = "default", g_codbod_profile_root;
static unsigned g_codbod_profile_revision;
static const char *const SONY_FIRMWARE_PAGE = "https://www.playstation.com/en-us/support/hardware/psvita/system-software/";
static const char *const SUPPORT_PAGE = "https://ko-fi.com/kingtorro";   /* (a tip jar for the work: nothing is sold or held back) */

static bool exists(const std::string &p) { struct stat st; return stat(p.c_str(), &st) == 0; }
#ifdef _WIN32   /* (paths are UTF-8 throughout: the launcher's manifest sets the process code page, launcher/nativ.manifest) */
static void make_dir(const std::string &p) { _mkdir(p.c_str()); }
static void set_env(const char *k, const std::string &v) { _putenv_s(k, v.c_str()); }
static std::wstring wide(const std::string &s) {
	int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
	std::wstring w((size_t)n, L'\0'); if (n) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
	return w;
}
#else
static void make_dir(const std::string &p) { mkdir(p.c_str(), 0755); }
static void set_env(const char *k, const std::string &v) { setenv(k, v.c_str(), 1); }
#endif
static std::string shown_args(const std::vector<std::string> &argv) {   /* a command for the log: words with spaces quoted */
	std::string s;
	for (const std::string &a : argv) { if (!s.empty()) s += ' '; s += a.empty() || a.find_first_of(" \t\"'") != std::string::npos ? "\"" + a + "\"" : a; }
	return s;
}
/* the stages' command line (pipeline/vitarecomp.py) on the repository's Python: its virtualenv, else one installed beside the
 * launcher (<root>/python: Windows' and the self-contained Linux install's), else the system's */
static std::string python_exe(void) {
#ifdef _WIN32
	for (const char *p : {"/.venv/Scripts/python.exe", "/python/python.exe"}) if (exists(g_root + p)) return g_root + p;
	return "python";
#else
	for (const char *p : {"/.venv/bin/python", "/python/bin/python3"}) if (exists(g_root + p)) return g_root + p;   /* (an install's: <root>/python) */
	return "python3";
#endif
}
static std::vector<std::string> vitarecomp(std::initializer_list<std::string> args) {
	std::vector<std::string> v{python_exe(), g_root + "/pipeline/vitarecomp.py"};
	v.insert(v.end(), args);
	return v;
}
static void open_folder(const std::string &p) {
#ifdef _WIN32
	std::string u = p; std::replace(u.begin(), u.end(), '\\', '/'); SDL_OpenURL(("file:///" + u).c_str());
#else
	SDL_OpenURL(("file://" + p).c_str());
#endif
}

/* ---- textures: the games' own PNGs, uploaded once */
struct Tex { SDL_GPUTexture *t = nullptr; int w = 0, h = 0; };
static SDL_GPUDevice *g_gpu;
static std::map<std::string, Tex> g_tex;
static Tex upload_rgba_texture(SDL_Surface *s) {
	Tex x;
	SDL_Surface *r = s ? SDL_ConvertSurface(s, SDL_PIXELFORMAT_ABGR8888) : nullptr;   /* bytes R, G, B, A */
	if (s) SDL_DestroySurface(s);
	if (r && g_gpu) {
		SDL_GPUTextureCreateInfo ci = {};
		ci.type = SDL_GPU_TEXTURETYPE_2D; ci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM; ci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
		ci.width = (Uint32)r->w; ci.height = (Uint32)r->h; ci.layer_count_or_depth = 1; ci.num_levels = 1;
		SDL_GPUTransferBufferCreateInfo tc = {}; tc.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD; tc.size = (Uint32)(r->w * r->h * 4);
		SDL_GPUTexture *t = SDL_CreateGPUTexture(g_gpu, &ci);
		SDL_GPUTransferBuffer *tb = SDL_CreateGPUTransferBuffer(g_gpu, &tc);
		if (t && tb) {
			if (auto *dst = static_cast<uint8_t *>(SDL_MapGPUTransferBuffer(g_gpu, tb, false))) {
				const size_t row = size_t(r->w) * 4;
				for (int y = 0; y < r->h; ++y) memcpy(dst + size_t(y) * row, (uint8_t *)r->pixels + size_t(y) * r->pitch, row);
				SDL_UnmapGPUTransferBuffer(g_gpu, tb);
				if (SDL_GPUCommandBuffer *cb = SDL_AcquireGPUCommandBuffer(g_gpu)) {
					if (SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cb)) {
						SDL_GPUTextureTransferInfo src = {}; src.transfer_buffer = tb; src.pixels_per_row = (Uint32)r->w; src.rows_per_layer = (Uint32)r->h;
						SDL_GPUTextureRegion dr = {}; dr.texture = t; dr.w = (Uint32)r->w; dr.h = (Uint32)r->h; dr.d = 1;
						SDL_UploadToGPUTexture(cp, &src, &dr, false);
						SDL_EndGPUCopyPass(cp);
						if (SDL_SubmitGPUCommandBuffer(cb)) x = {t, r->w, r->h};
					} else SDL_CancelGPUCommandBuffer(cb);
				}
			}
		}
		if (t && !x.t) SDL_ReleaseGPUTexture(g_gpu, t);
		if (tb) SDL_ReleaseGPUTransferBuffer(g_gpu, tb);
	}
	if (r) SDL_DestroySurface(r);
	return x;
}
static Tex texture(const std::string &path) {
	auto it = g_tex.find(path);
	if (it != g_tex.end()) return it->second;
	return g_tex[path] = upload_rgba_texture(exists(path) ? SDL_LoadPNG(path.c_str()) : nullptr);
}

static Tex blurred_cover(const std::string &path,const Tex &original) {
	if (!original.t) return {};
	SDL_Surface *source = SDL_LoadPNG(path.c_str());
	if (!source) return {};
	SDL_Surface *scaled = SDL_ScaleSurface(source,std::max(1,original.w/5),std::max(1,original.h/5),SDL_SCALEMODE_LINEAR);
	SDL_DestroySurface(source);
	if (!scaled) return {};
	SDL_Surface *rgba = SDL_ConvertSurface(scaled,SDL_PIXELFORMAT_RGBA32);
	SDL_DestroySurface(scaled);
	if (!rgba) return {};
	const int width = rgba->w, height = rgba->h, radius = 6;
	std::vector<uint8_t> scratch(size_t(rgba->pitch)*height);
	auto *pixels = static_cast<uint8_t *>(rgba->pixels);
	const auto blur = [&](const uint8_t *input,uint8_t *output,bool horizontal) {
		const int lines = horizontal ? height : width, length = horizontal ? width : height;
		const int step = horizontal ? 4 : rgba->pitch, stride = horizontal ? rgba->pitch : 4;
		for (int line=0;line<lines;++line) {
			const uint8_t *src = input+line*stride;
			uint8_t *dst = output+line*stride;
			int sum[4] = {};
			for (int i=-radius;i<=radius;++i)
				for (int c=0;c<4;++c) sum[c]+=src[std::clamp(i,0,length-1)*step+c];
			for (int i=0;i<length;++i) {
				const auto *leaving = src+std::max(0,i-radius)*step;
				const auto *entering = src+std::min(length-1,i+radius+1)*step;
				for (int c=0;c<4;++c) {
					dst[i*step+c] = uint8_t(sum[c]/(radius*2+1));
					sum[c] += entering[c]-leaving[c];
				}
			}
		}
	};
	for (int pass=0;pass<2;++pass) {
		blur(pixels,scratch.data(),true);
		blur(scratch.data(),pixels,false);
	}
	return upload_rgba_texture(rgba);
}

static ImTextureRef tex_ref(const Tex &t) { return ImTextureRef((ImTextureID)(intptr_t)t.t); }
#include "codbod_trophy_ui.h"
#include "../assets/brand/reclassified_wordmark_data.h"
#include "reclassified_home.h"
#include "codbod_profile_dashboard.h"
#include "codbod_cheat_ui.h"
#include "codbod_profiles_ui.h"

/* the app icon on the window (and the Dock / taskbar): assets/brand's, macOS's drawn on its own inset grid */
static void window_icon(SDL_Window *win) {
#ifdef __APPLE__
	std::string png = g_root + "/assets/brand/png/icon-macos-512.png";
#else
	std::string png = g_root + "/assets/brand/png/icon-256.png";
#endif
	if (SDL_Surface *s = exists(png) ? SDL_LoadPNG(png.c_str()) : nullptr) { SDL_SetWindowIcon(win, s); SDL_DestroySurface(s); }
}

/* ---- the user's settings (the platform's per-user app folder, or ATIV_PREFS=<dir>: a test's): setup finished, the
 * drawer's state (hub.ini); a folder search's results (scan.tsv); the settings every game reads (settings.ini) */
static bool portable_install(void) { return exists(g_root + "/portable.txt"); }   /* (Windows' zip: everything in its own folder; pipeline/datadir.py portable) */
static std::string pref_dir(void) {
	if (const char *d = getenv("ATIV_PREFS")) { make_dir(d); return std::string(d) + "/"; }
	if (portable_install()) { make_dir(g_root + "/settings"); return g_root + "/settings/"; }
	char *p = SDL_GetPrefPath("ProjectNativ", "Nativ");
	std::string s = p ? p : "";
	SDL_free(p);
	/* (the name was Project Ativ: its folder's files are copied over once, before anything is read from the new one) */
	static bool moved;
	size_t at = s.rfind("ProjectNativ");
	if (!moved && at != std::string::npos) {
		moved = true;
		std::string old = s.substr(0, at) + "ProjectAtiv" + s.substr(at + 12);
		size_t leaf = old.rfind("Nativ");
		if (leaf != std::string::npos && leaf > at) old.replace(leaf, 5, "Ativ");
		for (const char *f : {"hub.ini", "settings.ini", "scan.tsv"})
			if (exists(old + f) && !exists(s + f)) {
				std::string body; if (FILE *in = fopen((old + f).c_str(), "rb")) { char b[4096]; size_t n; while ((n = fread(b, 1, sizeof b, in)) > 0) body.append(b, n); fclose(in); }
				if (FILE *out = fopen((s + f).c_str(), "wb")) { fwrite(body.data(), 1, body.size(), out); fclose(out); }
			}
	}
	return s;
}
static std::map<std::string, std::string> g_prefs;
static std::string prefs_path(void) { std::string d = pref_dir(); return d.empty() ? "" : d + "hub.ini"; }
static void prefs_load(void) {
	FILE *f = fopen(prefs_path().c_str(), "r"); if (!f) return;
	char line[512];
	while (fgets(line, sizeof line, f)) {
		char *eq = strchr(line, '='); if (!eq) continue;
		*eq = 0; std::string v = eq + 1; while (!v.empty() && (v.back() == '\n' || v.back() == '\r')) v.pop_back();
		g_prefs[line] = v;
	}
	fclose(f);
}
static void prefs_set(const char *k, const std::string &v) {
	g_prefs[k] = v;
	std::string p = prefs_path(); if (p.empty()) return;
	FILE *f = fopen(p.c_str(), "w"); if (!f) return;
	for (auto &kv : g_prefs) fprintf(f, "%s=%s\n", kv.first.c_str(), kv.second.c_str());
	fclose(f);
}

/* ---- a child process: its output (stdout and stderr together) read through a pipe; killed with everything it started
 * (POSIX: its own process group; Windows: a job object holding the process tree) */
struct Proc {
#ifdef _WIN32
	HANDLE process = nullptr, job = nullptr, out = nullptr;
#else
	pid_t pid = 0; int out = -1;
#endif
};
#ifdef _WIN32
static std::wstring win_arg(const std::wstring &a) {   /* one argument, quoted the way CommandLineToArgvW reads it back */
	if (!a.empty() && a.find_first_of(L" \t\n\v\"") == std::wstring::npos) return a;
	std::wstring q = L"\"";
	for (size_t i = 0;; i++) {
		size_t bs = 0; while (i < a.size() && a[i] == L'\\') { bs++; i++; }
		if (i == a.size()) { q.append(bs * 2, L'\\'); break; }
		if (a[i] == L'"') { q.append(bs * 2 + 1, L'\\'); q += L'"'; } else { q.append(bs, L'\\'); q += a[i]; }
	}
	return q + L"\"";
}
static bool proc_start(Proc &p, const std::vector<std::string> &argv, const std::vector<std::string> &env) {
	SECURITY_ATTRIBUTES sa = {sizeof sa, nullptr, TRUE};
	HANDLE rd, wr, nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, nullptr);
	if (!CreatePipe(&rd, &wr, &sa, 0)) return false;
	SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
	std::wstring cmd; for (const std::string &a : argv) { if (!cmd.empty()) cmd += L' '; cmd += win_arg(wide(a)); }
	std::wstring block;   /* the launcher's environment with the step's NAME=value settings over it */
	if (!env.empty()) {
		std::vector<std::wstring> vars;
		if (wchar_t *e = GetEnvironmentStringsW()) { for (wchar_t *v = e; *v; v += wcslen(v) + 1) vars.push_back(v); FreeEnvironmentStringsW(e); }
		for (const std::string &kv : env) {
			std::wstring w = wide(kv), k = w.substr(0, w.find(L'=') + 1);
			vars.erase(std::remove_if(vars.begin(), vars.end(), [&](const std::wstring &v) { return _wcsnicmp(v.c_str(), k.c_str(), k.size()) == 0; }), vars.end());
			vars.push_back(w);
		}
		for (const std::wstring &v : vars) { block += v; block += L'\0'; }
		block += L'\0';
	}
	STARTUPINFOW si = {}; si.cb = sizeof si; si.dwFlags = STARTF_USESTDHANDLES; si.hStdInput = nul; si.hStdOutput = wr; si.hStdError = wr;
	PROCESS_INFORMATION pi = {};
	std::wstring dir = wide(g_root);
	BOOL ok = CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE, CREATE_SUSPENDED | CREATE_NO_WINDOW | CREATE_UNICODE_ENVIRONMENT,
	                         env.empty() ? nullptr : &block[0], dir.c_str(), &si, &pi);
	CloseHandle(wr); if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
	if (!ok) { CloseHandle(rd); return false; }
	p.job = CreateJobObjectW(nullptr, nullptr);
	if (p.job) AssignProcessToJobObject(p.job, pi.hProcess);
	ResumeThread(pi.hThread); CloseHandle(pi.hThread);
	p.process = pi.hProcess; p.out = rd;
	return true;
}
static long proc_read(Proc &p, char *buf, size_t n) { DWORD got = 0; return ReadFile(p.out, buf, (DWORD)n, &got, nullptr) ? (long)got : -1; }
static int proc_wait(Proc &p) {   /* its exit code (a Cancel: 1) */
	WaitForSingleObject(p.process, INFINITE);
	DWORD code = 1; GetExitCodeProcess(p.process, &code);
	CloseHandle(p.out); CloseHandle(p.process);
	return (int)code;
}
static void proc_kill(Proc &p) { if (p.job) TerminateJobObject(p.job, 1); else if (p.process) TerminateProcess(p.process, 1); }
static void proc_done(Proc &p) { if (p.job) CloseHandle(p.job); p = Proc(); }
#else
extern char **environ;
static bool proc_start(Proc &p, const std::vector<std::string> &argv, const std::vector<std::string> &env) {
	/* everything the child needs made before fork: the launcher has threads, and a child of one may only exec */
	std::vector<char *> a; for (const std::string &s : argv) a.push_back((char *)s.c_str()); a.push_back(nullptr);
	std::vector<std::string> vars;
	for (char **e = environ; *e; e++) {
		bool over = false;
		for (const std::string &kv : env) over |= strncmp(*e, kv.c_str(), kv.find('=') + 1) == 0;
		if (!over) vars.push_back(*e);
	}
	vars.insert(vars.end(), env.begin(), env.end());
	std::vector<char *> envp; for (std::string &v : vars) envp.push_back(&v[0]); envp.push_back(nullptr);
	int fd[2];
	if (pipe(fd) != 0) return false;
	pid_t pid = fork();
	if (pid == 0) {
		setpgid(0, 0);
		dup2(fd[1], 1); dup2(fd[1], 2); close(fd[0]); close(fd[1]);
		if (chdir(g_root.c_str()) != 0) _exit(126);
		environ = envp.data();
		execvp(a[0], a.data());
		static const char msg[] = "can't run the command\n"; (void)!write(2, msg, sizeof msg - 1);
		_exit(127);
	}
	close(fd[1]);
	if (pid < 0) { close(fd[0]); return false; }
	setpgid(pid, pid);
	p.pid = pid; p.out = fd[0];
	return true;
}
static long proc_read(Proc &p, char *buf, size_t n) { return (long)read(p.out, buf, n); }
static int proc_wait(Proc &p) {   /* its exit code; killed by a signal: 128 + the signal */
	close(p.out);
	int st = 0; waitpid(p.pid, &st, 0);
	return WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
}
static void proc_kill(Proc &p) { if (p.pid > 0) kill(-p.pid, SIGTERM); }
static void proc_done(Proc &p) { p = Proc(); }
#endif

/* ---- one task at a time: its steps run in turn, their output into the log; Cancel kills the step running and runs no
 * more. A step announces itself with an "@@ <step>" line (the latest is the status). A failed step ends its group: group
 * 0 is the whole task; a folder search's chain gives each game its own (one game failing doesn't stop the next) */
struct Step {
	std::string say;                 /* "@@ " + this before it runs (a step with no command: only the line) */
	std::vector<std::string> argv;
	std::vector<std::string> env;    /* NAME=value over the launcher's environment */
	int group = 0;
};
static constexpr char playtime_file[] = "playtime-sessions.txt";
static constexpr size_t playtime_limit = 128u*1024u;

struct Playtime {
    uint64_t seconds = 0, sessions = 0, last = 0, longest = 0;
    int64_t first_launch = -1, last_launch = -1;
    bool valid = false;
};

static Playtime read_playtime(const std::filesystem::path &profile) {
    Playtime result;
    const auto file = profile/playtime_file;
    std::error_code ec;
    const auto status = std::filesystem::symlink_status(file,ec);
    if (status.type()==std::filesystem::file_type::not_found) {
        result.valid = true;
        return result;
    }
    if (!std::filesystem::is_regular_file(status) ||
        std::filesystem::file_size(file,ec)>playtime_limit) return {};
    std::ifstream input(file);
    std::string line;
    while (std::getline(input,line)) {
        if (!line.empty() && line.back()=='\r') line.pop_back();
        if (!line.empty() && line[0]=='@') {
            if (line.size()<2 || line.size()>11 || line[1]=='0' ||
                !std::all_of(line.begin()+1,line.end(),[](char c){ return c>='0' && c<='9'; })) return {};
            result.last_launch = std::strtoll(line.c_str()+1,nullptr,10);
            // A legacy duration preceding all timestamps leaves the actual first launch unknown.
            if (!result.sessions && result.first_launch<0) result.first_launch=result.last_launch;
            continue;
        }
        if (line.empty() || line.size()>9 || line[0]=='0' ||
            !std::all_of(line.begin(),line.end(),[](char c){ return c>='0' && c<='9'; })) return {};
        result.last = std::strtoull(line.c_str(),nullptr,10);
        result.seconds += result.last;
        result.longest = std::max(result.longest,result.last);
        ++result.sessions;
    }
    if (!input.eof() || input.bad()) return {};
    result.valid = true;
    return result;
}
/* ---- a newer Nativ: `vitarecomp update-check` in the background at start (it asks GitHub at most once a day, and only
 * an install whose dist named a release channel); its release, or nothing */
static struct { std::mutex m; std::string tag, page; bool dismissed = false; } g_update;
static void update_check_start(void) {
	std::thread([]() {
		Proc p; if (!proc_start(p, vitarecomp({"update-check"}), {})) return;
		std::string out; char b[512]; long n; while ((n = proc_read(p, b, sizeof b)) > 0) out.append(b, (size_t)n);
		proc_wait(p); proc_done(p);
		for (size_t a = 0; a < out.size(); ) {
			size_t e = out.find('\n', a); if (e == std::string::npos) e = out.size();
			char tag[64], page[512];
			if (sscanf(out.substr(a, e - a).c_str(), "update %63s %511s", tag, page) == 2 && !strncmp(page, "https://", 8)) {
				std::lock_guard<std::mutex> l(g_update.m); g_update.tag = tag; g_update.page = page;
			}
			a = e + 1;
		}
	}).detach();
}
/* ---- an install with files missing or cut short: the release's own list (.nativ-files, "size path" a line: dev/release.sh
 * writes it into the Windows zip, the one install a player unpacks), checked in the background at start. A player's Python
 * once lacked Lib\collections, an unpacking that stopped part way (2026-10-30): the firmware step died on a traceback */
static struct { std::mutex m; int bad = 0; std::string first; bool dismissed = false; } g_files;
static void files_check(void) {
	FILE *f = fopen((g_root + "/.nativ-files").c_str(), "rb"); if (!f) return;
	char line[2048]; int bad = 0; std::string first;
	while (fgets(line, sizeof line, f)) {
		char *sp = strchr(line, ' '); if (!sp) continue;
		*sp = 0; std::string rel(sp + 1); while (!rel.empty() && (rel.back() == '\n' || rel.back() == '\r')) rel.pop_back();
		struct stat st; const long long want = atoll(line);
		if (stat((g_root + "/" + rel).c_str(), &st) != 0 || (long long)st.st_size != want) { if (!bad++) first = rel; }
	}
	fclose(f);
	if (!bad) return;
	fprintf(stderr, "install: %d of the release's files missing or cut short (the first: %s)\n", bad, first.c_str());
#ifdef _WIN32
	std::replace(first.begin(), first.end(), '/', '\\');
#endif
	std::lock_guard<std::mutex> l(g_files.m); g_files.bad = bad; g_files.first = first;
}
static void files_check_start(void) { std::thread(files_check).detach(); }
static Step step(const std::string &say, std::vector<std::string> argv = {}, int group = 0) { Step s; s.say = say; s.argv = std::move(argv); s.group = group; return s; }
struct Task {
	std::string name, game, kind;
	std::vector<std::string> games;   /* the titles it works on: their cards show its step (game, or a search's chain's) */
	std::atomic<bool> running{false}, cancelled{false};
	bool ok = false;
	size_t log_from = 0;
	std::thread reader;
	std::mutex proc_lock; Proc proc;  /* the step running */
};
static Task g_task;
struct ProfileNotice {
    const char *english = nullptr, *russian = nullptr;
    Uint64 started = 0;
};
static ProfileNotice g_profile_notice;

static void profile_notice(const char *english,const char *russian) {
    g_profile_notice = {english,russian,SDL_GetTicks()};
}

static std::mutex g_log_lock;
static std::string g_log;
static std::atomic<bool> g_refresh{false};   /* a task ended: the library's states may have changed */
static std::string g_failed;                  /* the last task that failed, for the banner (empty: none) */
static bool g_drawer;                         /* the activity drawer open (the whole log) */
static std::string g_log_file;                /* <prefs>/launcher.log: the log as each task ends, for a bug report (the launcher
                                               * before this one: launcher.prev.log) */

static void log_append(const char *s, size_t n) {
	std::lock_guard<std::mutex> l(g_log_lock);
	g_log.append(s, n);
	if (g_log.size() > (1u << 20)) { size_t cut = g_log.size() - (1u << 19); g_log.erase(0, cut); g_task.log_from = g_task.log_from > cut ? g_task.log_from - cut : 0; }
}
static void log_append(const std::string &s) { log_append(s.data(), s.size()); }
static void task_start(const std::string &name, const std::string &kind, const std::string &game, std::vector<Step> steps) {
	if (g_task.running) return;
	if (g_task.reader.joinable()) g_task.reader.join();
	g_failed.clear();
	{ std::lock_guard<std::mutex> l(g_log_lock); g_log += "\n== " + name + "\n"; g_task.log_from = g_log.size(); }
	g_task.name = name; g_task.kind = kind; g_task.game = game; g_task.ok = false; g_task.cancelled = false; g_task.running = true;
	g_task.games.clear(); if (!game.empty()) g_task.games.push_back(game);
	g_task.reader = std::thread([steps = std::move(steps), name]() {
		std::vector<int> failed;   /* the groups that failed */
		int last = 0;
		for (const Step &s : steps) {
			if (g_task.cancelled) break;
			if (std::find(failed.begin(), failed.end(), s.group) != failed.end()) continue;
			if (!s.say.empty()) log_append("@@ " + s.say + "\n");
			if (s.argv.empty()) continue;
			log_append("$ " + shown_args(s.argv) + "\n");
			Proc p;
			{ std::lock_guard<std::mutex> l(g_task.proc_lock); if (g_task.cancelled || !proc_start(p, s.argv, s.env)) { if (!g_task.cancelled) log_append("can't start " + s.argv[0] + "\n"); last = 127; failed.push_back(s.group); if (s.group == 0) break; continue; } g_task.proc = p; }
			char buf[4096]; long n;
			while ((n = proc_read(p, buf, sizeof buf)) > 0) log_append(buf, (size_t)n);
			int code = proc_wait(p);
			{ std::lock_guard<std::mutex> l(g_task.proc_lock); proc_done(g_task.proc); }
			if (code != 0) { last = code; failed.push_back(s.group); if (s.group == 0) break; }
		}
		bool stopped = g_task.cancelled;
		g_task.ok = failed.empty() && !stopped;
		char end[96]; int m = snprintf(end, sizeof end, "== %s (exit %d)\n", stopped ? "stopped" : "done", stopped ? -1 : last);
		log_append(end, (size_t)m);
		if (!g_task.ok && !stopped) g_failed = name;
		if (!g_log_file.empty()) {
			std::string copy; { std::lock_guard<std::mutex> l(g_log_lock); copy = g_log; }
			if (FILE *f = fopen(g_log_file.c_str(), "wb")) { fwrite(copy.data(), 1, copy.size(), f); fclose(f); }
		}
		g_task.running = false;
		g_refresh = true;
	});
}
static void task_cancel(void) {
	if (!g_task.running) return;
	std::lock_guard<std::mutex> l(g_task.proc_lock);
	g_task.cancelled = true;
	proc_kill(g_task.proc);
}
static std::string task_status(void) {   /* the latest "@@ step" of the running task, else its last line of output */
	std::lock_guard<std::mutex> l(g_log_lock);
	size_t from = g_task.log_from < g_log.size() ? g_task.log_from : g_log.size();
	size_t at = g_log.rfind("\n@@ ");
	if (at != std::string::npos && at + 1 >= from) { size_t e = g_log.find('\n', at + 4); return g_log.substr(at + 4, e == std::string::npos ? std::string::npos : e - at - 4); }
	size_t e = g_log.size(); while (e > from && (g_log[e - 1] == '\n' || g_log[e - 1] == ' ')) e--;
	size_t b = g_log.rfind('\n', e ? e - 1 : 0); b = b == std::string::npos || b < from ? from : b + 1;
	std::string s = e > b ? g_log.substr(b, e - b) : "";
	if (s.size() > 90) s = s.substr(0, 87) + "...";
	return s;
}

/* ---- the library: packs + whatever is under dump/decrypted */
struct Game {
	std::string id, name, elf = "eboot.bin.elf", base = "game";   /* base: the pack's BASE= (the host binary is <base>_host) */
	std::string version;      /* this copy's (dump/decrypted/<id>/version, vitarecomp import's); "-": the pack's one build, no number recorded */
	std::vector<std::pair<std::string, std::string>> versions;   /* the pack's versions: (version, recommended | supported) */
	std::string update_note;  /* the pack's UPDATE_NOTE: what its recommended version brings */
	std::string cover, icon;  /* the copy's own art (art_paths): "" when it has none */
	std::string region;       /* the pack's REGION: the release it plays (US) */
	bool pack = false, imported = false, built = false;
	/* enhanced: a pack Nativ ships, tested each release, with the game's own Nativ work (the library's "Enhanced with
	 * Nativ"); compatible: one it ships without that work; experimental: a pack made from the player's copy (no hooks), or
	 * a version the game's pack doesn't play, tried anyway (vitarecomp import --experimental) */
	std::string tier = "enhanced";
	bool unsupported = false;   /* a version the game's pack doesn't play, not tried yet (vitarecomp import left <title>/unsupported) */
};
static std::string recommended_version(const Game &g) {
	for (auto &v : g.versions) if (v.second == "recommended") return v.first;
	return "";
}
static std::string played_versions(const Game &g) {   /* "1.00, 1.12" (the numbers recorded) */
	std::string s;
	for (auto &v : g.versions) if (v.first != "-") s += (s.empty() ? "" : ", ") + v.first;
	return s;
}
static std::vector<Game> g_games;
static bool g_firmware;
static std::string g_firmware_version;

/* a game pack (packs/<title>/pack.toml; the format: pipeline/packconf.py), as far as the launcher reads it: the top-level
 * settings (KEY = "text" or a number) and each [versions."<version>"] table's status, in the pack's order */
struct Pack { std::map<std::string, std::string> top; std::vector<std::pair<std::string, std::string>> versions; };
static Pack pack_read(const std::string &path) {
	Pack p; std::string text, table;
	if (FILE *f = fopen(path.c_str(), "rb")) { char b[4096]; size_t n; while ((n = fread(b, 1, sizeof b, f)) > 0) text.append(b, n); fclose(f); }
	for (size_t at = 0; at < text.size();) {
		size_t end = text.find('\n', at); if (end == std::string::npos) end = text.size();
		const std::string l = text.substr(at, end - at); at = end + 1;
		size_t s = l.find_first_not_of(" \t\r"); if (s == std::string::npos || l[s] == '#') continue;
		if (l[s] == '[') {
			size_t e = l.rfind(']'); table = e != std::string::npos && e > s ? l.substr(s + 1, e - s - 1) : "";
			if (table.size() > 11 && table.compare(0, 10, "versions.\"") == 0 && table.back() == '"') p.versions.push_back({table.substr(10, table.size() - 11), "supported"});
			continue;
		}
		size_t eq = l.find('=', s), v = eq == std::string::npos ? eq : l.find_first_not_of(" \t", eq + 1);
		if (eq == std::string::npos || eq == s || v == std::string::npos) continue;
		const std::string key = l.substr(s, l.find_last_not_of(" \t", eq - 1) - s + 1);
		std::string val;
		if (l[v] == '"') { for (v++; v < l.size() && l[v] != '"'; v++) { if (l[v] == '\\' && v + 1 < l.size()) v++; val += l[v]; } }
		else { size_t e = l.find_first_of(" \t#\r", v); val = l.substr(v, e == std::string::npos ? std::string::npos : e - v); }
		if (table.empty()) p.top[key] = val;
		else if (key == "status" && table.compare(0, 9, "versions.") == 0 && !p.versions.empty()) p.versions.back().second = val;
	}
	return p;
}
static std::string pack_value(const Pack &p, const char *key) { auto it = p.top.find(key); return it == p.top.end() ? "" : it->second; }
static std::string first_line(const std::string &path) {
	FILE *f = fopen(path.c_str(), "r"); if (!f) return "";
	char line[256] = ""; if (!fgets(line, sizeof line, f)) line[0] = 0;
	fclose(f);
	std::string v = line; while (!v.empty() && (v.back() == '\n' || v.back() == '\r' || v.back() == ' ')) v.pop_back();
	return v;
}
static bool title_like(const char *s) {   /* PCSA00029: four letters, five digits */
	if (strlen(s) != 9) return false;
	for (int i = 0; i < 4; i++) if (s[i] < 'A' || s[i] > 'Z') return false;
	for (int i = 4; i < 9; i++) if (s[i] < '0' || s[i] > '9') return false;
	return true;
}
static void art_paths(Game &g);
static void count_licences(void);
static void vsync_library(void);
static bool packaged_codbod(const Game &g) {
    const char *build = getenv("ATIV_CODBOD_BIN");
    const char *folder = getenv("RECOMP_FROZEN_BUILD");
    return (g.id == "PCSB00232" || g.id == "PCSE00097" || g.id == "PCSB00213" || g.id == "PCSG00135") && build && *build && folder && *folder &&
           exists(std::string(folder) + "/" + g.base + "_" + build + (g.version == "1.00" ? "_" + g.id + "_100.exe" : (g.id == "PCSE00097" ? "_us.exe" : ".exe")));
}
static bool cascade_edition(const std::string &id) {
    return id=="PCSB00232" || id=="PCSE00097" || id=="PCSB00213" || id=="PCSG00135";
}
static void library_scan(void) {
	count_licences();
	for (auto it = g_tex.begin(); it != g_tex.end();) it = it->second.t ? std::next(it) : g_tex.erase(it);   /* (retry art not found before) */
	std::map<std::string, Game> by;
	std::string packs = g_root + "/packs";
	if (DIR *d = opendir(packs.c_str())) {
		while (dirent *e = readdir(d)) {
			std::string n = e->d_name;
			const std::string path = packs + "/" + n + "/pack.toml";
			if (n.size() != 9 || !title_like(n.c_str()) || !exists(path)) continue;
			const Pack p = pack_read(path);
			Game &g = by[n];
			g.id = n; g.pack = true;
			g.name = pack_value(p, "NAME");
			std::string elf = pack_value(p, "ELF"); if (!elf.empty()) g.elf = elf;
			std::string base = pack_value(p, "BASE"); if (!base.empty()) g.base = base;
			g.versions = p.versions;
			g.update_note = pack_value(p, "UPDATE_NOTE");
			g.region = pack_value(p, "REGION");
			if (pack_value(p, "TIER") == "compatible") g.tier = "compatible";
		}
		closedir(d);
	}
	std::string dumps = g_dump + "/decrypted";
	if (DIR *d = opendir(dumps.c_str())) {
		while (dirent *e = readdir(d)) {
			if (!title_like(e->d_name)) continue;
			std::string w = dumps + "/" + e->d_name;
			if (!exists(w + "/elf")) continue;   /* a scratch or analysis folder, not an imported game */
			Game &g = by[e->d_name]; g.id = e->d_name;
		}
		closedir(d);
	}
	g_games.clear();
	for (auto &kv : by) {
		Game g = kv.second;
		std::string w = dumps + "/" + g.id;
		if (!g.pack) {   /* a game Nativ has no pack for: the one vitarecomp import made from the player's copy (packs.py generate) */
			const Pack p = pack_read(g_dump + "/packs/" + g.id + "/pack.toml");
			g.name = pack_value(p, "NAME");
			std::string elf = pack_value(p, "ELF"); if (!elf.empty()) g.elf = elf;
			std::string base = pack_value(p, "BASE"); if (!base.empty()) g.base = base;
			g.tier = "experimental";
		}
		g.imported = exists(w + "/elf/" + g.elf);
#ifdef _WIN32
		g.built = exists(w + "/recomp/" + g.base + "_host.exe");
#else
		g.built = exists(w + "/recomp/" + g.base + "_host");
#endif
		g.built = g.built || (g.imported && packaged_codbod(g));
		g.version = first_line(w + "/version");
		if (g.version == "unknown") g.tier = "experimental";
		g.unsupported = exists(w + "/unsupported") && !exists(w + "/experimental");
		if (g.imported) art_paths(g);
		if (g.name.empty()) g.name = g.id;
		if (cascade_edition(g.id)) g_games.push_back(g);
	}
	/* a console dump's modules, or a firmware update file's from setup (dump/firmware/<version>/) */
	g_firmware = exists(dumps + "/us/libgxm_es4.suprx.elf"); g_firmware_version.clear();
	std::string fw = g_dump + "/firmware";
	if (DIR *d = opendir(fw.c_str())) {   /* the newest update file installed */
		while (dirent *e = readdir(d))
			if (e->d_name[0] != '.' && exists(fw + "/" + e->d_name + "/os0/us/libgxm_es4.suprx.elf") && std::string(e->d_name) > g_firmware_version) { g_firmware = true; g_firmware_version = e->d_name; }
		closedir(d);
	}
	if (g_firmware && g_firmware_version.empty()) g_firmware_version = "from a console dump";
	vsync_library();
}
/* ---- a card's art, from the copy's own sce_sys: pic0.png (960x544, the game's background picture); else its LiveArea's
 * background (template.xml <livearea-background><image>, 840x500); else its LiveArea gate's start image (280x158).
 * (Nothing of a game ships with Nativ: a game not added yet keeps its typeset placeholder.) */
static std::string read_file(const std::string &path) {
	std::string s; FILE *f = fopen(path.c_str(), "rb"); if (!f) return s;
	char buf[4096]; size_t n; while ((n = fread(buf, 1, sizeof buf, f)) > 0 && s.size() < (1u << 20)) s.append(buf, n);
	fclose(f);
	return s;
}
static std::string tag_text(const std::string &x, const char *tag, size_t from = 0) {   /* the text right after <tag ...>, trimmed */
	size_t a = x.find(tag, from); if (a == std::string::npos) return "";
	a = x.find('>', a); if (a == std::string::npos) return "";
	size_t b = x.find('<', ++a); std::string v = x.substr(a, b == std::string::npos ? std::string::npos : b - a);
	size_t s0 = v.find_first_not_of(" \t\r\n"), s1 = v.find_last_not_of(" \t\r\n");
	return s0 == std::string::npos ? "" : v.substr(s0, s1 - s0 + 1);
}
/* a title's app0 (recomp/fs/app0): a folder link, or on a drive that holds none the folder its app0.link names
 * (vitarecomp's link_dir; io.c host_app0 reads it the same way) */
static std::string app0_dir(const std::string &id) {
	std::string fs = g_dump + "/decrypted/" + id + "/recomp/fs", a = fs + "/app0";
	if (exists(a)) return a;
	std::string t = read_file(fs + "/app0.link");
	t = t.substr(0, t.find_first_of("\r\n"));
	if (t.empty()) return a;
	return t[0] == '/' || t[0] == '\\' || (t.size() > 1 && t[1] == ':') ? t : fs + "/" + t;
}
static void art_paths(Game &g) {
	std::string sys = app0_dir(g.id) + "/sce_sys/", la = sys + "livearea/contents/";
	g.icon = exists(sys + "icon0.png") ? sys + "icon0.png" : "";
	g.cover.clear();
	if (exists(sys + "pic0.png")) { g.cover = sys + "pic0.png"; return; }
	std::string x = read_file(la + "template.xml");
	size_t bg = x.find("<livearea-background");
	for (const std::string &v : {bg == std::string::npos ? std::string() : tag_text(x, "<image", bg), tag_text(x, "<startup-image")})
		if (!v.empty() && v.find('/') == std::string::npos && exists(la + v)) { g.cover = la + v; return; }
}

/* ---- the native file dialogs (SDL3): their callback lands the chosen path in a field */
static std::mutex g_pick_lock;
static std::string *g_pick_target;
static std::string g_pick_result; static bool g_pick_done;
static void SDLCALL picked(void *, const char *const *files, int) {
	std::lock_guard<std::mutex> l(g_pick_lock);
	if (files && files[0]) { g_pick_result = files[0]; g_pick_done = true; }
}
static void pick_file(SDL_Window *w, std::string *target, const SDL_DialogFileFilter *f, int nf) { g_pick_target = target; SDL_ShowOpenFileDialog(picked, nullptr, w, f, nf, nullptr, false); }
static void pick_save_file(SDL_Window *w, std::string *target, const SDL_DialogFileFilter *f, int nf) { g_pick_target = target; SDL_ShowSaveFileDialog(picked, nullptr, w, f, nf, nullptr); }
static void pick_folder(SDL_Window *w, std::string *target) { g_pick_target = target; SDL_ShowOpenFolderDialog(picked, nullptr, w, nullptr, false); }
static void pick_poll(void) {
	std::lock_guard<std::mutex> l(g_pick_lock);
	if (g_pick_done && g_pick_target) *g_pick_target = g_pick_result;
	g_pick_done = false;
}
static bool input_text(const char *label, std::string &s, float w = -1, const char *hint = nullptr) {   /* ImGui::InputText over a std::string */
	char buf[2048]; snprintf(buf, sizeof buf, "%s", s.c_str());
	ImGui::SetNextItemWidth(w);
	bool ch = hint ? ImGui::InputTextWithHint(label, hint, buf, sizeof buf) : ImGui::InputText(label, buf, sizeof buf);
	if (ch) s = buf;
	return ch;
}
static bool path_row(const char *id, std::string &s, const char *hint) {   /* a path field with Browse... beside it: true when Browse is pressed */
	float bw = ImGui::CalcTextSize("Browse…").x + ImGui::GetStyle().FramePadding.x * 2;
	input_text(id, s, -bw - ImGui::GetStyle().ItemSpacing.x, hint);
	ImGui::SameLine();
	ImGui::PushID(id); bool r = ImGui::Button("Browse…"); ImGui::PopID();
	return r;
}

/* ---- the stages, as commands */
static void build_steps(std::vector<Step> &steps, const std::string &id, int group = 0) {   /* analyse, recompile, build: each its own "@@" step */
	steps.push_back(step("Step 1 of 3: analysing the game", vitarecomp({"analyze", id}), group));
	steps.push_back(step("Step 2 of 3: recompiling it to C", vitarecomp({"recompile", id}), group));
	steps.push_back(step("Step 3 of 3: compiling the native program", vitarecomp({"build", id}), group));
	steps.push_back(step("Ready to play", {}, group));
}
static void start_build(const Game &g) { std::vector<Step> s; build_steps(s, g.id); task_start("Building " + g.name, "build", g.id, s); }
static void start_experimental(const Game &g) {   /* a version its pack doesn't play, tried anyway: imported as experimental, then built */
	std::vector<Step> s{step("Checking its version", vitarecomp({"import", g.id, "--experimental"}))};
	build_steps(s, g.id); task_start("Building " + g.name, "build", g.id, s);
}
static bool needs_online_name(const Game &g);   /* (below: an online game, and no name of the player's own yet) */
static std::vector<std::string> codbod_enabled_cheats(const Game &g);
static bool codbod_personal_play(const Game &g) { return (g.id == "PCSB00232" || g.id == "PCSE00097" || g.id == "PCSB00213" || g.id == "PCSG00135") && g_codbod_profile_id != "default"; }
static std::string g_name_game;                  /* the game waiting on the online name prompt (online_name_modal) */
static void start_play_now(const Game &g, const char *prepare = nullptr);
static bool cascade_graphics_env(Step &step, const Game &game);
static void start_play(const Game &g) {
	if (!codbod_personal_play(g) && codbod_enabled_cheats(g).empty() && needs_online_name(g)) { g_name_game = g.id; return; }
	start_play_now(g);
}
static bool vplay_first(const Game &g, const char *prepare);   /* (below: Vita sync's turn before a game starts) */
static void start_play_now(const Game &g, const char *prepare) {   /* (ATIV_LAUNCHER: the game's menu offers "Back to the library"; the launcher comes back to the front when it ends) */
	if (!cascade_edition(g.id) || (g.version!="1.00" && g.version!="1.02")) return;
	if (!prepare) {
		const auto cheats = codbod_enabled_cheats(g);
		if (!cheats.empty()) {
			Step s = step("Starting an offline session with cheats", {python_exe(), "-I", g_root + "/pipeline/codbod_cheats.py"});
			s.argv.insert(s.argv.end(), cheats.begin(), cheats.end());
			s.env = {"ATIV_LAUNCHER=1", std::string("RECOMP_BIN=") + getenv("ATIV_CODBOD_BIN")};
			s.env.push_back("ATIV_CODBOD_PLAYTIME_PROFILE=" + g_codbod_profile_root);
			s.env.push_back("ATIV_CODBOD_EDITION=" + g.id);
			if (!cascade_graphics_env(s,g)) return;
            task_start("Playing " + g.name + " with cheats", "cheat-play", g.id, {s});
			return;
		}
	}
	const bool personal = codbod_personal_play(g);
	if (!personal && !getenv("ATIV_TASK") && vplay_first(g, prepare)) return;
	if (!personal) vsync::set_playing(g.id);
	/* ready first: a build older than these tools (Nativ was updated) is brought up to date before the game starts, so an
	 * update reaches every game; when it's current that's a moment */
	Step r = step("Checking " + g.name + "'s build is up to date", vitarecomp({"ready", g.id}));
	const std::string action = prepare ? "Preparing shaders for " + g.name : "Playing " + g.name;
	const bool cache_only = prepare && getenv("ATIV_TASK");
	Step s = step(prepare ? "Preparing recorded shaders" : "Running " + g.name,
	              cache_only ? vitarecomp({"run", g.id, "1"}) : vitarecomp({"run", g.id}));
	if (cache_only) s.env.push_back("RECOMP_HEADLESS=1");
	if (!prepare && (g.id=="PCSB00232" || g.id=="PCSE00097" || g.id=="PCSB00213" || g.id=="PCSG00135")) s.env.push_back("ATIV_CODBOD_PLAYTIME_PROFILE=" + g_codbod_profile_root);
	s.env.push_back("ATIV_LAUNCHER=1");
	if (personal) s.env.push_back("ATIV_CODBOD_PERSONAL_OFFLINE=1");
	if (prepare) s.env.push_back(std::string("RECOMP_SHADER_PREPARE=") + prepare);
	if (!cascade_graphics_env(s,g)) return;
	if ((g.id == "PCSB00232" || g.id == "PCSE00097" || g.id == "PCSB00213" || g.id == "PCSG00135") && getenv("ATIV_CODBOD_BIN")) {
        std::string label = std::string("RECOMP_BIN=") + getenv("ATIV_CODBOD_BIN");
        s.env.push_back(label);
        if (packaged_codbod(g) ||
            exists(g_dump + "/decrypted/" + g.id + "/recomp/" + g.base + "_" + getenv("ATIV_CODBOD_BIN") + ".exe")) {
            task_start(action, personal ? "profile-play" : "play", g.id, {s});
            return;
        }
        r.env.push_back(label);
    }
    task_start(action, personal ? "profile-play" : "play", g.id, {r, s});
}

/* ---- a controller's L1 / R1 (or Ctrl+Tab, Ctrl+Shift+Tab) step a row of tabs: -1, +1, or 0 -- not while a control is held */
static int tab_step(void) {
	if (ImGui::IsAnyItemActive() || ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel)) return 0;
	const bool ctrl = ImGui::GetIO().KeyCtrl, shift = ImGui::GetIO().KeyShift;
	if (ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false) || (ctrl && shift && ImGui::IsKeyPressed(ImGuiKey_Tab, false))) return -1;
	if (ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false) || (ctrl && !shift && ImGui::IsKeyPressed(ImGuiKey_Tab, false))) return 1;
	return 0;
}
/* a Steam Deck: its firmware names the board (Jupiter, the LCD model; Galileo, the OLED one) */
static bool steam_deck(void) {
	static int v = -1;
	if (v < 0) {
		v = 0;
#ifdef __linux__
		auto first_line = [](const char *path) { std::string s; if (FILE *f = fopen(path, "r")) { char b[64] = {0}; if (fgets(b, sizeof b, f)) s = b; fclose(f); } while (!s.empty() && (s.back() == '\n' || s.back() == ' ')) s.pop_back(); return s; };
		const std::string vendor = first_line("/sys/class/dmi/id/board_vendor"), product = first_line("/sys/class/dmi/id/product_name");
		v = vendor == "Valve" && (product == "Jupiter" || product == "Galileo");
#endif
	}
	return v != 0;
}
/* the first controller's own names for its shoulder buttons: an Xbox pad's, a Switch pad's, or the PlayStation names the
 * games use. A Steam Deck's controls reach us as an Xbox pad through Steam, but its buttons are labelled L1 / R1 and L2 / R2 */
static void shoulder_names(const char **bumpers, const char **triggers) {
	*bumpers = "L1 / R1"; *triggers = "L2 / R2";
	int n = 0; SDL_JoystickID *ids = SDL_GetGamepads(&n);
	if (ids && n > 0 && !steam_deck()) {
		const SDL_GamepadType ty = SDL_GetGamepadTypeForID(ids[0]);
		if (ty == SDL_GAMEPAD_TYPE_XBOX360 || ty == SDL_GAMEPAD_TYPE_XBOXONE) { *bumpers = "LB / RB"; *triggers = "LT / RT"; }
		else if (ty == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO || ty == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR) { *bumpers = "L / R"; *triggers = "ZL / ZR"; }
	}
	SDL_free(ids);
}
static void tab_hint(void) {   /* (shown with a controller connected) */
	if (SDL_HasGamepad()) { const char *b, *t; shoulder_names(&b, &t); ImGui::SameLine(); ImGui::AlignTextToFramePadding(); ImGui::TextDisabled("%s", b); }
}

/* ---- shared pieces of the setup and the dialogs */
static int g_add_kind = 0;   /* 0 a folder to search, 1 a PKG file, 2 a game folder */
static std::string g_add_path, g_add_license, g_fw_path, g_scan_path;

/* "Where's my licence?": a PKG carries none (PSN gives each owner their own, the PKG is the same for everyone); the
 * owner's Vita has it -- a game installed from a PKG keeps it in its folder, sce_sys/package/work.bin; a game bought
 * and installed the usual way gets one written by the NoNpDrm plugin when started, ux0:nonpdrm/license/app/.
 * Searching a folder that holds the licence file finds it by its content id. */
static void center_next_popup(void);
static void licence_help_popup(void) {
	center_next_popup();
	if (!ImGui::BeginPopup("licence_help")) return;
	const float em = ImGui::GetFontSize();
	ImGui::PushTextWrapPos(em * 30);
	ImGui::TextUnformatted("Where's my licence?");
	ui::muted_wrapped("A PKG never carries one: PSN keeps a licence for each owner, and the PKG is the same file for everyone. Your Vita has yours:");
	ImGui::Bullet(); ImGui::TextWrapped("A game installed from its PKG: its folder holds the licence, ux0:app/<title>/sce_sys/package/work.bin. Copy the whole game folder and nothing else is needed.");
	ImGui::Bullet(); ImGui::TextWrapped("A game bought and installed the usual way: with the NoNpDrm plugin on, start the game once. Its licence is then saved as a .rif file in ux0:nonpdrm/license/app/<title>/.");
	ImGui::Bullet(); ImGui::TextWrapped("Copy that file (or the whole ux0:nonpdrm folder) next to your PKG and search the folder: Nativ matches each licence to its game.");
	ui::muted_wrapped("Easiest: Licences, From my Vita… fetches them all at once over Wi-Fi. Nativ keeps your licences on this computer only.");
	ImGui::PopTextWrapPos();
	ImGui::EndPopup();
}
static void licence_help_link(void) { if (ImGui::TextLink("Where's my licence?")) ImGui::OpenPopup("licence_help"); licence_help_popup(); }

/* ---- the player's licences: how many are kept, and three ways in -- the Vita itself (VitaShell's FTP), a folder (a
 * copied ux0:nonpdrm, licence files kept anywhere), a Vita3K install's -- each once; a folder search keeps the ones it
 * finds too. Fetched or imported, every later PKG, update and add-on of those games is added without asking. */
static int g_licences;   /* kept, counted at each library scan */
static std::string g_vita_addr, g_lic_folder;
static bool g_open_vita_popup;   /* (ATIV_SHOT_UI=add:vita: the popup open in a screenshot) */
static std::string vita3k_licences(void) {   /* Vita3K's ux0/license where it keeps it by default (SDL's pref path Vita3K/Vita3K), "" none */
	const char *home = getenv("HOME"), *appdata = getenv("APPDATA"), *xdg = getenv("XDG_DATA_HOME");
	std::vector<std::string> bases;
	if (home) { bases.push_back(std::string(home) + "/Library/Application Support/Vita3K/Vita3K"); bases.push_back((xdg ? std::string(xdg) : std::string(home) + "/.local/share") + "/Vita3K/Vita3K"); }
	if (appdata) bases.push_back(std::string(appdata) + "/Vita3K/Vita3K");
	for (const std::string &b : bases) for (const char *sub : {"/ux0/license", "/fs/ux0/license"}) if (exists(b + sub)) return b + sub;
	return "";
}
static void count_licences(void) {
	g_licences = 0;
	if (DIR *d = opendir((g_dump + "/licenses").c_str())) { while (dirent *e = readdir(d)) { size_t n = strlen(e->d_name); g_licences += n > 4 && !strcmp(e->d_name + n - 4, ".rif"); } closedir(d); }
}
static void center_next_popup(void) { const ImGuiViewport *vp = ImGui::GetMainViewport(); ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y * 0.5f), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f)); }
static void vita_licences_popup(void) {
	center_next_popup();
	if (!ImGui::BeginPopup("vita_licences")) return;
	const float em = ImGui::GetFontSize();
	ImGui::PushTextWrapPos(em * 28);
	ImGui::TextUnformatted("Get your licences from your Vita");
	ui::muted_wrapped("Your Vita and this computer on the same network. Nativ reads only licence files, nothing else.");
	ImGui::TextWrapped("1. On the Vita, open VitaShell and press SELECT. It shows an address like ftp://192.168.0.50:1337.");
	ImGui::TextWrapped("2. Type that address here:");
	if (g_vita_addr.empty()) g_vita_addr = g_prefs["vita_address"];
	input_text("##vaddr", g_vita_addr, em * 16, "192.168.0.50:1337");
	ImGui::SameLine();
	ImGui::BeginDisabled(g_vita_addr.empty() || g_task.running);
	if (ui::primary_button("Get licences")) {
		std::string a = g_vita_addr; if (a.rfind("ftp://", 0) == 0) a = a.substr(6); while (!a.empty() && a.back() == '/') a.pop_back();
		prefs_set("vita_address", a);
		task_start("Getting licences from the Vita", "licences", "", {step("Reading the Vita", vitarecomp({"licenses", "vita", a}))});
		ImGui::CloseCurrentPopup();
	}
	ImGui::EndDisabled();
	ui::muted_wrapped("A game bought and installed the usual way has a licence only the Vita can use: start it once with the NoNpDrm plugin on, then get licences again.");
	ImGui::PopTextWrapPos();
	ImGui::EndPopup();
}
static void licences_row(SDL_Window *win) {
	ImGui::PushID("licences");
	ui::dot(g_licences ? ui::ready : ui::border);
	ImGui::Text("Licences: %d kept", g_licences); ImGui::SameLine();
	ImGui::BeginDisabled(g_task.running);
	if (ImGui::SmallButton("From my Vita…") || g_open_vita_popup) { ImGui::OpenPopup("vita_licences"); g_open_vita_popup = false; }
	ImGui::SameLine(); if (ImGui::SmallButton("From a folder…")) { g_lic_folder.clear(); pick_folder(win, &g_lic_folder); }
	std::string v3k = vita3k_licences();
	if (!v3k.empty()) { ImGui::SameLine(); if (ImGui::SmallButton("From Vita3K")) task_start("Importing Vita3K's licences", "licences", "", {step("", vitarecomp({"licenses", "vita3k", v3k}))}); }
	ImGui::EndDisabled();
	if (!g_lic_folder.empty() && !g_task.running) {   /* (a folder picked: its licences in) */
		task_start("Importing licences", "licences", "", {step("", vitarecomp({"licenses", "import", g_lic_folder}))});
		g_lic_folder.clear();
	}
	vita_licences_popup();
	ImGui::PopID();
}

/* a folder search's finds (vitarecomp scan: pipeline/packs.py's rows) -- games, updates, add-ons, firmware files, each
 * with what its game pack says of that version -- picked for adding in one go */
struct Found { std::string kind, form, id, version, status, licence, name, path, licence_file, content_id, note; bool pick = false; };
/* the player's licences, kept once (pipeline/licenses.py: <dump>/licenses/<content id>.rif): add finds a copy's
 * there by itself, so a row whose licence is kept -- by this search, or fetched from the Vita meanwhile -- is ready */
static std::string kept_licence(const std::string &cid) { std::string p = g_dump + "/licenses/" + cid + ".rif"; return !cid.empty() && cid != "-" && exists(p) ? p : ""; }
static std::vector<Found> g_found;
static bool g_found_ready;   /* a search finished: its rows (maybe none) are in g_found */
static std::string scan_file(void) { std::string d = pref_dir(); return d.empty() ? g_dump + "/.scan.tsv" : d + "scan.tsv"; }
static bool playable_status(const std::string &st) { return st == "recommended" || st == "supported" || st == "check"; }
static void scan_load(const std::string &path) {
	g_found.clear(); g_found_ready = true;
	FILE *f = fopen(path.c_str(), "r"); if (!f) return;
	char line[4096];
	while (fgets(line, sizeof line, f)) {
		std::vector<std::string> c(1);
		for (const char *q = line; *q && *q != '\n' && *q != '\r'; q++) { if (*q == '\t') c.emplace_back(); else c.back() += *q; }
		if (c.size() < 8) continue;
		Found x; x.kind = c[0]; x.form = c[1]; x.id = c[2]; x.version = c[3]; x.status = c[4]; x.licence = c[5]; x.name = c[6]; x.path = c[7];
		if (c.size() > 8) x.licence_file = c[8];   /* (licence "file": a kept one, or one found elsewhere in the folder) */
		if (c.size() > 9) x.content_id = c[9];
		if (c.size() > 10) x.note = c[10];   /* (a copy Nativ can't play as it is: which release and version it does) */
		/* picked to start with: what plays and needs nothing typed in; the firmware when none is installed (the newest file) */
		if (x.kind == "game" || x.kind == "update") {
			bool dup = false; for (const Found &y : g_found) dup |= y.pick && y.kind == x.kind && y.id == x.id;
			x.pick = !dup && playable_status(x.status);   /* (one still needing its licence is ticked, its field showing; it's added once it has one) */
		} else if (x.kind == "firmware" && x.status == "firmware" && !g_firmware) {
			for (Found &y : g_found) if (y.kind == "firmware") y.pick = false;   /* (rows come sorted by version) */
			x.pick = true;
		}
		g_found.push_back(x);
	}
	fclose(f);
}
static bool found_ready(const Found &x) {   /* it has what adding it needs */
	if (x.kind == "firmware") return true;
	if (!kept_licence(x.content_id).empty()) return true;
	if (x.licence == "rif" || (x.kind == "game" && x.licence == "no")) return !x.licence_file.empty();
	if (x.kind == "update" && x.licence == "no") {   /* it decrypts with its game's licence: the game is being added with one */
		for (const Found &y : g_found) if (y.pick && y.kind == "game" && y.id == x.id && found_ready(y)) return true;
		return false;
	}
	return true;
}
static std::vector<Step> found_steps(int *n, std::vector<std::string> *titles) {   /* the firmware first, then per game: the game and its update kept, imported, built once */
	std::vector<Step> steps;   /* (each its own group: one failing doesn't stop the rest) */
	int group = 0;
	*n = 0;
	for (const Found &x : g_found)
		if (x.pick && x.kind == "firmware") { steps.push_back(step("Installing the firmware " + x.version, vitarecomp({"firmware", x.path}), ++group)); ++*n; break; }
	std::vector<std::string> ids;
	for (const Found &x : g_found) if (x.pick && (x.kind == "game" || x.kind == "update") && std::find(ids.begin(), ids.end(), x.id) == ids.end()) ids.push_back(x.id);
	if (titles) *titles = ids;
	for (const std::string &id : ids) {
		std::vector<const Found *> items;
		for (const char *k : {"game", "update"})
			for (const Found &x : g_found) if (x.pick && x.id == id && x.kind == k && found_ready(x)) { items.push_back(&x); break; }
		if (items.empty()) continue;
		/* a game Nativ doesn't play as it is (no pack, another region's release, a version its pack doesn't know) builds only
		 * once the player has said they'll try experimental games (experimental_ok, search_form's tick) */
		bool exp = false, unknown = false;
		for (const Found &x : g_found) if (x.pick && x.id == id) { exp |= x.status == "nopack" || x.status == "otherregion" || x.status == "unsupported"; unknown |= x.status == "unsupported"; }
		const bool pack = !exp || g_prefs["experimental_ok"] == "1";
		++group;
		for (const Found *xp : items) {
			const Found &x = *xp;
			std::vector<std::string> argv = vitarecomp({"add", x.path});
			if (!x.licence_file.empty()) argv.insert(argv.end(), {"--license", x.licence_file});
			argv.push_back("--no-build");
			steps.push_back(step(x.kind == "update" ? "Adding its update " + x.version : "Adding " + x.name + " " + x.version, argv, group));
			++*n;
		}
		steps.push_back(step("Checking its version", unknown && pack ? vitarecomp({"import", id, "--experimental"}) : vitarecomp({"import", id}), group));   /* (the game with its update layered over it) */
		if (pack) build_steps(steps, id, group);
	}
	return steps;
}
static void found_status(const Found &x) {   /* what its game pack says of it, as a dot and a line */
	struct S { const char *key, *text; int tone; };   /* tone: 0 good, 1 a caution, 2 neutral */
	static const S st[] = {
		{"recommended", "Recommended version", 0}, {"supported", "Supported version", 0}, {"check", "Checked against its game pack when added", 2},
		{"unsupported", "This version isn't supported yet: experimental", 1}, {"nopack", "Not supported yet: experimental", 1},
		{"otherregion", "This region's release isn't supported yet: experimental", 1},
		{"added", "Already in your library", 2}, {"licensed", "Nothing to add: the game gets its add-ons", 2},
		{"installed", "Already installed", 2}, {"firmware", "Not installed yet", 0}};
	for (const S &e : st) if (x.status == e.key) {
		ui::dot(e.tone == 0 ? ui::ready : e.tone == 1 ? ui::warn : ui::border);
		ImGui::TextDisabled("%s", e.text);
		if (!x.note.empty()) { ImGui::PushTextWrapPos(0.0f); ImGui::PushStyleColor(ImGuiCol_Text, ui::muted); ImGui::TextWrapped("%s.", x.note.c_str()); ImGui::PopStyleColor(); ImGui::PopTextWrapPos(); }
		return;
	}
	ui::dot(ui::border); ImGui::TextDisabled("%s", x.status.c_str());
}
static void found_list(void) {
	const float em = ImGui::GetFontSize();
	if (g_found.empty()) { ui::muted_wrapped("Nothing found there: no game or update folders (with sce_sys/param.sfo), PKGs or firmware update files (.PUP)."); return; }
	float row_h = ImGui::GetTextLineHeightWithSpacing() * 3.2f;
	ImGui::BeginChild("found", ImVec2(0, std::min(em * 17.0f, row_h * g_found.size() + em)), ImGuiChildFlags_Borders);
	for (size_t i = 0; i < g_found.size(); i++) {
		Found &x = g_found[i];
		ImGui::PushID((int)i);
		if (i) ImGui::Separator();
		bool can = x.kind == "game" || x.kind == "update" || (x.kind == "firmware" && x.status == "firmware");
		ImGui::BeginDisabled(!can || g_task.running);
		if (ImGui::Checkbox("##pick", &x.pick) && x.pick)   /* one copy of a game (or of its update) at a time */
			for (Found &y : g_found) if (&y != &x && y.kind == x.kind && y.id == x.id && x.kind != "firmware") y.pick = false;
		ImGui::EndDisabled();
		ImGui::SameLine();
		ImGui::BeginGroup();
		const char *kind = x.kind == "game" ? "Game" : x.kind == "update" ? "Update" : x.kind == "addon" ? "Add-on" : "Firmware file";
		ImGui::TextUnformatted(x.name.c_str()); ImGui::SameLine();
		ImGui::TextDisabled("%s%s%s%s", kind, x.version.empty() ? "" : " ", x.version.c_str(), x.form == "pkg" ? " (PKG)" : "");
		found_status(x);
		if (x.pick && (x.licence == "rif" || (x.kind == "game" && x.licence == "no")) && kept_licence(x.content_id).empty()) {
			ui::dot(ui::warn); ImGui::TextDisabled("Needs its licence file (.rif or work.bin).");
			licence_help_link();
			if (path_row("##licfile", x.licence_file, "Its licence file (.rif or work.bin)")) pick_file(nullptr, &x.licence_file, nullptr, 0);
		} else if (x.pick && x.kind == "update" && x.licence == "no" && !found_ready(x)) {
			ui::dot(ui::warn); ImGui::TextDisabled("Add its game too: an update decrypts with its game's licence");
		}
		ImGui::PushFont(nullptr, em * 0.85f); ImGui::PushStyleColor(ImGuiCol_Text, ui::muted);
		ImGui::TextUnformatted(x.path.c_str());
		if (!kept_licence(x.content_id).empty() && (x.kind == "game" || x.kind == "update")) ImGui::TextUnformatted("Licence: kept");
		else if (x.licence == "file") ImGui::Text("Licence: %s", x.licence_file.c_str());
		ImGui::PopStyleColor(); ImGui::PopFont();
		ImGui::EndGroup();
		ImGui::PopID();
	}
	ImGui::EndChild();
}
static bool search_form(SDL_Window *win) {   /* a folder searched for games, updates and the firmware file; true when adding started */
	ui::muted_wrapped("A folder to look through, every subfolder too: a copy of your Vita's ux0: (its app, patch and addcont folders) or a downloads folder. Games, their updates and the firmware file are found and checked against the game packs, which play the games' US releases at the versions listed.");
	ImGui::Spacing();
	if (path_row("##scanpath", g_scan_path, "Choose a folder to search")) pick_folder(win, &g_scan_path);
	const bool searching = g_task.running && g_task.kind == "scan";
	ImGui::BeginDisabled(g_scan_path.empty() || g_task.running);
	bool go = g_found_ready ? ImGui::Button("Search again") : ui::primary_button("Search");
	ImGui::EndDisabled();
	if (go) { g_found.clear(); g_found_ready = false; task_start("Searching a folder", "scan", "", {step("Searching", vitarecomp({"scan", g_scan_path, "--import-licences", "--out", scan_file()}))}); }
	if (searching) { ImGui::SameLine(); ui::spinner(ui::accent); ImGui::TextDisabled("Searching…"); }
	if (!g_found_ready) return false;
	ImGui::Spacing();
	found_list();
	int n = 0; std::vector<std::string> titles; std::vector<Step> steps = found_steps(&n, &titles);
	ImGui::Spacing();
	{	/* a game Nativ doesn't play as it is, picked: built only once the player says they'll try experimental games (kept) */
		bool exp = false;
		for (const Found &x : g_found) exp |= x.pick && (x.status == "nopack" || x.status == "otherregion" || x.status == "unsupported");
		if (exp) {
			bool ok = g_prefs["experimental_ok"] == "1";
			if (ImGui::Checkbox("Build experimental games too", &ok)) { prefs_set("experimental_ok", ok ? "1" : "0"); steps = found_steps(&n, &titles); }
			ui::muted_wrapped("A game Nativ doesn't support yet is built from your copy with no game-specific work: it may not start or may crash, and it comes with no support. Unticked, it is only added.");
			ImGui::Spacing();
		}
	}
	ImGui::BeginDisabled(n == 0 || g_task.running);
	std::string label = n ? "Add " + std::to_string(n) + (n == 1 ? " item" : " items") : "Add";
	bool started = ui::primary_button(label.c_str());
	ImGui::EndDisabled();
	int waiting = 0; for (const Found &x : g_found) waiting += x.pick && (x.kind == "game" || x.kind == "update") && !found_ready(x);
	if (waiting) { ImGui::SameLine(); ImGui::TextDisabled("%d waiting for a licence", waiting); }
	if (started) {
		task_start(n == 1 ? "Adding from the folder" : "Adding " + std::to_string(n) + " items", "add", "", steps);
		g_task.games = titles;   /* (their cards show the chain's step) */
		g_found.clear(); g_found_ready = false;
	}
	return started;
}
static bool add_form(SDL_Window *win) {   /* a player's own copy -> decrypted, imported, analysed, recompiled, built; true when started */
	static const char *const kinds[] = {"Search a folder", "A PKG file", "A game folder"};
	ui::segmented(kinds, 3, &g_add_kind); tab_hint();
	g_add_kind = (g_add_kind + tab_step() + 3) % 3;
	ImGui::Dummy(ImVec2(0, ImGui::GetFontSize() * 0.15f));
	if (g_add_kind == 0) return search_form(win);
	const bool pkg_kind = g_add_kind == 1;
	ui::muted_wrapped(pkg_kind ? "The .pkg of a game you own, with its licence file: the .rif from your Vita. Or its update's PKG, once the game is added (it uses the game's licence)."
	                           : "A game folder copied from your Vita (ux0:app/<title>: it carries its licence, sce_sys/package/work.bin), or one already decrypted; or its update (ux0:patch/<title>), once the game is added.");
	licence_help_link();
	ImGui::Spacing();
	if (path_row("##addpath", g_add_path, pkg_kind ? "Choose the .pkg file" : "Choose the game folder")) {
		static const SDL_DialogFileFilter pkg[] = {{"PS Vita package", "pkg"}};
		if (pkg_kind) pick_file(win, &g_add_path, pkg, 1); else pick_folder(win, &g_add_path);
	}
	if (path_row("##lic", g_add_license, pkg_kind ? "Its licence file (.rif or work.bin)" : "Its licence file, if the folder has none (.rif or work.bin)")) pick_file(win, &g_add_license, nullptr, 0);
	ImGui::Spacing();
	bool started = false;
	ImGui::BeginDisabled(g_add_path.empty() || g_task.running);
	if (ui::primary_button("Add this game")) {
		std::vector<std::string> argv = vitarecomp({"add", g_add_path});
		if (!g_add_license.empty()) argv.insert(argv.end(), {"--license", g_add_license});
		task_start("Adding a game", "add", "", {step("Decrypting and importing your copy", argv), step("Added")});
		g_add_path.clear(); g_add_license.clear();
		started = true;
	}
	ImGui::EndDisabled();
	ui::muted_wrapped("A game Nativ doesn't support yet is built as an experimental one: it may not start or may crash, and it comes with no support.");
	return started;
}
static void task_line(void) {   /* the running task, inline: spinner, its step, Cancel; or the last failure */
	if (g_task.running) {
		ui::spinner(ui::accent);
		ImGui::TextUnformatted(g_task.name.c_str()); ImGui::SameLine(); ImGui::TextDisabled("%s", task_status().c_str());
	} else if (!g_failed.empty()) {
		ui::dot(ui::error); ImGui::TextColored(ui::error, "%s didn’t finish.", g_failed.c_str()); ImGui::SameLine();
		if (ImGui::TextLink("Show the log")) g_drawer = true;
	}
}

/* ---- settings (runtime/core/settings.h): the shared file every game reads -- display, controls, sound, online ID -- beside this
 * launcher's own files, and each game's own (its options, and where it keeps a value of its own). A game reads its own
 * file first, then the shared one; a change in any game's menu changes the shared file. The launcher's Settings page
 * edits the shared file, a card's Game settings its game's. Each change is read-modify-written at once (a running game
 * merges its own changes the same way). */
struct Ini { std::vector<std::pair<std::string, std::string>> kv; };
static void ini_set(Ini &x, const std::string &key, const std::string &value);
static Ini ini_load(const std::string &path) {
	Ini x; FILE *f = fopen(path.c_str(), "r"); if (!f) return x;
	char line[512];
	while (fgets(line, sizeof line, f)) {
		std::string l = line; size_t eq = l.find('=');
		size_t b = l.find_first_not_of(" \t"); if (b == std::string::npos || l[b] == '#' || l[b] == ';' || eq == std::string::npos) continue;
		auto trim = [](std::string v) { size_t a = v.find_first_not_of(" \t\r\n"), e = v.find_last_not_of(" \t\r\n"); return a == std::string::npos ? std::string() : v.substr(a, e - a + 1); };
		ini_set(x, trim(l.substr(0, eq)), trim(l.substr(eq + 1)));
	}
	fclose(f);
	return x;
}
static const std::string *ini_find(const Ini &x, const std::string &k) { for (auto &e : x.kv) if (e.first == k) return &e.second; return nullptr; }
static void ini_set(Ini &x, const std::string &k, const std::string &v) { for (auto &e : x.kv) if (e.first == k) { e.second = v; return; } x.kv.push_back({k, v}); }
static void ini_erase(Ini &x, const std::string &k) { x.kv.erase(std::remove_if(x.kv.begin(), x.kv.end(), [&](const std::pair<std::string, std::string> &e) { return e.first == k; }), x.kv.end()); }
static bool ini_save(const Ini &x, const std::string &path, const char *header) {
	std::string tmp = path + ".tmp"; FILE *f = fopen(tmp.c_str(), "w"); if (!f) return false;
	fprintf(f, "%s\n", header);
	for (auto &e : x.kv) fprintf(f, "%s = %s\n", e.first.c_str(), e.second.c_str());
	if (fclose(f) == 0) {
#ifdef _WIN32
		return MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) != 0;   /* (rename refuses an existing file on Windows) */
#else
		return rename(tmp.c_str(), path.c_str()) == 0;
#endif
	}
    return false;
}
static const char *const SHARED_HEADER = "# Project Nativ's settings for every game (the launcher's Settings, and each game's menu; runtime/core/settings.h)";
static const char *const GAME_HEADER = "# vitarecomp settings for this game: its own options, and where it differs from the shared settings (runtime/core/settings.h)";
static bool binding_key(const std::string &key) { return key.rfind("bind_", 0) == 0 || key.rfind("padbind_", 0) == 0; }
static bool game_key(const std::string &k) {   /* (settings.c's game_key: kept in the game's own file) */
	if (k.rfind("codbod_hud_", 0) == 0 || k.rfind("codbod_display_", 0) == 0 ||
	    k.rfind("codbod_qol_", 0) == 0 || k.rfind("codbod_cheat_", 0) == 0) return true;
	for (const char *g : {"fov", "view_distance", "scenery_detail", "character_detail", "qte_time", "private_server", "net_redirect", "menu_hint_shown", "controller_layout", "game_language", "bindings_own", "codbod_frame_rate", "codbod_menu_cursor", CODBOD_FOV_KEY, CODBOD_KILL_MARKER_KEY, CODBOD_MOUSE_FIRE_KEY, CODBOD_MOUSE_AIM_KEY}) if (k == g) return true;
	return false;
}
/* the shared keys' defaults where a game reads no value (runtime/core/settings.h; the consumers' own) */
static const char *setting_default(const std::string &k) {
	static const std::pair<const char *, const char *> d[] = {{"render_scale", "1"}, {"fullscreen", "0"}, {"aspect_ratio", "native"}, {"hud_layout", "edges"},
		{"aspect", "fit"}, {"frame_rate", "30"}, {"post_aa", "1"}, {"sharpen", "0.35"}, {"frame_gen", "0"}, {"anisotropy", "16"}, {"shadow_filter", "1"}, {"full_res_world", "1"},
		{"ssao", "1"}, {"ssao_strength", "1"}, {"osd", "0"}, {"input_mode", "auto"}, {"mouse_look", "1"}, {"raw_look", "1"}, {"mouse_sens", "1"},
		{"mouse_invert", "0"}, {"shoulder_buttons", "triggers"}, {"touch_cursor_speed", "1"}, {"gyro", "1"}, {"gyro_pose", "upright"}, {"gyro_sens", "1"}, {"volume", "1"}, {"online_id", ""}, {"online", "1"},
		{"camera", "light"}, {"save_dialog", "ask"}, {"audio_sync_trim_ms", "0"}, {"audio_buffers", "1"}};
	for (auto &e : d) if (k == e.first) return e.second;
	return nullptr;
}
/* keys only some games read (an online one, a camera one, one with ambient occlusion): a game without the key never chose */
static bool some_games_key(const std::string &k) { return k == "online_id" || k == "online" || k == "np_account_id" || k == "np_age" || k == "camera" || k == "ssao" || k == "ssao_strength"; }
static std::string shared_path(void) {
	if (g_codbod_profile_id != "default") return g_codbod_profile_root + "/launcher/settings.ini";
	const std::string d = pref_dir();
	return d.empty() ? "" : d + "settings.ini";
}
static std::string game_settings_path(const std::string &id) {
	if (id == "PCSB00232" || id == "PCSE00097" || id == "PCSB00213" || id == "PCSG00135") {
		const char *isolated = getenv("RECOMP_SETTINGS");
		if (isolated && *isolated) return isolated;
	}
	return g_dump + "/decrypted/" + id + "/recomp/settings.ini";
}
static bool codbod_cheats_available(const Game &g) {
	const char *enabled = getenv("ATIV_CODBOD_CHEATS");
	return g.imported && g.built && enabled && !strcmp(enabled, "1") && packaged_codbod(g) &&
	       exists(g_root + "/pipeline/codbod_cheats.py");
}
static std::vector<std::string> codbod_enabled_cheats(const Game &g) {
	std::vector<std::string> selected;
	if (!codbod_cheats_available(g)) return selected;
	const auto ini = ini_load(game_settings_path(g.id));
	for (const auto &option : codbod_cheat_ui::options) {
        if (option.section != codbod_cheat_ui::Section::Gameplay)
            continue;
		const auto *value = ini_find(ini, option.key);
		if (value && *value == "1") selected.emplace_back(option.key + (sizeof("codbod_cheat_") - 1));
	}
	return selected;
}
static std::string codbod_profile_env(const char *key) {
	const char *value = getenv(key);
	return value ? value : "";
}
static bool valid_codbod_profile_id(const std::string &id) {
	return id.size() == 32 && id.find_first_not_of("0123456789abcdef") == std::string::npos;
}
static std::string codbod_profile_line(const std::string &path) {
	const std::string value = read_file(path);
	return value.substr(0, value.find_first_of("\r\n"));
}
static bool codbod_profiles_available() {
	return !codbod_profile_env("ATIV_CODBOD_PROFILE_STORE").empty() &&
	       !codbod_profile_env("ATIV_CODBOD_LEGACY_PROFILE").empty() &&
	       exists(g_root + "/pipeline/codbod_profiles.py");
}
static bool codbod_named_profile(const std::string &store,const std::string &id) {
    if (!valid_codbod_profile_id(id)) return false;
    const auto path=store+"/"+id;
    return exists(path+"/profile-name.txt") && exists(path+"/settings.ini") && exists(path+"/fs/app0.link");
}
static std::vector<CodBodProfileChoice> codbod_profile_choices(bool use_default_label = true);

static void refresh_codbod_profile() {
    if (!codbod_profiles_available()) return;
    const auto store=codbod_profile_env("ATIV_CODBOD_PROFILE_STORE");
    auto id=codbod_profile_line(store+"/active.txt");
    if (!codbod_named_profile(store,id)) {
        const auto choices=codbod_profile_choices();
        id=choices.empty() ? "default" : choices.front().id;
    }
    g_codbod_profile_id=id;
    g_codbod_profile_root=id=="default" ? codbod_profile_env("ATIV_CODBOD_LEGACY_PROFILE") : store+"/"+id;
	static const std::string fallback_username = codbod_profile_env("RECOMP_USERNAME");
	const std::string profile_name = codbod_profile_line(g_codbod_profile_root + "/profile-name.txt");
	std::string username = profile_name.empty() ? fallback_username : profile_name;
	// The Vita system parameter accepts up to 16 bytes, including names imported from older profiles.
	if (username.size() > 16) {
		size_t end = 16;
		while (end && (static_cast<unsigned char>(username[end]) & 0xC0) == 0x80) --end;
		username.resize(end);
	}
	set_env("RECOMP_USERNAME", username.empty() ? "Player" : username);
	set_env("RECOMP_FS", g_codbod_profile_root + "/fs");
	set_env("RECOMP_SETTINGS", g_codbod_profile_root + "/settings.ini");
	set_env("RECOMP_SETTINGS_SHARED", shared_path());
	++g_codbod_profile_revision;
}
static std::vector<CodBodProfileChoice> codbod_profile_choices(bool use_default_label) {
	const auto store = codbod_profile_env("ATIV_CODBOD_PROFILE_STORE");
	std::vector<CodBodProfileChoice> choices;
	if (DIR *directory = opendir(store.c_str())) {
		while (const dirent *entry = readdir(directory)) {
			const std::string id = entry->d_name;
			if (!codbod_named_profile(store,id)) continue;
			const auto name = codbod_profile_line(store + "/" + id + "/profile-name.txt");
			if (!name.empty() && name.size() <= 48) choices.push_back({id, name});
		}
		closedir(directory);
	}
	std::sort(choices.begin(), choices.end(), [](const auto &a, const auto &b) { return a.name < b.name; });
	const auto default_name = codbod_profile_line(codbod_profile_env("ATIV_CODBOD_LEGACY_PROFILE") + "/profile-name.txt");
	if (!exists(store+"/default-deleted") || choices.empty())
		choices.insert(choices.begin(), {"default", use_default_label && default_name.empty() ? "Default" : default_name});
	return choices;
}
static bool start_codbod_profile_task(const std::string &verb, const std::string &value) {
	if (!codbod_profiles_available() || g_task.running || value.empty()) return false;
	const std::string store = codbod_profile_env("ATIV_CODBOD_PROFILE_STORE");
	std::vector<std::string> command{python_exe(), "-I", g_root + "/pipeline/codbod_profiles.py", verb};
	if (verb == "create") command.insert(command.end(), {store, g_codbod_profile_root, value});
	else if (verb == "import") command.insert(command.end(), {store, codbod_profile_env("ATIV_CODBOD_LEGACY_PROFILE"), value});
	else if (verb == "activate") command.insert(command.end(), {store, value});
	else if (verb == "export") command.insert(command.end(), {g_codbod_profile_root, value});
	else if (verb == "rename" || verb == "reset" || verb == "delete") {
		command.insert(command.end(), {store, codbod_profile_env("ATIV_CODBOD_LEGACY_PROFILE"), g_codbod_profile_id});
		if (verb == "rename") command.push_back(value);
	}
	else return false;
	task_start("Profile " + verb, "profile", "", {step("Profile " + verb, std::move(command))});
	return true;
}
static bool codbod_preferred_russian(const Ini &ini) {
	static const bool local_russian = [] {
		int count = 0;
		SDL_Locale **locales = SDL_GetPreferredLocales(&count);
		const bool russian = locales && count > 0 && !strcmp(locales[0]->language, "ru");
		SDL_free(locales);
		return russian;
	}();
	const auto *stored_language = ini_find(ini, "game_language");
	const char *forced_language = getenv("RECOMP_GAME_LANGUAGE");
	const std::string preference = forced_language && *forced_language
		? forced_language : stored_language ? *stored_language : "auto";
	return preference == "russian" || (preference == "auto" && local_russian);
}
static std::string fmt_g(double v) { char b[32]; snprintf(b, sizeof b, "%g", v); return b; }

/* the starting point on a new machine: the look most players want from a PC version -- fullscreen, sharp for this display,
 * the full width of the screen, 60 fps, the mouse aiming 1:1, softer shadows (the games' own menus, and Settings, change it).
 * A Steam Deck starts lighter: 1x (its 1280x800 screen is near it), 30 fps as on the Vita, the default shadows */
static int recommended_scale(void) {
	if (steam_deck()) return 1;
	const SDL_DisplayMode *m = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());
	float h = m ? m->h * (m->pixel_density > 0 ? m->pixel_density : 1.0f) : 1080;
	int k = (int)lroundf(h / 544.0f); return k < 2 ? 2 : k > 4 ? 4 : k;
}
static void recommended_into(Ini &x) {
	ini_set(x, "fullscreen", "1"); ini_set(x, "render_scale", std::to_string(recommended_scale())); ini_set(x, "aspect_ratio", "window");
	ini_set(x, "frame_rate", steam_deck() ? "30" : "60"); ini_set(x, "raw_look", "1"); ini_set(x, "shadow_filter", steam_deck() ? "1" : "2");
}
/* once, when there is no shared file yet: it starts as what this library's games agree on (each key: the value most of
 * their files hold; a tie, the most recently changed file's), or the recommended set on a new install. Then, every
 * start, a game's file drops a shared key holding the same value as the shared file -- no change in what it plays with,
 * and what's left in it is what differs (its Game settings list those) */
static void settings_migrate(void) {
	std::string sp = shared_path(); if (sp.empty()) return;
	struct F { std::string path; Ini x; time_t mtime; };
	std::vector<F> files;
	if (DIR *d = opendir((g_dump + "/decrypted").c_str())) {
		while (dirent *e = readdir(d)) {
			if (e->d_name[0] == '.') continue;
			std::string p = g_dump + "/decrypted/" + e->d_name + "/recomp/settings.ini"; struct stat st;
			if (stat(p.c_str(), &st) == 0) files.push_back({p, ini_load(p), st.st_mtime});
		}
		closedir(d);
	}
	/* (a shared file holding only np_* keys is a game's account record -- a game ran before the launcher ever did -- not
	 * anyone's choices: it starts like a new one, those keys kept) */
	Ini before = exists(sp) ? ini_load(sp) : Ini();
	bool chosen = false; for (auto &e : before.kv) chosen |= e.first.rfind("np_", 0) != 0;
	if (!chosen) {
		/* a game whose file lacks a key plays with its default: a vote for leaving the key out (but for keys only some
		 * games read) -- so one game's choice stays that game's, and what most games chose becomes everyone's */
		Ini sh; std::map<std::string, std::map<std::string, std::pair<int, time_t>>> votes;
		const std::string ABSENT = std::string("\x01") + "absent";
		for (const F &f : files) for (auto &e : f.x.kv) if (!game_key(e.first) && !binding_key(e.first)) {
			auto &v = votes[e.first][e.second]; v.first++; if (f.mtime > v.second) v.second = f.mtime;
		}
		for (auto &k : votes) if (!some_games_key(k.first))
			for (const F &f : files) if (!ini_find(f.x, k.first)) { auto &v = k.second[ABSENT]; v.first++; if (f.mtime > v.second) v.second = f.mtime; }
		for (auto &k : votes) {
			const std::string *best = nullptr; std::pair<int, time_t> bv{0, 0};
			for (auto &v : k.second) if (v.second > bv) { bv = v.second; best = &v.first; }
			if (best && *best != ABSENT) ini_set(sh, k.first, *best);
		}
		bool voted = false; for (auto &k : votes) voted |= k.first.rfind("np_", 0) != 0;   /* (account keys alone: no one's choices) */
		if (!voted) recommended_into(sh);
		for (auto &e : before.kv) ini_set(sh, e.first, e.second);
		ini_save(sh, sp, SHARED_HEADER);
		fprintf(stderr, "settings: the shared file started %s (%s)\n", !voted ? "with the recommended set" : "from this library's games", sp.c_str());
	}
	Ini sh = ini_load(sp);
	for (F &f : files) {
		size_t before = f.x.kv.size();
		const std::string *binds_own = ini_find(f.x, "bindings_own");
		const bool keep_bindings = binds_own && atoi(binds_own->c_str()) != 0;
		f.x.kv.erase(std::remove_if(f.x.kv.begin(), f.x.kv.end(), [&](const std::pair<std::string, std::string> &e) {
			if (game_key(e.first) || (keep_bindings && binding_key(e.first))) return false;
			const std::string *v = ini_find(sh, e.first); const char *d = setting_default(e.first);   /* (the value it would read without it) */
			return v ? *v == e.second : d && atof(d) == atof(e.second.c_str()) && (isdigit((unsigned char)d[0]) || e.second == d); }), f.x.kv.end());
		if (f.x.kv.size() != before) ini_save(f.x, f.path, GAME_HEADER);
	}
}

/* the Settings page's controls: each a settings row (ui_theme.h) over one key of an Ini, written at once */
struct SetTarget { Ini *x; std::string path; const char *header; bool staged = false; };
static std::map<std::string, Ini> edits;
static void target_write(const SetTarget &t, const std::string &k, const std::string &v) {   /* read-modify-write: a running game's changes stay */
	ini_set(*t.x, k, v);
	if (t.staged) { ini_set(edits[t.path], k, v); return; }
	Ini disk = ini_load(t.path); ini_set(disk, k, v); ini_save(disk, t.path, t.header);
}
static std::string tget(const SetTarget &t, const char *k, const char *def) { const std::string *v = ini_find(*t.x, k); return v ? *v : def; }
static bool launcher_motion();
static void seg_row(const SetTarget &t, const char *label, const char *expl, const char *key, const char *def, std::initializer_list<std::pair<const char *, const char *>> opts) {
	ui::row(label, expl);
	ImGui::PushID(key);
	std::vector<const char *> names; std::string cur = tget(t, key, def); int v = 0, i = 0;
	for (auto &o : opts) { if (cur == o.first) v = i; names.push_back(o.second); i++; }
	if (ui::segmented(names.data(), (int)names.size(), &v)) target_write(t, key, opts.begin()[v].first);
	ImGui::PopID();
}
static void toggle_row(const SetTarget &t, const char *label, const char *expl, const char *key, bool def) {
	ui::row(label, expl);
	bool on = atoi(tget(t, key, def ? "1" : "0").c_str()) != 0;
	static const bool motion = launcher_motion();
	if (reclassified::toggle(key, on, motion)) target_write(t, key, on ? "0" : "1");
}
static void slider_row(const SetTarget &t, const char *label, const char *expl, const char *key, double def, float lo, float hi, const char *fmt, float shown = 1, ImGuiSliderFlags fl = 0) {
	ui::row(label, expl);
	float v = (float)atof(tget(t, key, fmt_g(def).c_str()).c_str()) * shown;
	if (fl & ImGuiSliderFlags_AlwaysClamp) v = std::isfinite(v) ? std::clamp(v, lo, hi) : (float)def * shown;
	ImGui::SetNextItemWidth(-FLT_MIN);
	std::string id = std::string("##") + key;
	if (ImGui::SliderFloat(id.c_str(), &v, lo, hi, fmt, fl)) ini_set(*t.x, key, fmt_g(v / shown));
	if (ImGui::IsItemDeactivatedAfterEdit()) target_write(t, key, tget(t, key, ""));   /* (written once the drag ends) */
}
static bool g_settings_open; static int g_settings_tab; static Ini g_shared;
static bool g_setup_online = true;   /* setup's Play online, written with the name */
static bool g_settings_writable = true;   /* (false in a screenshot run without ATIV_PREFS: it touches no one's settings) */

/* the online name (runtime/net/np.c np_online_id makes the same): others see "ntv_" and the player's name, up to 10
 * letters, digits, '-' or '_' -- or, with none chosen, "ntv_" and a tag of six from this install's account ID (settings
 * np_account_id: random, made once, here when no game has made it yet) */
/* online_status.txt beside the shared settings (runtime/net/online/status.c): a game playing online rewrites it every 5 s.
 * "" when there is none */
static std::string online_status_line(void) {
	std::string d = pref_dir(); if (d.empty()) return "";
	Ini st = ini_load(d + "online_status.txt");
	const std::string *tm = ini_find(st, "time"); if (!tm) return "";
	const long long ago = (long long)time(nullptr) - atoll(tm->c_str());
	auto num = [&](const char *k) { const std::string *v = ini_find(st, k); return v ? atoi(v->c_str()) : 0; };
	const std::string *g = ini_find(st, "game"); const std::string game = g && !g->empty() ? *g : "a game";
	const int linked = num("linked"), rooms = num("rooms_heard") + num("rooms_mine");
	char b[256];
	if (ago >= 0 && ago < 15) snprintf(b, sizeof b, "Online now in %s: %s, %d %s open.", game.c_str(), linked ? (std::to_string(linked) + (linked == 1 ? " other copy linked" : " other copies linked")).c_str() : "looking for other players", rooms, rooms == 1 ? "room" : "rooms");
	else {
		const long long m = ago / 60;
		const std::string when = m < 1 ? "a moment ago" : m < 60 ? std::to_string(m) + " min ago" : m < 48 * 60 ? std::to_string(m / 60) + " h ago" : std::to_string(m / 1440) + " days ago";
		snprintf(b, sizeof b, "Last online %s, in %s%s.", when.c_str(), game.c_str(), linked ? (", linked with " + std::to_string(linked) + (linked == 1 ? " other copy" : " other copies")).c_str() : "");
	}
	return b;
}
static const char *ONLINE_EXPL = "Games' online modes (Killzone: Mercenary, Unit 13) with other Project Nativ players, on your network and over the internet. They see your online name and your computer's IP address, as in any peer-to-peer game. While it's on, these games look for other players as soon as they start, not only in their multiplayer menus: on your network, and through the public BitTorrent DHT, which lists your IP address. Turn it off to stay offline.";
static bool online_name_ok(const std::string &n) {
	return n.size() <= 10 && std::all_of(n.begin(), n.end(), [](char c) { return isalnum((unsigned char)c) || c == '-' || c == '_'; });
}
static std::string online_name(const Ini &shared) {   /* the chosen name, without a tag a user may have typed: "ntv_", or the ones before, "nativ_" and Project Ativ's "ativ_" */
	const std::string *v = ini_find(shared, "online_id"); std::string n = v ? *v : "";
	for (const char *tag : {"ntv_", "nativ_", "ativ_"}) if (!strncasecmp(n.c_str(), tag, strlen(tag))) return n.substr(strlen(tag));
	return n;
}
static bool game_option(const Game &g, const char *name);
static bool needs_online_name(const Game &g) {   /* asked once: an online game, online on, and the player hasn't named themselves */
	if (g_prefs["online_name_asked"] == "1" || !game_option(g, "online")) return false;
	const Ini sh = ini_load(shared_path());
	const std::string *on = ini_find(sh, "online");
	return !(on && atoi(on->c_str()) == 0) && online_name(sh).empty();
}
static std::string online_tag(Ini &shared) {
	const std::string *a = ini_find(shared, "np_account_id");
	uint64_t v = a ? strtoull(a->c_str(), nullptr, 16) : 0;
	if (!v) {
		std::random_device rd; v = ((uint64_t)rd() << 32 | rd()) | 1;
		char b[24]; snprintf(b, sizeof b, "%016llx", (unsigned long long)v);
		if (g_settings_writable) target_write(SetTarget{&shared, shared_path(), SHARED_HEADER}, "np_account_id", b);
	}
	static const char al[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";   /* (no 0/O, 1/I lookalikes) */
	std::string tag; for (int n = 0; n < 6; n++, v >>= 5) tag += al[v & 31];
	return tag;
}
/* Settings' Library page: where the library is, moving it (vitarecomp library move: renamed on the same drive, else copied,
 * checked and then deleted where it was), making a Windows install portable, and the launcher's own size */
static std::string g_move_dest; static bool g_move_portable;
static float g_dpi_scale = 1.0f;
static void apply_ui_scale(void) {   /* (the style rebuilt from ImGui's defaults: ui::apply scales what it's given) */
	float k = (float)atof(g_prefs["ui_scale"].c_str()); if (!(k >= 0.6f && k <= 2.0f)) k = 1.0f;
	ImGui::GetStyle() = ImGuiStyle(); ui::apply(16.0f, g_dpi_scale * k);
	auto &style = ImGui::GetStyle();
	style.FrameRounding = style.PopupRounding = 7 * g_dpi_scale * k;
	style.ChildRounding = style.ScrollbarRounding = 8 * g_dpi_scale * k;
	style.GrabRounding = 5 * g_dpi_scale * k;
	style.Colors[ImGuiCol_WindowBg] = ImVec4(.065f, .067f, .075f, 1);
	style.Colors[ImGuiCol_PopupBg] = ImVec4(.12f, .124f, .133f, 1);
	style.Colors[ImGuiCol_FrameBg] = ImVec4(.17f, .176f, .183f, 1);
	style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(.214f, .218f, .23f, 1);
	style.Colors[ImGuiCol_Button] = ImVec4(.16f, .163f, .174f, 1);
	style.Colors[ImGuiCol_ButtonHovered] = ImVec4(.22f, .225f, .235f, 1);
	style.Colors[ImGuiCol_ButtonActive] = ImVec4(.27f, .273f, .288f, 1);
	style.Colors[ImGuiCol_Border] = style.Colors[ImGuiCol_Separator] = ImVec4(.24f, .244f, .258f, 1);
	style.Colors[ImGuiCol_Text] = ImVec4(.953f, .953f, .958f, 1);
	style.Colors[ImGuiCol_TextDisabled] = ImVec4(.73f, .737f, .754f, 1);
}
static void library_page(void) {
	const float em = ImGui::GetFontSize();
	ui::row("Storage", "Your games, their builds and your saves. Moving it to another drive copies everything first, which can take a while for big games.");
	ImGui::PushStyleColor(ImGuiCol_Text, ui::muted); ImGui::TextWrapped("%s", g_dump.c_str()); ImGui::PopStyleColor();
	ImGui::BeginDisabled(g_task.running || portable_install());
	if (ImGui::Button("Move it…")) { g_move_dest.clear(); g_move_portable = false; pick_folder(nullptr, &g_move_dest); }
	ImGui::EndDisabled();
	ImGui::SameLine(); if (ImGui::Button("Show it")) open_folder(g_dump);
	if (portable_install()) ui::muted_wrapped("This install is portable: the library and settings stay in its own folder.");
#ifdef _WIN32
	else {
		ui::row("Portable", "Keep the library and your settings in this Project Nativ folder, so the whole folder can go on another drive or computer.");
		ImGui::BeginDisabled(g_task.running);
		if (ImGui::Button("Make this install portable…")) { g_move_dest = g_root + "\\library"; g_move_portable = true; }
		ImGui::EndDisabled();
	}
#endif
	if (!g_move_dest.empty() && !ImGui::IsPopupOpen("move_library")) ImGui::OpenPopup("move_library");
	if (ImGui::BeginPopup("move_library")) {
		ImGui::PushTextWrapPos(em * 26);
		ImGui::TextWrapped(g_move_portable ? "Move the library into this folder and keep your settings here?" : "Move the library to %s?", g_move_dest.c_str());
		ui::muted_wrapped("Nothing is deleted until everything has been copied and checked. Don't start a game until it's done.");
		ImGui::PopTextWrapPos();
		if (ui::primary_button("Move")) {
			task_start(g_move_portable ? "Making this install portable" : "Moving your library", "library", "", {step("Moving the library", vitarecomp({"library", "move", g_move_dest}))});
			if (g_move_portable) {   /* (the settings copied now; portable.txt once the move has finished, below) */
				make_dir(g_root + "/settings");
				for (const char *f : {"hub.ini", "settings.ini", "scan.tsv"}) {
					std::string body = read_file(pref_dir() + f);
					if (!body.empty()) if (FILE *o = fopen((g_root + "/settings/" + f).c_str(), "wb")) { fwrite(body.data(), 1, body.size(), o); fclose(o); }
				}
				g_prefs["portable_pending"] = "1";
			}
			g_move_dest.clear(); ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine(); if (ImGui::Button("Cancel")) { g_move_dest.clear(); ImGui::CloseCurrentPopup(); }
		ImGui::EndPopup();
	}
	ui::row("Launcher size", "Larger or smaller text and controls in this window.");
	{	float k = (float)atof(g_prefs["ui_scale"].c_str()); if (!(k >= 0.6f && k <= 2.0f)) k = 1.0f;
		int pct = (int)lroundf(k * 100);
		ImGui::SetNextItemWidth(-FLT_MIN);
		if (ImGui::SliderInt("##uiscale", &pct, 70, 150, "%d%%")) {}
		if (ImGui::IsItemDeactivatedAfterEdit()) { pct = (pct + 2) / 5 * 5; char b[16]; snprintf(b, sizeof b, "%.2f", pct / 100.0); prefs_set("ui_scale", b); apply_ui_scale(); }
	}
}
/* Controls > Controller buttons: what the shared set has changed from the defaults (padbind.h), and a reset. Changing a button
 * is the in-game menu's Controls page, where the buttons are pressed; a game with its own set (its own file) isn't touched here */
static void controller_buttons_row(const SetTarget &t) {
	ui::row("Controller buttons", "Which controller button presses which Vita button. Change them in a game: F10 (or the Guide button), Controls, Change.");
	std::string changed; int n = 0;
	for (int a = 0; a < PBA_N; a++) {
		char k[24]; pb_key(a, k, sizeof k);
		const std::string *v = ini_find(*t.x, k);
		if (!v || v->empty() || pb_input_parse(v->c_str()) == -2) continue;
		n++; if (!changed.empty()) changed += ", ";
		changed += std::string(pb_action_names[a]) + " = " + *v;
	}
	ui::muted_wrapped(n ? changed.c_str() : "The defaults.");
	ImGui::BeginDisabled(!n);
	if (ImGui::Button("Reset controller buttons")) for (int a = 0; a < PBA_N; a++) { char k[24]; pb_key(a, k, sizeof k); if (ini_find(*t.x, k)) target_write(t, k, ""); }
	ImGui::EndDisabled();
}

#include "codbod_bindings_ui.h"

/* ---- Vita sync (vitasync.h): a paired Vita's saves kept the same as Nativ's. Off until a Vita is paired (Settings, Vita
 * sync). Before a game starts, a moment's check with the Vita: its newer save fetched, or the choice when both changed
 * (vplay_modal); after it closes, Nativ's save sent. In between, vsync's own thread answers the Vita: a game closing
 * there, a choice made at a launch there. */
static vsync::Game vgame(const Game &g) { return {g.id, g.name, g.version, g_dump + "/decrypted/" + g.id + "/recomp/fs/savedata0"}; }
static void vsync_library(void) {
	std::vector<vsync::Game> v;
	for (const Game &g : g_games) if (g.imported) v.push_back(vgame(g));
	vsync::set_library(v);
}
static void vsync_synced(const std::string &id) {   /* the game plays as the Vita's account from now on (nativ-sync's DESIGN.md, Save origin) */
	std::string acc = vsync::account_id(); if (acc.size() != 16) return;
	std::string p = game_settings_path(id); Ini x = ini_load(p);
	if (ini_find(x, "np_account_id")) return;   /* (it has one of its own already) */
	ini_set(x, "np_account_id", acc); ini_save(x, p, GAME_HEADER);
}
static std::string host_name(void) {   /* what the Vita calls this computer */
	char b[256] = "";
#ifdef _WIN32
	DWORD n = sizeof b; if (!GetComputerNameA(b, &n)) b[0] = 0;
#else
	if (gethostname(b, sizeof b - 1) != 0) b[0] = 0;
	if (char *dot = strchr(b, '.')) *dot = 0;   /* ("Desk-PC.local") */
#endif
	return b[0] ? b : "Computer";
}
static bool vsync_wanted(const Game &g) { return vsync::paired() && vsync::enabled() && vsync::game_on(g.id); }

/* Play's turn with the Vita: CHECK (a background check), then GO (start the game), CHOICE (both changed), COPY (fetching
 * or sending), FAILED (say why; play anyway or not). gen: a skipped check's late answer is dropped. */
enum { VP_IDLE, VP_CHECK, VP_CHOICE, VP_COPY, VP_FAILED, VP_GO };
static struct { std::atomic<int> phase{VP_IDLE}, gen{0}; std::mutex m; std::string id, name, doing, err, prepare; vsync::Check check; Uint64 since = 0; } g_vplay;
static std::string g_vplay_cleared;   /* the game whose turn just ended: its start goes ahead */
static void vplay_set(int gen, int phase, const std::string &doing = "", const std::string &err = "") {
	std::lock_guard<std::mutex> l(g_vplay.m);
	if (gen != g_vplay.gen) return;
	if (!doing.empty()) g_vplay.doing = doing;
	if (!err.empty()) g_vplay.err = err;
	g_vplay.phase = phase;
}
static void vplay_copy(int gen, vsync::Game vg, bool from_vita) {
	std::thread([gen, vg, from_vita] {
		std::string err; bool ok = from_vita ? vsync::pull(vg, err) : vsync::push(vg, err);
		vplay_set(gen, ok ? VP_GO : VP_FAILED, "", err);
	}).detach();
}
static bool vplay_first(const Game &g, const char *prepare) {
	if (g_vplay_cleared == g.id) { g_vplay_cleared.clear(); return false; }
	if (g_vplay.phase != VP_IDLE) return true;   /* (one at a time) */
	if (!vsync_wanted(g) || getenv("ATIV_SHOT")) return false;
	int gen;
	{ std::lock_guard<std::mutex> l(g_vplay.m); gen = ++g_vplay.gen; g_vplay.id = g.id; g_vplay.name = g.name; g_vplay.err.clear(); g_vplay.check = vsync::Check(); g_vplay.prepare = prepare ? prepare : "";
	  g_vplay.doing = "Checking with " + vsync::vita_name() + "\xE2\x80\xA6"; g_vplay.since = SDL_GetTicks(); g_vplay.phase = VP_CHECK; }
	vsync::Game vg = vgame(g);
	std::thread([gen, vg] {
		vsync::Check k = vsync::check(vg, 2500);
		{ std::lock_guard<std::mutex> l(g_vplay.m); if (gen == g_vplay.gen) g_vplay.check = k; }
		if (k.kind == vsync::PULL) { vplay_set(gen, VP_COPY, "Getting your save from " + vsync::vita_name() + "\xE2\x80\xA6"); vplay_copy(gen, vg, true); }
		else vplay_set(gen, k.kind == vsync::CONFLICT ? VP_CHOICE : VP_GO);
	}).detach();
	return true;
}
static void vplay_modal(void) {
	const int ph = g_vplay.phase;
	if (ph == VP_GO) {   /* the game starts */
		std::string id, prepare; { std::lock_guard<std::mutex> l(g_vplay.m); id = g_vplay.id; prepare = g_vplay.prepare; g_vplay.phase = VP_IDLE; }
		for (const Game &g : g_games) if (g.id == id) { g_vplay_cleared = id; start_play_now(g, prepare.empty() ? nullptr : prepare.c_str()); break; }
		return;
	}
	if (ph == VP_IDLE && !ImGui::IsPopupOpen("Vita sync")) return;
	std::string name, doing, err; vsync::Check k; Uint64 since;
	{ std::lock_guard<std::mutex> l(g_vplay.m); name = g_vplay.name; doing = g_vplay.doing; err = g_vplay.err; k = g_vplay.check; since = g_vplay.since; }
	if (ph == VP_CHECK && SDL_GetTicks() - since < 400 && !ImGui::IsPopupOpen("Vita sync")) return;   /* (a quick check shows nothing) */
	const float em = ImGui::GetFontSize();
	if (ph != VP_IDLE && !ImGui::IsPopupOpen("Vita sync")) ImGui::OpenPopup("Vita sync");
	center_next_popup();
	ImGui::SetNextWindowSize(ImVec2(std::min(ImGui::GetMainViewport()->WorkSize.x * 0.94f, 40 * em), 0));
	if (!ImGui::BeginPopupModal("Vita sync", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize)) return;
	if (ph == VP_IDLE) { ImGui::CloseCurrentPopup(); ImGui::EndPopup(); return; }
	auto skip = [&] { std::lock_guard<std::mutex> l(g_vplay.m); g_vplay.gen++; g_vplay.phase = VP_GO; };
	ImGui::PushStyleColor(ImGuiCol_Text, ui::accent); ImGui::TextUnformatted("Vita sync"); ImGui::PopStyleColor();
	ui::heading(name.c_str(), em * 1.4f);
	vsync::Game vg; for (const Game &g : g_games) if (g.name == name || g.id == g_vplay.id) vg = vgame(g);
	if (ph == VP_CHECK || ph == VP_COPY) {
		ui::spinner(ui::accent); ImGui::TextUnformatted(doing.c_str());
		ImGui::Dummy(ImVec2(0, em * 0.4f));
		if (ImGui::Button("Play without syncing")) skip();
	} else if (ph == VP_CHOICE) {
		if (const char *ans = getenv("ATIV_VSYNC_ANSWER")) {   /* (a test's answer: vita, pc or later, as the buttons below) */
			int gen = g_vplay.gen; std::string a = ans;
			if (a == "vita") { vplay_set(gen, VP_COPY, "Getting your save from " + vsync::vita_name() + "\xE2\x80\xA6"); vplay_copy(gen, vg, true); }
			else if (a == "pc") { vplay_set(gen, VP_COPY, "Sending this PC's save to " + vsync::vita_name() + "\xE2\x80\xA6"); vplay_copy(gen, vg, false); }
			else skip();
		}
		ui::muted_wrapped(("Your Vita and this PC both have new progress since the last sync. Which save should " + name + " continue from?").c_str());
		ImGui::Dummy(ImVec2(0, em * 0.3f));
		const float cw = (ImGui::GetContentRegionAvail().x - em) * 0.5f;
		const std::string who[2] = {"On " + vsync::vita_name(), "On this PC"};
		const vsync::Side side[2] = {k.vita, k.pc};
		for (int i = 0; i < 2; i++) {
			if (i) ImGui::SameLine(0, em);
			ImGui::PushStyleColor(ImGuiCol_ChildBg, ui::card); ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, em * 0.5f);
			ImGui::BeginChild(i ? "pc" : "vita", ImVec2(cw, 0), ImGuiChildFlags_AlwaysUseWindowPadding | ImGuiChildFlags_AutoResizeY, ImGuiWindowFlags_NoScrollbar);
			ImGui::PushStyleColor(ImGuiCol_Text, ui::accent); ImGui::TextUnformatted(who[i].c_str()); ImGui::PopStyleColor();
			ImGui::TextUnformatted(side[i].when.empty() ? "Changed since the last sync" : side[i].when.c_str());
			ImGui::PushTextWrapPos(0); ui::muted_wrapped(side[i].detail.c_str()); ImGui::PopTextWrapPos();
			ImGui::EndChild(); ImGui::PopStyleVar(); ImGui::PopStyleColor();
		}
		ImGui::Dummy(ImVec2(0, em * 0.3f));
		int gen = g_vplay.gen;
		if (ui::primary_button("Keep the Vita's")) { vplay_set(gen, VP_COPY, "Getting your save from " + vsync::vita_name() + "\xE2\x80\xA6"); vplay_copy(gen, vg, true); }
		ImGui::SameLine();
		if (ImGui::Button("Keep this PC's")) { vplay_set(gen, VP_COPY, "Sending this PC's save to " + vsync::vita_name() + "\xE2\x80\xA6"); vplay_copy(gen, vg, false); }
		ImGui::SameLine();
		if (ImGui::Button("Decide later")) { vsync::Check kk = k; std::thread([vg, kk] { vsync::mark_conflict(vg, kk); }).detach(); skip(); }
		ui::muted_wrapped("The save you don't keep is backed up, so you can change your mind later. Decide later plays this PC's save, and your Vita asks again when you start the game there.");
	} else if (ph == VP_FAILED) {
		ImGui::PushStyleColor(ImGuiCol_Text, ui::warn); ImGui::TextWrapped("Couldn't sync: %s", err.c_str()); ImGui::PopStyleColor();
		ImGui::Dummy(ImVec2(0, em * 0.3f));
		if (ui::primary_button("Play anyway")) skip();
		ImGui::SameLine();
		if (ImGui::Button("Cancel")) { std::lock_guard<std::mutex> l(g_vplay.m); g_vplay.gen++; g_vplay.phase = VP_IDLE; }
	}
	ImGui::EndPopup();
}
/* the after: a game closed in Nativ */
static void vsync_after_play(const std::string &id, bool wait) {
	vsync::set_playing("");
	for (const Game &g : g_games) if (g.id == id && vsync_wanted(g)) {
		vsync::Game vg = vgame(g);
		if (wait) vsync::after_play(vg); else std::thread([vg] { vsync::after_play(vg); }).detach();
	}
}
/* a card's line: "· Vita: in sync", or a dot alone where the words don't fit (the full status as its tooltip) */
static void vsync_card_status(const Game &g, float right) {
	if (!vsync::paired() || !vsync::game_on(g.id)) return;
	vsync::Status st = vsync::status(g.id); if (st.text.empty()) return;
	std::string s = st.text.substr(0, st.text.find(" (")); if (!s.empty()) s[0] = (char)tolower((unsigned char)s[0]);
	const ImVec4 c = st.tone == 1 ? ui::ready : st.tone == 2 ? ui::warn : ui::muted;
	std::string label = "\xC2\xB7 Vita: " + s;
	ImGui::SameLine();
	if (ImGui::GetCursorPosX() + ImGui::CalcTextSize(label.c_str()).x <= right) ImGui::TextColored(c, "%s", label.c_str());
	else ui::dot(c);
	if (ImGui::IsItemHovered()) ImGui::SetTooltip("Vita sync: %s", st.text.c_str());
}

/* Settings, Vita sync */
static struct { std::atomic<bool> busy{false}; std::mutex m; std::vector<vsync::Vita> found; bool searched = false; int pick = -1; std::string code, msg; bool confirm_unpair = false; } g_vpair;
static void vita_sync_page(void) {
	const float em = ImGui::GetFontSize();
	if (!vsync::paired()) {
		ui::row("Vita sync", "Your saves kept the same on your PS Vita and here: a game syncs before it starts and after it closes, on either side, and asks only when both changed. Your Vita needs Nativ Sync (VitaDB) and the same network as this computer.");
		std::vector<vsync::Vita> found; bool searched; int pick; std::string msg;
		{ std::lock_guard<std::mutex> l(g_vpair.m); found = g_vpair.found; searched = g_vpair.searched; pick = g_vpair.pick; msg = g_vpair.msg; }
		ImGui::BeginDisabled(g_vpair.busy);
		if (ImGui::Button(searched ? "Look again" : "Find my Vita")) {
			g_vpair.busy = true; { std::lock_guard<std::mutex> l(g_vpair.m); g_vpair.msg.clear(); }
			std::thread([] { auto v = vsync::find(2500); std::lock_guard<std::mutex> l(g_vpair.m); g_vpair.found = v; g_vpair.searched = true; if (g_vpair.pick >= (int)v.size()) g_vpair.pick = -1; if (v.size() == 1) g_vpair.pick = 0; g_vpair.busy = false; }).detach();
		}
		ImGui::EndDisabled();
		if (g_vpair.busy) { ImGui::SameLine(); ui::spinner(ui::accent); ImGui::TextDisabled("Working\xE2\x80\xA6"); }
		if (searched && found.empty() && !g_vpair.busy) ui::muted_wrapped("No Vita answered. Is Nativ Sync installed, and is the Vita on the same Wi-Fi?");
		for (int i = 0; i < (int)found.size(); i++) {
			std::string l = found[i].name + "  (" + found[i].addr + ")";
			if (ImGui::RadioButton(l.c_str(), pick == i)) { std::lock_guard<std::mutex> k(g_vpair.m); g_vpair.pick = i; }
		}
		if (pick >= 0 && pick < (int)found.size()) {
			ui::row("Code", "On the Vita, open Nativ Sync and choose Pair with a computer: it shows a six-digit code for five minutes.");
			input_text("##vcode", g_vpair.code, em * 7, "6 digits");
			ImGui::SameLine();
			ImGui::BeginDisabled(g_vpair.busy || g_vpair.code.size() != 6);
			if (ui::primary_button("Pair")) {
				g_vpair.busy = true; vsync::Vita v = found[pick]; std::string code = g_vpair.code;
				std::thread([v, code] { std::string why = vsync::pair(v, code); std::lock_guard<std::mutex> l(g_vpair.m); g_vpair.msg = why; g_vpair.busy = false; if (why.empty()) { g_vpair.code.clear(); g_vpair.found.clear(); g_vpair.searched = false; g_vpair.pick = -1; } }).detach();
			}
			ImGui::EndDisabled();
		}
		if (!msg.empty()) { ImGui::PushStyleColor(ImGuiCol_Text, ui::warn); ImGui::TextWrapped("%s", msg.c_str()); ImGui::PopStyleColor(); }
		return;
	}
	ui::row(("Paired with " + vsync::vita_name()).c_str(), vsync::online() ? "Connected." : "Not on the network right now: games sync when it's back.");
	if (!g_vpair.confirm_unpair) { if (ImGui::Button("Unpair")) g_vpair.confirm_unpair = true; }
	else {
		ImGui::TextUnformatted("Unpair?"); ImGui::SameLine();
		if (ImGui::Button("Yes, unpair")) { vsync::unpair(); g_vpair.confirm_unpair = false; }
		ImGui::SameLine(); if (ImGui::Button("No")) g_vpair.confirm_unpair = false;
	}
	ui::row("Sync saves", "Before a game starts and after it closes. Off: nothing is sent or fetched.");
	{ bool on = vsync::enabled(); if (ui::toggle("vsync_on", &on)) vsync::set_enabled(on); }
	for (const Game &g : g_games) {
		if (!g.imported) continue;
		vsync::Status st = vsync::status(g.id);
		ImGui::PushID(g.id.c_str());
		ui::row(g.name.c_str(), st.text.empty() ? (vsync::online() ? "Not checked yet." : "") : st.text.c_str());
		bool on = vsync::game_on(g.id); if (ui::toggle("vgame", &on)) vsync::set_game_on(g.id, on);
		ImGui::PopID();
	}
}

static void settings_rows(int tab, SetTarget t, bool title_settings, int section = -1) {
	if (ui::rows_begin("shared")) {
		if (tab == 0) {
			if(section==-1 || section==2) {
            ui::row("Resolution", "The game drawn at a multiple of the Vita's 960 × 544. Higher scales need a faster GPU.");
			{	ImGui::PushID("render_scale");
				const char *const names[] = {"960 × 544", "1920 × 1088", "2880 × 1632", "3840 × 2176"};
				int v = std::clamp(atoi(tget(t, "render_scale", "1").c_str()) - 1, 0, 3);
				if (ui::segmented(names, IM_ARRAYSIZE(names), &v)) target_write(t, "render_scale", std::to_string(v + 1));
				int r = recommended_scale(); if (r != v + 1) { char l[64]; snprintf(l, sizeof l, "%s suits this display", names[r - 1]); if (ImGui::TextLink(l)) target_write(t, "render_scale", std::to_string(r)); }
				ImGui::PopID(); }
			}
            if(section==-1 || section==1) {
            toggle_row(t, "Fullscreen", "Also kept when you use the window's own fullscreen button.", "fullscreen", false);
			if (title_settings) {
				ui::row("Widescreen", "This title has no widescreen projection hook.");
				ImGui::TextDisabled("Native");
			} else {
				seg_row(t, "Widescreen", "Shows more of the game at the sides, in games that support it.", "aspect_ratio", "native", {{"native", "Off"}, {"21:9", "21:9"}, {"32:9", "32:9"}, {"window", "Window"}});
				seg_row(t, "HUD", "With widescreen on: the HUD at the screen's edges, in a 16:9 frame in the middle, or stretched.", "hud_layout", "edges", {{"edges", "Edges"}, {"16:9", "16:9"}, {"stretch", "Stretched"}});
			}
			seg_row(t, "Picture fit", "How the picture fills the window.", "aspect", "fit", {{"fit", "Fit"}, {"stretch", "Stretch"}, {"fill", "Fill"}});
            }
            if(section==-1 || section==3) {
            if (title_settings) {
                seg_row(t, "Frame rate", "Applied when the game starts.", "codbod_frame_rate", "60", {{"30","30 FPS"},{"60","60 FPS"}});
                slider_row(t, "Field of view", "Horizontal angle in gameplay. Original: 67.21°.",
                           CODBOD_FOV_KEY, CODBOD_FOV_DEFAULT, CODBOD_FOV_MIN, CODBOD_FOV_MAX, "%.2f°", 1, ImGuiSliderFlags_AlwaysClamp);
            } else
				seg_row(t, "Frame rate", "60 in the games that support it (Unit 13, Killzone, Uncharted), and experimental: parts of a game timed in fixed 1/30 s steps can run fast.", "frame_rate", "30", {{"30", "30"}, {"60", "60"}});
            }
            if(section==-1 || section==1) seg_row(t, "Vertical sync", "Applies at next start.", "vsync", "off", {{"off","Off"},{"on","On"}});
			if(section==-1 || section==2) {
            toggle_row(t, "Anti-aliasing", "Smooths jagged edges (FXAA).", "post_aa", true);
			slider_row(t, "Sharpening", "Brings back detail lost to scaling and anti-aliasing.", "sharpen", 0.35, 0.0f, 100.0f, "%.0f%%", 100.0f);
			if (title_settings) {
				ui::row("Frame generation", "The CoD-BOD profile uses the game's own frames.");
				ImGui::TextDisabled("Off");
			} else toggle_row(t, "Frame generation", "Adds an intermediate frame between game frames on a faster display.", "frame_gen", false);
			seg_row(t, "Texture filtering", "Keeps textures crisp when seen at an angle.", "anisotropy", "16", {{"1", "Off"}, {"2", "2×"}, {"4", "4×"}, {"8", "8×"}, {"16", "16×"}});
			seg_row(t, "Shadow edges", "How soft the edges of shadows are.", "shadow_filter", "1", {{"0", "Original"}, {"1", "Soft"}, {"2", "Softer"}});
			if (title_settings) {
				if (getenv("RECOMP_TARGET_SCALE")) {
					toggle_row(t, "Full-resolution world", "Renders the 3D scene at a higher pixel density while keeping the HUD resolution. Uses more GPU time.", "full_res_world", true);
				} else {
					ui::row("Full-resolution world", "This build uses the Resolution setting above.");
					ImGui::TextDisabled("No separate world scale");
				}
				ui::row("Ambient occlusion", "This title has no host SSAO scene binding.");
				ImGui::TextDisabled("Unavailable");
			} else {
				toggle_row(t, "Full-resolution world", "Games that draw their 3D world below the screen's resolution draw it at the full one. Sharper, at a GPU cost.", "full_res_world", true);
				toggle_row(t, "Ambient occlusion", "Soft shadows where surfaces meet, in games that support it.", "ssao", true);
				slider_row(t, "Occlusion strength", nullptr, "ssao_strength", 1.0, 0.0f, 200.0f, "%.0f%%", 100.0f);
			}
			seg_row(t, "On-screen stats", "Frame rate and timings over the game. F1 cycles them.", "osd", "0", {{"0", "Off"}, {"1", "FPS"}, {"2", "Full"}});
		}
        } else if (tab == 1) {
			seg_row(t, "Play with", "Automatic follows the last device you touch.", "input_mode", title_settings ? "kbm" : "auto", {{"auto", "Automatic"}, {"pad", "Controller"}, {"kbm", "Keyboard & mouse"}});
			if (section == 4 && title_settings)
				toggle_row(t, "In-game menu cursor", "Click to navigate the game's menus when using the mouse.", "codbod_menu_cursor", true);
			toggle_row(t, "Mouse look", "The mouse turns the camera and aims; left button R, right button L.", "mouse_look", true);
			if (title_settings && getenv("RECOMP_CODBOD_MOUSE_ANGLES")) {
				ui::row("Mouse aim", "Uses direct camera angles with keyboard and mouse.");
				ImGui::TextDisabled("Direct");
			} else seg_row(t, "Mouse aim", "Select direct aim in games that support it, or steer the right stick with the mouse.", "raw_look", "1", {{"1", "Direct"}, {"0", "Stick"}});
			slider_row(t, "Mouse sensitivity", nullptr, "mouse_sens", 1.0, 0.1f, 5.0f, "%.2f×", 1, ImGuiSliderFlags_Logarithmic);
			toggle_row(t, "Invert vertical look", nullptr, "mouse_invert", false);
			{ const char *b, *tr; shoulder_names(&b, &tr); const std::string tl = std::string("Triggers (") + tr + ")", bl = std::string("Bumpers (") + b + ")";
			  seg_row(t, "L and R buttons", "The shoulder pair that is the game's L and R (aim and fire in a shooter), unless you have set those buttons yourself below. The other pair holds the touch cursor, or is L2 and R2 in a PS TV layout.", "shoulder_buttons", "triggers", {{"triggers", tl.c_str()}, {"bumpers", bl.c_str()}}); }
			if (section != 4 || !title_settings) controller_buttons_row(t);
			slider_row(t, "Touch cursor speed", "Hold the shoulder pair that isn't L and R, and move a stick: the cursor is a finger on the touch screen.", "touch_cursor_speed", 1.0, 0.25f, 3.0f, "%.2f×");
			toggle_row(t, "Gyro", "A controller's gyro as the Vita's motion sensor.", "gyro", true);
			seg_row(t, "A level controller is a Vita held", "Upright, as in your hands, or flat on a table.", "gyro_pose", "upright", {{"upright", "Upright"}, {"flat", "Flat"}});
			slider_row(t, "Gyro sensitivity", nullptr, "gyro_sens", 1.0, 0.25f, 3.0f, "%.2f×");
			slider_row(t, "Stick deadzone", "How far a controller's stick moves before the game sees it: raise it if the camera or your character drifts on its own.", "stick_deadzone", 0.0, 0.0f, 50.0f, "%.0f%%", 100.0f);
		} else if (tab == 3) {
			library_page();
		} else if (tab == 4) {
			vita_sync_page();
		} else {
			const char *default_volume = title_settings ? getenv("RECOMP_DEFAULT_VOLUME") : nullptr;
			slider_row(t, "Volume", nullptr, "volume", default_volume ? atof(default_volume) : 1.0, 0.0f, 100.0f, "%.0f%%", 100.0f);
			toggle_row(t, "Play online", ONLINE_EXPL, "online", true);
			{ const std::string st = online_status_line(); if (!st.empty()) ui::muted_wrapped(st.c_str()); }
			ui::row("Online name", "Others see ntv_ and your name, so players know you're on PC: up to 10 letters, digits, '-' or '_'.");
			{	static std::string oid; static bool init; if (!init || (!title_settings && !ImGui::IsPopupOpen("Settings"))) { oid = online_name(*t.x); init = true; }
				ImGui::AlignTextToFramePadding(); ImGui::TextUnformatted("ntv_"); ImGui::SameLine(0, 0);
				input_text("##oid", oid, -FLT_MIN);
				const bool ok = online_name_ok(oid);
				if (ImGui::IsItemDeactivatedAfterEdit() && ok) target_write(t, "online_id", oid);
				if (!ok) ui::muted_wrapped("Not saved: up to 10 letters, digits, '-' or '_'");
				else if (oid.empty()) ui::muted_wrapped(("Empty: you play as ntv_" + online_tag(*t.x) + ", a tag made for this computer.").c_str());
			}
		}
		ui::rows_end();
	}
}

static void settings_modal(void) {
	const ImGuiViewport *vp = ImGui::GetMainViewport();
	const float em = ImGui::GetFontSize();
	if (g_settings_open && !ImGui::IsPopupOpen("Settings")) { ImGui::OpenPopup("Settings"); g_shared = ini_load(shared_path()); }
	ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x < 50 * em ? vp->WorkSize.x * 0.94f : 46 * em, vp->WorkSize.y * 0.86f), ImGuiCond_Always);
	ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(1.6f * em, 1.3f * em)); ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	if (!ImGui::BeginPopupModal("Settings", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) { ImGui::PopStyleVar(2); return; }
	ImGui::PopStyleVar(2);
	ui::heading("Settings", em * 1.4f);
	ui::muted_wrapped("For every game. A game reads them when it starts; its own menu (F10) changes them too, for every game. A game's own options, and any value it keeps for itself, are under Game settings on the launch screen.");
	ImGui::Dummy(ImVec2(0, em * 0.2f));
	static const char *const tabs[] = {"Display##st", "Controls##st", "Sound & online##st", "Storage##st", "Vita sync##st"};
	ui::segmented(tabs, 5, &g_settings_tab); tab_hint();
	g_settings_tab = (g_settings_tab + tab_step() + 5) % 5;
	ImGui::Dummy(ImVec2(0, em * 0.2f));
	SetTarget t{&g_shared, shared_path(), SHARED_HEADER};
	ImGui::BeginChild("settings_rows", ImVec2(0, -ImGui::GetFrameHeightWithSpacing() - em * 0.4f), 0);
	settings_rows(g_settings_tab, t, false);
	ImGui::EndChild();
	if (ImGui::Button("Use the recommended set")) { Ini r; recommended_into(r); for (auto &e : r.kv) target_write(t, e.first, e.second); }
	if (ImGui::IsItemHovered()) ImGui::SetTooltip("Fullscreen, %d× resolution, widescreen to the window, 60 fps, direct mouse aim, softer shadows", recommended_scale());
	ImGui::SameLine(ImGui::GetContentRegionMax().x - ImGui::CalcTextSize("Done").x - ImGui::GetStyle().FramePadding.x * 2);
	if (ui::primary_button("Done")) { g_settings_open = false; ImGui::CloseCurrentPopup(); }
	ImGui::EndPopup();
}

/* a game's own settings: its options (the pack's RECOMP_GAME_OPTIONS -- the ones its hooks honour) and the values it keeps
 * apart from the shared ones, each of which can go back to the shared value */
static std::string g_game_settings;   /* the game whose dialog is open ("": none) */
static Ini g_game_ini;
static bool game_option(const Game &g, const char *name) {
	if (g.tier == "experimental") return false;   /* (no hooks: a generated pack, or a version tried anyway) */
	std::string env = pack_value(pack_read(g_root + "/packs/" + g.id + "/pack.toml"), "RUN_ENV") + " ";
	size_t a = env.find("RECOMP_GAME_OPTIONS="); if (a == std::string::npos) return false;
	std::string list = "," + env.substr(a + 20, env.find(' ', a) - a - 20) + ",";
	return list.find(std::string(",") + name + ",") != std::string::npos;
}
static const char *setting_name(const std::string &k) {
	static const std::pair<const char *, const char *> names[] = {{"render_scale", "Resolution"}, {"fullscreen", "Fullscreen"}, {"aspect_ratio", "Widescreen"},
		{"hud_layout", "HUD"}, {"aspect", "Picture fit"}, {"frame_rate", "Frame rate"}, {"post_aa", "Anti-aliasing"}, {"sharpen", "Sharpening"}, {"frame_gen", "Frame generation"},
		{"anisotropy", "Texture filtering"}, {"shadow_filter", "Shadow edges"}, {"full_res_world", "Full-resolution world"}, {"ssao", "Ambient occlusion"},
		{"ssao_strength", "Occlusion strength"}, {"osd", "On-screen stats"}, {"input_mode", "Play with"}, {"mouse_look", "Mouse look"}, {"raw_look", "Mouse aim"},
		{"mouse_sens", "Mouse sensitivity"}, {"mouse_invert", "Invert vertical look"}, {"shoulder_buttons", "L and R buttons"}, {"volume", "Volume"}, {"online_id", "Online name"}, {"online", "Play online"}, {"gyro", "Gyro"},
		{"gyro_sens", "Gyro sensitivity"}, {"camera", "Rear camera"}};
	for (auto &n : names) if (k == n.first) return n.second;
	return nullptr;
}
static void game_settings_modal(void) {
	const ImGuiViewport *vp = ImGui::GetMainViewport();
	const float em = ImGui::GetFontSize();
	const Game *g = nullptr; for (const Game &x : g_games) if (x.id == g_game_settings) g = &x;
	if (!g_game_settings.empty() && !ImGui::IsPopupOpen("Game settings")) { ImGui::OpenPopup("Game settings"); g_game_ini = ini_load(game_settings_path(g_game_settings)); }
	ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x < 44 * em ? vp->WorkSize.x * 0.94f : 40 * em, 0), ImGuiCond_Always);
	ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(1.6f * em, 1.3f * em)); ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	if (!ImGui::BeginPopupModal("Game settings", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) { ImGui::PopStyleVar(2); return; }
	ImGui::PopStyleVar(2);
	if (!g) { g_game_settings.clear(); ImGui::CloseCurrentPopup(); ImGui::EndPopup(); return; }
	ui::heading((g->name + " settings").c_str(), em * 1.4f);
	SetTarget t{&g_game_ini, game_settings_path(g->id), GAME_HEADER};
	bool any = false;
	if (ui::rows_begin("game_own")) {
		{	/* the languages the pack lists (LANGUAGES: the ones checked to start; a game can fail to start in another) */
			const std::string list = g->tier == "experimental" ? "" : " " + pack_value(pack_read(g_root + "/packs/" + g->id + "/pack.toml"), "LANGUAGES") + " ";
			std::vector<const char *> labels{"Automatic (English)"}; std::vector<int> keys{-1};
			for (int i = 0; i < game_language_count; i++) if (list.find(std::string(" ") + game_languages[i].key + " ") != std::string::npos) { labels.push_back(game_languages[i].label); keys.push_back(i); }
			if (labels.size() > 1) {
				any = true;
				ui::row("Language", "The languages this game has been checked in. Applies the next time the game starts.");
				std::string cur = tget(t, "game_language", "auto"); int v = 0;
				for (size_t k = 1; k < keys.size(); k++) if (cur == game_languages[keys[k]].key) v = (int)k;
				if (ui::choice("##lang", labels.data(), (int)labels.size(), &v)) target_write(t, "game_language", v ? game_languages[keys[v]].key : "auto");
			}
		}
		if (g->id == "PCSB00232" && g->version == "1.02") {
			any = true;
			seg_row(t, "Frame rate", "60 FPS is experimental. Some gameplay timings may differ.", "codbod_frame_rate", "60", {{"30", "30 FPS"}, {"60", "60 FPS"}});
		}
		if (game_option(*g, "fov")) { any = true; slider_row(t, "Field of view", "A wider view. 1.00× is the game's own.", "fov", 1.0, 0.75f, 1.5f, "%.2f×"); }
		if (game_option(*g, "view_distance")) { any = true; slider_row(t, "View distance", "How far fading scenery reaches. 1.00× is the game's own.", "view_distance", 1.0, 1.0f, 3.0f, "%.2f×"); }
		if (game_option(*g, "scenery_detail")) { any = true; slider_row(t, "Scenery detail", "How far small scenery details stay visible. 1.00× is the game's own.", "scenery_detail", 1.0, 1.0f, 8.0f, "%.1f×"); }
		if (game_option(*g, "character_detail")) { any = true; slider_row(t, "Character detail", "How far characters and props keep their full detail. 1.00× is the game's own.", "character_detail", 1.0, 1.0f, 8.0f, "%.1f×"); }
		if (game_option(*g, "qte_time")) { any = true; slider_row(t, "QTE time", "How long you get for the swipe in a takedown or an interrogation, the same at 30 and 60 fps. 1 second is what the game's slow motion gives.", "qte_time", 1.0, 1.0f, 3.0f, "%.1f s"); }
		if (game_option(*g, "private_server")) {   /* (a game whose online needs its makers' servers: Killzone; Unit 13 needs none) */
			any = true;
			ui::row("Private server", "The community server that stands in for the game's own (host, or host:port). Empty: the game's own, long offline.");
			static std::string srv; static std::string for_id; if (for_id != g->id) { srv = tget(t, "private_server", ""); for_id = g->id; }
			input_text("##srv", srv, -FLT_MIN);
			if (ImGui::IsItemDeactivatedAfterEdit()) target_write(t, "private_server", srv);
		}
		ui::rows_end();
	}
	if (!any) ui::muted_wrapped("This game has no options of its own yet.");
	/* what it keeps apart from the shared settings */
	Ini sh = ini_load(shared_path());
	std::vector<std::pair<std::string, std::string>> own;
	for (auto &e : g_game_ini.kv) if (!game_key(e.first) && setting_name(e.first)) own.push_back(e);
	ImGui::Dummy(ImVec2(0, em * 0.5f));
	if (own.empty()) ui::muted_wrapped("Everything else follows the shared Settings.");
	else {
		ImGui::TextUnformatted("Kept for this game only");
		ui::muted_wrapped("Values this game uses instead of the shared Settings (from before settings were shared, or set here).");
		for (auto &e : own) {
			ImGui::PushID(e.first.c_str());
			const std::string *sv = ini_find(sh, e.first);
			ImGui::Bullet(); ImGui::Text("%s: %s", setting_name(e.first), e.second.c_str());
			ImGui::SameLine(); ImGui::TextDisabled("(shared: %s)", sv ? sv->c_str() : setting_default(e.first) ? setting_default(e.first) : "default");
			ImGui::SameLine(); if (ImGui::SmallButton("Use shared")) { ini_erase(g_game_ini, e.first); Ini disk = ini_load(t.path); ini_erase(disk, e.first); ini_save(disk, t.path, GAME_HEADER); }
			ImGui::PopID();
		}
	}
	ImGui::Dummy(ImVec2(0, em * 0.4f));
	if (ui::primary_button("Done")) { g_game_settings.clear(); ImGui::CloseCurrentPopup(); }
	ImGui::EndPopup();
}

/* ---- Windows' Smart App Control. When it's on, a program that isn't signed and that Windows doesn't already know gets a
 * verdict from Microsoft's cloud, one per file (by its hash), and the verdict sticks. Every game Nativ builds is new to it
 * (made on this PC, from the player's own copy), and now and then one is refused: on one PC (2026-10-26) Shovel Knight's
 * build was, while Killzone's, the launcher, and the same Shovel Knight code with one byte more all started. A rebuild is
 * a new file (the linker stamps the time), checked afresh; turning Smart App Control off is the way left after that, as
 * Windows has no exception for one program. The dialog opens when Windows refused a game: vitarecomp's SAC_BLOCKED line */
static bool g_sac_open, g_sac_rebuilt;   /* (rebuilt: the player already rebuilt it once and it was refused again) */
static std::string g_sac_game;            /* the game Windows refused */
/* ---- the online name, before the first online game: what other players will see (the same field as Settings' Online name
 * and setup's). Asked once; Play with it empty keeps the tag made for this computer */
static void online_name_modal(void) {
	const ImGuiViewport *vp = ImGui::GetMainViewport();
	const float em = ImGui::GetFontSize();
	static std::string name;
	if (!g_name_game.empty() && !ImGui::IsPopupOpen("Online name")) { name.clear(); ImGui::OpenPopup("Online name"); }
	ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x < 40 * em ? vp->WorkSize.x * 0.94f : 32 * em, 0), ImGuiCond_Always);
	ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(1.6f * em, 1.3f * em)); ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	if (!ImGui::BeginPopupModal("Online name", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) { ImGui::PopStyleVar(2); return; }
	ImGui::PopStyleVar(2);
	const Game *g = nullptr; for (const Game &x : g_games) if (x.id == g_name_game) g = &x;
	if (!g) { g_name_game.clear(); ImGui::CloseCurrentPopup(); ImGui::EndPopup(); return; }
	ui::heading("Your online name", em * 1.4f);
	ImGui::PushTextWrapPos(0);
	ImGui::TextUnformatted((g->name + " plays online with other Project Nativ players. Choose the name they'll see: it shows as ntv_ and your name.").c_str());
	ImGui::Dummy(ImVec2(0, em * 0.3f));
	ImGui::AlignTextToFramePadding(); ImGui::TextUnformatted("ntv_"); ImGui::SameLine(0, 0);
	if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
	input_text("##name_oid", name, em * 12, "your name");
	const bool ok = online_name_ok(name);
	if (!ok) ui::muted_wrapped("Up to 10 letters, digits, '-' or '_'.");
	else if (name.empty()) ui::muted_wrapped(("Left empty, you play as ntv_" + online_tag(g_shared) + ", a tag made for this computer.").c_str());
	ui::muted_wrapped("You can change it any time in Settings.");
	ImGui::PopTextWrapPos();
	ImGui::Dummy(ImVec2(0, em * 0.4f));
	ImGui::BeginDisabled(!ok);
	if (ui::primary_button("Play") || (ok && ImGui::IsKeyPressed(ImGuiKey_Enter))) {
		if (!name.empty() && g_settings_writable) target_write(SetTarget{&g_shared, shared_path(), SHARED_HEADER}, "online_id", name);
		prefs_set("online_name_asked", "1");
		const Game game = *g; g_name_game.clear(); ImGui::CloseCurrentPopup(); ImGui::EndDisabled(); ImGui::EndPopup();
		start_play_now(game);
		return;
	}
	ImGui::EndDisabled();
	ImGui::SameLine(); if (ImGui::Button("Not now") || ImGui::IsKeyPressed(ImGuiKey_Escape)) { g_name_game.clear(); ImGui::CloseCurrentPopup(); }
	ImGui::EndPopup();
}
static void sac_modal(void) {
	const ImGuiViewport *vp = ImGui::GetMainViewport();
	const float em = ImGui::GetFontSize();
	if (g_sac_open && !ImGui::IsPopupOpen("Smart App Control")) ImGui::OpenPopup("Smart App Control");
	ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x < 44 * em ? vp->WorkSize.x * 0.94f : 36 * em, 0), ImGuiCond_Always);
	ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(1.6f * em, 1.3f * em)); ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	if (!ImGui::BeginPopupModal("Smart App Control", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) { ImGui::PopStyleVar(2); return; }
	ImGui::PopStyleVar(2);
	const Game *g = nullptr; for (const Game &x : g_games) if (x.id == g_sac_game) g = &x;
	ui::heading(("Windows blocked " + (g ? g->name : g_sac_game)).c_str(), em * 1.4f);
	ImGui::PushTextWrapPos(0);
	ImGui::TextUnformatted(g_sac_rebuilt ? "Windows' Smart App Control refused the rebuilt game too." : "Windows' Smart App Control refused to start it.");
	ImGui::Dummy(ImVec2(0, em * 0.3f));
	ImGui::TextUnformatted("Smart App Control checks each program Windows doesn't know with Microsoft's cloud, and every game Nativ builds is "
	                       "new to it, because it's built on this PC from your own copy. Its verdict is made once for each file, and now and "
	                       "then it refuses one. A rebuild makes a new file that Windows checks afresh, and that usually starts.");
	ImGui::Dummy(ImVec2(0, em * 0.3f));
	ImGui::TextUnformatted("If it's refused again, turn Smart App Control off: in Windows Security, open App & browser control, then Smart App "
	                       "Control settings, and choose Off. Windows has no way to allow a single program.");
	ImGui::Dummy(ImVec2(0, em * 0.2f));
	ui::muted_wrapped("On most versions of Windows 11, Smart App Control can't be turned back on without reinstalling Windows.");
	ImGui::PopTextWrapPos();
	ImGui::Dummy(ImVec2(0, em * 0.5f));
	auto rebuild = [&]() {   /* (a relink: the same code as a new file, then the game, as Play does) */
		Step b = step("Rebuilding " + g->name + " as a new file for Windows to check", vitarecomp({"build", g->id}));
		Step r = step("Running " + g->name, vitarecomp({"run", g->id})); r.env.push_back("ATIV_LAUNCHER=1");
		task_start("Playing " + g->name, "play", g->id, {b, r});
		g_sac_rebuilt = true; g_sac_open = false; ImGui::CloseCurrentPopup();
	};
	auto settings = [&]() { SDL_OpenURL("windowsdefender://smartapp"); };
	ImGui::BeginDisabled(!g || g_task.running);
	if (g_sac_rebuilt ? ImGui::Button("Rebuild and try again") : ui::primary_button("Rebuild and try again")) rebuild();
	ImGui::EndDisabled();
	ImGui::SameLine();
	if (g_sac_rebuilt ? ui::primary_button("Open Smart App Control settings") : ImGui::Button("Open Smart App Control settings")) settings();
	ImGui::SameLine(); if (ImGui::Button("Close")) { g_sac_open = g_sac_rebuilt = false; ImGui::CloseCurrentPopup(); }
	ImGui::EndPopup();
}

/* ---- setup: welcome, firmware, games, ready (first run, or whenever the firmware is missing) */
static bool g_setup_open;
static int g_setup_step;
static void stepper(int step) {
	static const char *const names[] = {"Welcome", "Firmware", "Your games", "Online", "Ready"};
	ImDrawList *dl = ImGui::GetWindowDrawList();
	float h = ImGui::GetTextLineHeight(), r = h * 0.5f;
	for (int i = 0; i < 5; i++) {
		if (i) ImGui::SameLine(0, h * 0.9f);
		ImVec2 p = ImGui::GetCursorScreenPos();
		bool done = i == 1 ? g_firmware : i < step, cur = i == step;   /* (firmware: done only when installed, skipped or not) */
		ImVec4 c = cur ? ui::accent : done ? ui::ready : ui::border;
		dl->AddCircleFilled(ImVec2(p.x + r, p.y + r), r, ui::u32(c));
		char n[4]; snprintf(n, sizeof n, "%d", i + 1);
		ImVec2 ts = ImGui::CalcTextSize(n);
		dl->AddText(ImVec2(p.x + r - ts.x * 0.5f, p.y + r - ts.y * 0.5f), ui::u32(cur || done ? ui::accent_ink : ui::muted), n);
		ImGui::Dummy(ImVec2(r * 2, h)); ImGui::SameLine(0, h * 0.35f);
		ImGui::PushStyleColor(ImGuiCol_Text, cur ? ui::text : ui::muted); ImGui::TextUnformatted(names[i]); ImGui::PopStyleColor();
	}
}
static void setup_modal(SDL_Window *win) {
	const ImGuiViewport *vp = ImGui::GetMainViewport();
	const float em = ImGui::GetFontSize();
	float w = vp->WorkSize.x < 44 * em ? vp->WorkSize.x * 0.94f : 40 * em;
	ImGui::SetNextWindowSize(ImVec2(w, 0), ImGuiCond_Always);
	ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	if (g_setup_open && !ImGui::IsPopupOpen("Setup")) ImGui::OpenPopup("Setup");
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(1.8f * em, 1.5f * em)); ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	if (!ImGui::BeginPopupModal("Setup", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) { ImGui::PopStyleVar(2); return; }
	ImGui::PopStyleVar(2);
	stepper(g_setup_step);
	ImGui::Dummy(ImVec2(0, em * 0.6f));
	ImGui::PushTextWrapPos(ImGui::GetContentRegionAvail().x + ImGui::GetCursorPosX());
	auto finish = [&]() { prefs_set("setup_done", "1"); g_setup_open = false; ImGui::CloseCurrentPopup(); };
	switch (g_setup_step) {
	case 0:
		{	/* the logo: the Vita, its screen dark, the name beneath (assets/brand/logo.svg) */
			ImDrawList *dl = ImGui::GetWindowDrawList(); const float avail = ImGui::GetContentRegionAvail().x, lw = std::min(em * 12, avail * 0.55f);
			ImVec2 p = ImGui::GetCursorScreenPos(); p.x += (avail - lw) * 0.5f;
			ui::vita(dl, p, lw, ui::u32(ui::text), ui::u32(ImVec4(0.051f, 0.059f, 0.075f, 1)));
			ui::wordmark(dl, ImVec2(p.x + lw * 0.25f, p.y + lw * 310 / 600), lw / 6);
			ImGui::Dummy(ImVec2(lw, lw * 420 / 600 + em * 0.4f));
		}
		ui::heading("Welcome to Project Nativ", em * 1.55f);
		ImGui::TextWrapped("Nativ rebuilds the PS Vita games you own as native programs for this computer — sharper, wider and faster than the console could run them.");
		ImGui::Dummy(ImVec2(0, em * 0.3f));
		ImGui::TextWrapped("It ships no Sony or game code. You bring two things, and they stay on this computer:");
		ImGui::Bullet(); ImGui::TextWrapped("The PS Vita system software (firmware) update file — free, from Sony's own website.");
		ImGui::Bullet(); ImGui::TextWrapped("Your own copies of your games and their updates: game folders copied from your Vita, or PKGs, or a whole folder to search.");
		ImGui::Bullet(); ImGui::TextWrapped("Their licences: a game folder from your Vita carries its own. For PKGs, Nativ fetches yours from your Vita over Wi-Fi, once.");
		ui::muted_wrapped("Each game plays as one exact release: the US version, at the versions its card lists (Killzone: 1.00 or its 1.12 update). Other regions and versions are recognised and named, but not supported yet.");
		ImGui::Dummy(ImVec2(0, em * 0.6f));
		if (ui::primary_button("Get started")) g_setup_step = 1;
		ImGui::SameLine(); if (ImGui::Button("Set up later")) finish();
		break;
	case 1:
		ui::heading("Firmware", em * 1.55f);
		if (g_firmware) {
			ui::dot(ui::ready); ImGui::TextWrapped("Installed (%s). Every game builds against it — nothing more to do here.", g_firmware_version.c_str());
		} else {
			ImGui::TextWrapped("Download the PS Vita system software update file from Sony's official page, then choose it below. Its system libraries are decrypted once and every game builds against them.");
			ImGui::Dummy(ImVec2(0, em * 0.2f));
			if (ImGui::Button("Open Sony's download page")) SDL_OpenURL(SONY_FIRMWARE_PAGE);
			ImGui::SameLine(); ImGui::TextLinkOpenURL("playstation.com/.../psvita/system-software", SONY_FIRMWARE_PAGE);
			ui::muted_wrapped("Use an unmodified Sony PUP from the official page. Only verified versions 3.74 or later qualify. This build supports 3.74 only.");
			ImGui::Dummy(ImVec2(0, em * 0.2f));
			if (path_row("##pup", g_fw_path, "Choose the update file (.PUP)")) { static const SDL_DialogFileFilter pup[] = {{"PS Vita update file", "PUP;pup"}}; pick_file(win, &g_fw_path, pup, 1); }
			ImGui::BeginDisabled(g_fw_path.empty() || g_task.running);
			if (ui::primary_button("Install firmware")) task_start("Installing the firmware", "firmware", "", {step("Decrypting the system update", vitarecomp({"firmware", g_fw_path})), step("Installed")});
			ImGui::EndDisabled();
		}
		ImGui::Dummy(ImVec2(0, em * 0.2f)); task_line();
		ImGui::Dummy(ImVec2(0, em * 0.5f));
		if (g_task.running) ui::muted_wrapped("It carries on in the background: continue whenever you like.");
		if (g_firmware || g_task.running) { if (ui::primary_button("Continue")) g_setup_step = 2; }
		else if (ImGui::Button("Skip for now")) g_setup_step = 2;
		ImGui::SameLine(); if (ImGui::Button("Back")) g_setup_step = 0;
		break;
	case 2: {
		ui::heading("Your games", em * 1.55f);
		ImGui::TextWrapped("Add the games you own, with their updates. Each one is decrypted and checked against its game pack, which says which versions it plays. Your licences are kept once: every later PKG, update or add-on of those games just adds.");
		ImGui::Dummy(ImVec2(0, em * 0.2f));
		add_form(win);
		ImGui::Dummy(ImVec2(0, em * 0.2f)); task_line();
		ImGui::Dummy(ImVec2(0, em * 0.2f)); licences_row(win);
		int have = 0; for (const Game &g : g_games) have += g.imported;
		if (have) {
			ImGui::Dummy(ImVec2(0, em * 0.3f));
			ImGui::TextDisabled("In your library:");
			for (const Game &g : g_games) if (g.imported) { ImGui::Bullet(); ImGui::TextUnformatted(g.name.c_str()); }
		}
		ImGui::Dummy(ImVec2(0, em * 0.5f));
		if (g_task.running) ui::muted_wrapped("Adding and building carry on in the background: continue whenever you like.");
		if (have || g_task.running ? ui::primary_button("Continue") : ImGui::Button("Skip for now")) g_setup_step = 3;   /* (never waits on a running task: the bar at the bottom shows it) */
		ImGui::SameLine(); if (ImGui::Button("Back")) g_setup_step = 1;
		break;
	}
	case 3: {   /* the name other players see (the same field as Settings' Online name) */
		static std::string name; static bool loaded;
		if (!loaded) { g_shared = ini_load(shared_path()); name = online_name(g_shared); loaded = true; }
		ui::heading("Your online name", em * 1.55f);
		ImGui::TextWrapped("The name other players see when you play a game online. It shows as ntv_ and your name, so they know you're playing on PC.");
		ImGui::Dummy(ImVec2(0, em * 0.2f));
		ImGui::AlignTextToFramePadding(); ImGui::TextUnformatted("ntv_"); ImGui::SameLine(0, 0);
		input_text("##setup_oid", name, em * 12, "your name");
		const bool ok = online_name_ok(name);
		if (!ok) ui::muted_wrapped("Up to 10 letters, digits, '-' or '_'.");
		else if (name.empty()) ui::muted_wrapped(("Left empty, you play as ntv_" + online_tag(g_shared) + ", a tag made for this computer.").c_str());
		ui::muted_wrapped("You can change it any time in Settings.");
		ImGui::Dummy(ImVec2(0, em * 0.5f));
		{	static bool online = true; static bool online_loaded;
			if (!online_loaded) { const std::string *v = ini_find(g_shared, "online"); online = !v || atoi(v->c_str()) != 0; online_loaded = true; }
			ui::toggle("setup_online", &online); ImGui::SameLine(); ImGui::TextUnformatted("Play online");
			ui::muted_wrapped(ONLINE_EXPL);
			g_setup_online = online;
		}
		ImGui::Dummy(ImVec2(0, em * 0.5f));
		ImGui::BeginDisabled(!ok);
		if (ui::primary_button("Continue")) {
			if (g_settings_writable) { SetTarget st{&g_shared, shared_path(), SHARED_HEADER}; target_write(st, "online_id", name); target_write(st, "online", g_setup_online ? "1" : "0"); }
			g_setup_step = 4;
		}
		ImGui::EndDisabled();
		ImGui::SameLine(); if (ImGui::Button("Back")) g_setup_step = 2;
		break;
	}
	default:
		ui::heading("You’re set", em * 1.55f);
		ImGui::TextWrapped("Each game is built into a native program the first time — a few minutes per game — and starts straight away after that.");
		ImGui::Bullet(); ImGui::TextWrapped("In a game, F10 (or the PS button) opens the menu: display, controls, frame rate, field of view.");
		ImGui::Bullet(); ImGui::TextWrapped("Settings, at the top right, holds the display, controls and sound for every game; a card's … menu has that game's own options.");
		ImGui::Bullet(); ImGui::TextWrapped("Setup is at the top right whenever you need it again.");
		if (g_task.running) { ImGui::Dummy(ImVec2(0, em * 0.3f)); ui::muted_wrapped("Still working on your games: the bar at the bottom of the library shows how far it's got."); }
		ImGui::Dummy(ImVec2(0, em * 0.6f));
		if (ui::primary_button("Go to my library")) finish();
		ImGui::SameLine(); if (ImGui::Button("Back")) g_setup_step = 3;
		break;
	}
	ImGui::PopTextWrapPos();
	ImGui::EndPopup();
}

static bool g_add_open;   /* the Add a game dialog */
/* the Experimental section's slot, dashed in the section's colour. With no experimental game yet it's a banner across the
 * row saying what one is (any game Nativ has no pack for, built from the player's copy); after some, a card-sized
 * "Add another game" tile at the end of the grid */
static void dashed_box(ImDrawList *dl, ImVec2 p, ImVec2 q, float r, ImU32 c, float em) {
	const float dash = em * 0.55f, gap = em * 0.4f, t = 1.3f, pi = 3.14159265f;
	auto edge = [&](ImVec2 a, ImVec2 b) { float len = std::hypot(b.x - a.x, b.y - a.y); if (len <= 0) return; ImVec2 d((b.x - a.x) / len, (b.y - a.y) / len);
		for (float s0 = 0; s0 < len; s0 += dash + gap) { float s1 = std::min(len, s0 + dash); dl->AddLine(ImVec2(a.x + d.x * s0, a.y + d.y * s0), ImVec2(a.x + d.x * s1, a.y + d.y * s1), c, t); } };
	edge(ImVec2(p.x + r, p.y), ImVec2(q.x - r, p.y)); edge(ImVec2(q.x, p.y + r), ImVec2(q.x, q.y - r));
	edge(ImVec2(q.x - r, q.y), ImVec2(p.x + r, q.y)); edge(ImVec2(p.x, q.y - r), ImVec2(p.x, p.y + r));
	const ImVec2 cs[4] = { ImVec2(p.x + r, p.y + r), ImVec2(q.x - r, p.y + r), ImVec2(q.x - r, q.y - r), ImVec2(p.x + r, q.y - r) };
	for (int k = 0; k < 4; k++) { dl->PathArcTo(cs[k], r, pi * (1 + 0.5f * k), pi * (1.5f + 0.5f * k)); dl->PathStroke(c, 0, t); }
}
static void add_slot(float w, bool first, bool busy) {
	const float em = ImGui::GetFontSize(), r = ImGui::GetStyle().ChildRounding, pad = em * 1.2f;
	ImGui::PushID("add_slot");
	ImDrawList *dl = ImGui::GetWindowDrawList();
	const char *title = first ? "Any other Vita game" : "Add another game";
	const char *body = "Add your copy and Nativ builds it as an experimental game. It gets no game-specific work, so it may not start or may crash, and it comes with no support.";
	const float bw = ImGui::CalcTextSize("+ Add a game").x + ImGui::GetStyle().FramePadding.x * 4, bh = ImGui::GetFrameHeight(), mr = em * (first ? 0.75f : 0.55f);
	ImGui::PushFont(nullptr, em * 1.15f); const ImVec2 ts = ImGui::CalcTextSize(title); ImGui::PopFont();
	ImVec2 p = ImGui::GetCursorScreenPos();
	if (first) {   /* the banner: mark, title and what it means on the left, the button on the right */
		const float textx = pad + mr * 2 + em * 0.9f, wrap = w - textx - bw - pad * 2;
		const ImVec2 bs = ImGui::CalcTextSize(body, nullptr, false, wrap);
		const float h = std::max(ts.y + em * 0.3f + bs.y, bh) + pad * 2;
		const ImVec2 q(p.x + w, p.y + h);
		dl->AddRectFilled(p, q, ui::u32(ui::experimental, 0.035f), r);
		dashed_box(dl, p, q, r, ui::u32(ui::experimental, 0.45f), em);
		ui::tier_mark(dl, ImVec2(p.x + pad + mr, p.y + h * 0.5f), mr, 1, ui::u32(ui::experimental, 0.9f));
		const float ty = p.y + (h - (ts.y + em * 0.3f + bs.y)) * 0.5f;
		ImGui::PushFont(nullptr, em * 1.15f); dl->AddText(ImVec2(p.x + textx, ty), ui::u32(ui::text), title); ImGui::PopFont();
		ImGui::SetCursorScreenPos(ImVec2(p.x + textx, ty + ts.y + em * 0.3f));
		ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + wrap); ImGui::PushStyleColor(ImGuiCol_Text, ui::muted); ImGui::TextWrapped("%s", body); ImGui::PopStyleColor(); ImGui::PopTextWrapPos();
		ImGui::SetCursorScreenPos(ImVec2(q.x - pad - bw, p.y + (h - bh) * 0.5f));
		ImGui::BeginDisabled(busy); if (ImGui::Button("+ Add a game", ImVec2(bw, 0))) g_add_open = true; ImGui::EndDisabled();
		ImGui::SetCursorScreenPos(p); ImGui::Dummy(ImVec2(w, h));
	} else {       /* the tile: a card's cover in size, the mark, "Add another game" and the button, centred */
		const float h = w * 544.0f / 960.0f; const ImVec2 q(p.x + w, p.y + h);
		const bool hov = ImGui::IsMouseHoveringRect(p, q) && !busy;
		dl->AddRectFilled(p, q, ui::u32(ui::experimental, hov ? 0.07f : 0.035f), r);
		dashed_box(dl, p, q, r, ui::u32(ui::experimental, hov ? 0.7f : 0.45f), em);
		float y = p.y + (h - (mr * 2 + em * 0.6f + ts.y + em * 0.9f + bh)) * 0.5f;
		ui::tier_mark(dl, ImVec2(p.x + w * 0.5f, y + mr), mr, 1, ui::u32(ui::experimental, 0.9f)); y += mr * 2 + em * 0.6f;
		ImGui::PushFont(nullptr, em * 1.15f); dl->AddText(ImVec2(p.x + (w - ts.x) * 0.5f, y), ui::u32(ui::text), title); ImGui::PopFont(); y += ts.y + em * 0.9f;
		ImGui::SetCursorScreenPos(ImVec2(p.x + (w - bw) * 0.5f, y));
		ImGui::BeginDisabled(busy); if (ImGui::Button("+ Add a game", ImVec2(bw, 0))) g_add_open = true; ImGui::EndDisabled();
		if (hov) ImGui::SetTooltip("%s", body);
		ImGui::SetCursorScreenPos(p); ImGui::Dummy(ImVec2(w, h));
	}
	ImGui::PopID();
}
/* ---- a game's card: its cover (pic0), icon, name, state, one primary action */
static std::string self_exe(void);   /* (below, with find_root) */
static void game_card(const Game &g, float w, float name_h) {
	const float em = ImGui::GetFontSize(), pad = em * 0.9f;
	const float img_h = w * 544.0f / 960.0f;
	const bool busy = g_task.running, mine = busy && std::find(g_task.games.begin(), g_task.games.end(), g.id) != g_task.games.end();
	ImGui::PushID(g.id.c_str());
	const int kind = g.tier == "enhanced" ? 0 : g.tier == "experimental" ? 1 : -1;   /* its tier mark (ui::tier_badge); none for compatible */
	ImGui::PushStyleColor(ImGuiCol_ChildBg, ui::card); ImGui::PushStyleColor(ImGuiCol_Border, kind == 0 ? ui::with_alpha(ui::accent, 0.45f) : ui::border);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGui::BeginChild("card", ImVec2(w, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY, ImGuiWindowFlags_NoScrollbar);
	ImDrawList *dl = ImGui::GetWindowDrawList();
	ImVec2 p = ImGui::GetCursorScreenPos();
	float rounding = ImGui::GetStyle().ChildRounding;
	Tex cover = g.cover.empty() ? Tex() : texture(g.cover), icon = g.icon.empty() ? Tex() : texture(g.icon);
	if (cover.t) {   /* filled, not stretched: a LiveArea background is 840x500, the card 960x544 */
		ImVec2 uv0(0, 0), uv1(1, 1); float box = w / img_h, ia = (float)cover.w / (float)cover.h;
		if (ia > box) { uv0.x = (1 - box / ia) * 0.5f; uv1.x = 1 - uv0.x; } else { uv0.y = (1 - ia / box) * 0.5f; uv1.y = 1 - uv0.y; }
		dl->AddImageRounded(tex_ref(cover), p, ImVec2(p.x + w, p.y + img_h), uv0, uv1, IM_COL32_WHITE, rounding, ImDrawFlags_RoundCornersTop);
	}
	else {   /* no art in this copy: a quiet panel with the title set large */
		dl->AddRectFilledMultiColor(p, ImVec2(p.x + w, p.y + img_h), ui::u32(ui::card_hi), ui::u32(ui::card_hi), ui::u32(ui::surface), ui::u32(ui::surface));
		ImGui::PushFont(nullptr, em * 1.9f);
		float wrap = w - em * 3;
		ImVec2 ts = ImGui::CalcTextSize(g.name.c_str(), nullptr, false, wrap);
		dl->AddText(nullptr, 0, ImVec2(p.x + (w - ts.x) * 0.5f, p.y + (img_h - ts.y) * 0.5f), ui::u32(ui::muted, 0.75f), g.name.c_str(), nullptr, wrap);
		ImGui::PopFont();
	}
	if (kind >= 0) {   /* the tier, over the cover's top-left corner; what it means on hover */
		const ImVec2 b(p.x + pad * 0.75f, p.y + pad * 0.75f), sz = ui::tier_badge(dl, b, kind);
		if (ImGui::IsMouseHoveringRect(b, ImVec2(b.x + sz.x, b.y + sz.y)) && ImGui::IsWindowHovered())
			ImGui::SetTooltip("%s", kind == 0 ? "Enhanced with Nativ: tested with each release, with extras made for this game."
			                                  : "Experimental: built from your copy with no game-specific work.\nIt may not start or may crash, and it comes with no support.");
	}
	if (icon.t) {   /* the icon over the cover's bottom-left corner */
		float s = em * 3.0f; ImVec2 a(p.x + pad, p.y + img_h - s * 0.6f);
		dl->AddRectFilled(ImVec2(a.x - 2, a.y - 2), ImVec2(a.x + s + 2, a.y + s + 2), ui::u32(ui::card), em * 0.5f);
		dl->AddImageRounded(tex_ref(icon), a, ImVec2(a.x + s, a.y + s), ImVec2(0, 0), ImVec2(1, 1), IM_COL32_WHITE, em * 0.45f);
	}
	ImGui::Dummy(ImVec2(w, img_h + em * 2.0f));   /* (room for the icon on every card, so they line up) */
	/* the text block, one height on every card: name (two lines at most), state, title ID */
	float y0 = ImGui::GetCursorPosY();
	ImGui::SetCursorPosX(pad);
	ImGui::PushTextWrapPos(w - pad);
	ImGui::PushFont(nullptr, em * 1.15f); ImGui::TextWrapped("%s", g.name.c_str()); ImGui::PopFont();
	ImGui::SetCursorPosY(y0 + name_h + ImGui::GetStyle().ItemSpacing.y);
	ImGui::SetCursorPosX(pad);
	if (mine) { ui::spinner(ui::accent); ImGui::TextDisabled("%s", task_status().c_str()); }
	else if (g.built) { ui::dot(ui::ready); ImGui::TextUnformatted("Ready to play"); vsync_card_status(g, w - pad); }
	else if (g.imported) { ui::dot(ui::warn); ImGui::TextUnformatted("Needs a one-time build"); }
	else { ui::dot(ui::border); ImGui::TextDisabled("Not added yet"); }
	ImGui::SetCursorPosX(pad);
	{	/* the title id and the version: this copy's, else what the pack plays; a chip when the pack recommends another */
		std::string line = g.id, rec = recommended_version(g), vs = played_versions(g);
		if (!g.pack) {}   /* (the badge says experimental) */
		else if (g.version == "unknown") line += "  ·  a version its pack doesn't play";
		else if (g.unsupported) line += "  ·  a version Nativ doesn't play yet";
		else if (g.imported && !g.version.empty() && g.version != "-") line += "  ·  " + (g.region.empty() ? "" : g.region + " ") + g.version;
		else if (!g.imported && !vs.empty()) line += "  ·  plays " + (g.region.empty() ? "" : g.region + " ") + vs;
		ImGui::TextDisabled("%s", line.c_str());
		if (g.imported && !rec.empty() && g.version != rec) {
			ImGui::SameLine();   /* (one unwrapped line of text, not a chip: every card's lines keep one height) */
			ImGui::PushTextWrapPos(-1.0f); ImGui::TextColored(ui::warn, "Update %s available", rec.c_str()); ImGui::PopTextWrapPos();   /* ("Update 1.12" beside the version read as the copy's own: a 1.00 copy was taken for 1.12) */
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("%s (this copy is %s).\nAdd it with + Add game: its update folder (ux0:patch/%s) or PKG,\nor search the folder you copied from your Vita.",
				                  (g.update_note.empty() ? "Version " + rec + " is recommended" : g.update_note).c_str(), g.version.c_str(), g.id.c_str());
		}
	}
	ImGui::PopTextWrapPos();
	ImGui::Dummy(ImVec2(0, em * 0.2f));
	ImGui::SetCursorPosX(pad);
	float bw = w - pad * 2, more = ImGui::GetFrameHeight();
	ImGui::BeginDisabled(busy);
	if (g.built) { if (ui::primary_button("Play", ImVec2(bw - more - ImGui::GetStyle().ItemSpacing.x, 0))) start_play(g); ImGui::SameLine(); }
	else if (g.unsupported) {   /* the click is the player's choice to try it: from now on it builds without the pack's hooks */
		if (ImGui::Button("Try it anyway", ImVec2(bw - more - ImGui::GetStyle().ItemSpacing.x, 0))) start_experimental(g);
		if (ImGui::IsItemHovered()) ImGui::SetTooltip("This version isn't one %s's game pack was made for.\nTried anyway it plays without the pack's game-specific work (hooks):\nexperimental, so it may not start or may crash, and it comes with no support.", g.name.c_str());
		ImGui::SameLine();
	}
	else if (g.imported) { if (ui::primary_button("Build", ImVec2(bw - more - ImGui::GetStyle().ItemSpacing.x, 0))) start_build(g); ImGui::SameLine(); }
	else { if (ImGui::Button("Add your copy…", ImVec2(bw - more - ImGui::GetStyle().ItemSpacing.x, 0))) g_add_open = true; ImGui::SameLine(); }
	ImGui::EndDisabled();
	{	/* the "more" button: three dots, drawn (the font may have no ellipsis glyph) */
		if (ImGui::Button("##more", ImVec2(more, 0))) ImGui::OpenPopup("more");
		ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax(), m((a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f);
		for (int k = -1; k <= 1; k++) dl->AddCircleFilled(ImVec2(m.x + k * em * 0.32f, m.y), em * 0.09f, ui::u32(ui::text, 0.8f));
	}
	if (ImGui::BeginPopup("more")) {
		ImGui::BeginDisabled(busy || !g.imported);
		if (ImGui::MenuItem(g.built ? "Rebuild" : "Build")) start_build(g);
		ImGui::EndDisabled();
		ImGui::BeginDisabled(!g.imported);
		if (ImGui::MenuItem("Game settings…")) { make_dir(g_dump + "/decrypted/" + g.id + "/recomp"); g_game_settings = g.id; }
		ImGui::EndDisabled();
		if (ImGui::MenuItem("Show its folder")) open_folder(g_dump + "/decrypted/" + g.id);
		ImGui::BeginDisabled(busy || !g.imported);
		if (ImGui::MenuItem("Add to Steam")) {   /* (a non-Steam game starting it with --play: Steam's Game Mode, a Steam Deck) */
			Step s = step("Adding it to Steam", vitarecomp({"steam", g.id})); s.env.push_back("NATIV_LAUNCHER_EXE=" + self_exe());
			task_start("Adding " + g.name + " to Steam", "steam", g.id, {s});
		}
		ImGui::EndDisabled();
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) ImGui::SetTooltip("Adds it to Steam as a non-Steam game, with its own art, so Steam (and a Steam Deck's\nGame Mode) can start it. Close Steam first: it rewrites its list when it quits.");
		ImGui::BeginDisabled(busy);
		if (ImGui::MenuItem("Report a problem…"))   /* (the logs, settings and F5 pictures in one zip, shown in its folder) */
			task_start("Making a bug report for " + g.name, "report", g.id, {step("Collecting the logs and settings", vitarecomp({"report", g.id}))});
		ImGui::EndDisabled();
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
			ImGui::SetTooltip("One zip of this game's logs, your settings and the pictures from your last F5,\nto send with a description of what happened. No game files, saves or keys.");
		ImGui::EndPopup();
	}
	ImGui::Dummy(ImVec2(0, pad * 0.4f));
	ImGui::EndChild();
	ImGui::PopStyleVar(); ImGui::PopStyleColor(2);
	ImGui::PopID();
}

/* ---- the window */
static bool launcher_motion() {
#ifdef _WIN32
    BOOL enabled = TRUE;
    return !SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&enabled,0) || enabled;
#else
    return true;
#endif
}

static void cod_controls_page(const SetTarget &t) {
	static const int screenshot_view = []() {
		const char *value = getenv("ATIV_SHOT_UI");
		return getenv("ATIV_SHOT") && value && !strncmp(value, "page:4:", 7) ? atoi(value + 7) : 1;
	}();
	static int source = screenshot_view == 2 ? 1 : 0;
	static const char *const sources[] = {"Keyboard & mouse", "Controller"};
	ImGui::SetNextItemWidth(14 * ImGui::GetFontSize());
	if (ImGui::BeginCombo("Binding source", sources[source])) {
		for (int i = 0; i < IM_ARRAYSIZE(sources); ++i) {
			if (ImGui::Selectable(sources[i], i == source)) source = i;
			if (i == source) ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}
	cod_controller_source(source == 1);
	ImGui::TextDisabled("%s", atoi(tget(t, "bindings_own", "0").c_str()) != 0 ?
		"Bindings for this game" : "Shared bindings. Edits are saved for this game.");
	ImGui::Spacing();
	CodControlRequest request = source == 0 ? cod_keyboard_editor(t) : cod_controller_editor(t);
	if (source == 0 && ImGui::CollapsingHeader("Mouse buttons", screenshot_view == 3 ? ImGuiTreeNodeFlags_DefaultOpen : 0))
		cod_mouse_editor(t);
	if (request.device) ImGui::SetNextItemOpen(true);
	if (ImGui::CollapsingHeader("Device settings", screenshot_view == 0 ? ImGuiTreeNodeFlags_DefaultOpen : 0)) {
		if (request.device) ImGui::SetScrollHereY(.15f);
		settings_rows(1, t, true, 4);
	}
	if (request.touch) ImGui::SetNextItemOpen(true);
	if (ImGui::CollapsingHeader("Touch controls", screenshot_view == 4 ? ImGuiTreeNodeFlags_DefaultOpen : 0)) {
		if (request.touch) ImGui::SetScrollHereY(.15f);
		const int pad_action = cod_touch_editor(t);
		if (pad_action >= 0) request.pad_action = pad_action;
	}
	cod_controller_assignment(t, request.pad_action);
}

static std::string cod_preset_path(const SetTarget &t, const char *group, int slot) {
	return t.path + "." + group + "-" + std::to_string(slot) + ".ini";
}

static void cod_preset_row(const SetTarget &t, const char *group, const char *original, bool modern,
                          const Ini &defaults, Ini (*capture)(const Ini &) = nullptr) {
	static int hud_slot, image_slot;
	static std::string hud_status, image_status;
	int &slot = modern ? hud_slot : image_slot;
	std::string &status = modern ? hud_status : image_status;
	const int count = 6 + (modern ? 1 : 0);
	const auto label = [=](int index) -> std::string {
		if (index == 0) return original;
		if (modern && index == 1) return "Modern (my layout)";
		return "Custom " + std::to_string(index - (modern ? 1 : 0));
	};
	ImGui::PushID(group);
	ImGui::SetNextItemWidth(std::min(ImGui::GetContentRegionAvail().x, 14 * ImGui::GetFontSize()));
	if (ImGui::BeginCombo("##preset", label(slot).c_str())) {
		for (int i = 0; i < count; ++i) if (ImGui::Selectable(label(i).c_str(), i == slot)) { slot = i; status.clear(); }
		ImGui::EndCombo();
	}
	ImGui::SameLine();
	if (ImGui::Button("Apply preset")) {
		const Ini stored = slot ? ini_load(cod_preset_path(t, group, slot)) : defaults;
		if (stored.kv.empty()) status = "This slot is empty.";
		else {
			for (const auto &entry : defaults.kv) {
				const std::string *v = ini_find(stored, entry.first);
				target_write(t, entry.first, v ? *v : entry.second);
			}
			status = "Preset applied. Save or Play to use it in the game.";
		}
	}
	ImGui::SameLine();
	ImGui::BeginDisabled(!slot || !g_settings_writable);
	if (ImGui::Button("Save current to slot")) {
		Ini stored = capture ? capture(*t.x) : Ini{};
		if (!capture) for (const auto &entry : defaults.kv)
			ini_set(stored, entry.first, tget(t, entry.first.c_str(), entry.second.c_str()));
		status = ini_save(stored, cod_preset_path(t, group, slot), "# Black Ops Declassified preset") ?
		         "Preset saved." : "Could not save this preset.";
	}
	ImGui::EndDisabled();
	if (!status.empty()) ImGui::TextWrapped("%s", status.c_str());
	ImGui::PopID();
}

static void cod_display_page(const SetTarget &t) {
	ui::heading("Image calibration", 1.15f * ImGui::GetFontSize());
	static const Ini defaults = [] {
		Ini values;
		for (const CodBodDisplayOption &option : codbod_display_options) ini_set(values, option.key, fmt_g(option.neutral));
		return values;
	}();
	cod_preset_row(t, "image", "Original", false, defaults);
	if (!ui::rows_begin("image calibration")) return;
	for (int i = 0; i < CODBOD_DISPLAY_OPTIONS; i++) {
		const CodBodDisplayOption &option = codbod_display_options[i];
		ui::row(option.label, option.help);
		const std::string text = tget(t, option.key, "");
		float level = codbod_display_parse(i, text.c_str());
		ImGui::PushID(option.key);
		ImGui::SetNextItemWidth(-FLT_MIN);
		if (ImGui::SliderFloat("##level", &level, option.low, option.high, option.format, ImGuiSliderFlags_AlwaysClamp))
			ini_set(*t.x, option.key, fmt_g(level));
		if (ImGui::IsItemDeactivatedAfterEdit()) target_write(t, option.key, tget(t, option.key, ""));
		ImGui::PopID();
	}
	ui::rows_end();
}

static std::string cod_hud_key(int element, const char *suffix = "") {
	return std::string("codbod_hud_") + codbod_hud_widgets[element].id + suffix;
}

static Ini cod_hud_snapshot(const Ini &settings) {
	Ini result;
	bool linked_compass = true, linked_stars = true;
	for (const char *suffix : {"", "_x", "_y", "_scale"}) {
		linked_compass &= !ini_find(settings, cod_hud_key(CODBOD_COMPASS, suffix));
		linked_stars &= !ini_find(settings, cod_hud_key(CODBOD_STARS, suffix));
	}
	for (int i = 0; i < CODBOD_HUD_COUNT; i++) {
		for (const char *suffix : {"", "_x", "_y", "_scale"}) {
			const std::string key = cod_hud_key(i, suffix);
			const std::string *stored = ini_find(settings, key);
			if (linked_compass && i == CODBOD_COMPASS && strcmp(suffix, "_scale"))
				stored = ini_find(settings, cod_hud_key(CODBOD_MAP, suffix));
			if (linked_stars && i == CODBOD_STARS)
				stored = ini_find(settings, cod_hud_key(CODBOD_STATUS, suffix));
			const char *fallback = !*suffix ? (codbod_hud_default_visible(i) ? "1" : "0") :
			                       !strcmp(suffix, "_scale") ? (i == CODBOD_INTERACT ? "70" : "100") : "0";
			ini_set(result, key, stored ? *stored : fallback);
		}
	}
	const std::string *outline = ini_find(settings, CODBOD_HUD_SLOT_LINES_KEY);
	ini_set(result, CODBOD_HUD_SLOT_LINES_KEY, outline ? *outline : "0");
	return result;
}

static void cod_hud_sample(int index, ImVec2 min, ImVec2 max) {
	if (index < 0 || index >= CODBOD_HUD_COUNT) return;
	ImDrawList *draw = ImGui::GetWindowDrawList();
	if (index >= CODBOD_WEAPON_NAME) {
		const ImVec2 center((min.x + max.x) * .5f, (min.y + max.y) * .5f);
		const ImU32 color = ui::u32(ui::text);
		draw->AddRectFilled(min, max, ui::u32(ui::surface));
		if (index == CODBOD_POSTURE) {
			const float size = (max.y - min.y) * .86f;
			const float scale = std::min(size / CODBOD_STANCE_HEIGHT, (max.x - min.x) / CODBOD_STANCE_WIDTH);
			if (!codbod_draw_stance_sprite(draw, center, scale, 2, CODBOD_STANCE_WOODS, 255))
				codbod_posture_art(draw, {center.x - size * .5f, center.y - size * .5f}, size, 2, IM_COL32_WHITE);
		} else if (index == CODBOD_NVG_MASK) {
			draw->AddRectFilled(min, max, IM_COL32(19, 51, 30, 255));
			for (float y = min.y + 3; y < max.y; y += 4)
				draw->AddLine({min.x, y}, {max.x, y}, IM_COL32(106, 175, 111, 95));
		} else {
			const char *label = index == CODBOD_STARS ? "Stars" :
			                    index == CODBOD_WEAPON_NAME ? "Weapon name" :
			                    index == CODBOD_WEAPON_KEY ? "Switch" :
			                    index == CODBOD_NVG_KEY ? "Right" :
			                    index == CODBOD_MODULE_KEY ? "Left" : "Alt + LMB";
			float size = std::min(ImGui::GetFontSize(), (max.y - min.y) * .43f);
			ImFont *font = ImGui::GetFont();
			ImVec2 extent = font->CalcTextSizeA(size, FLT_MAX, 0, label);
			if (extent.x > (max.x - min.x) * .9f) {
				size *= (max.x - min.x) * .9f / extent.x;
				extent = font->CalcTextSizeA(size, FLT_MAX, 0, label);
			}
			draw->AddText(font, size, {center.x - extent.x * .5f, center.y - extent.y * .5f}, color, label);
		}
		return;
	}
	const char *directory = SDL_GetBasePath();
	const Tex atlas = directory ? texture(std::string(directory) + "hud-sample-atlas.png") : Tex{};
	if (!atlas.t || atlas.h < 56) return;
	const float x = (float)(index % 6), y = (float)(index / 6);
	const float rows = (float)atlas.h / 56;
	if (y < rows) draw->AddImage(tex_ref(atlas), min, max, ImVec2(x / 6, y / rows), ImVec2((x + 1) / 6, (y + 1) / rows));
}

static void cod_hud_page(const SetTarget &t) {
	static const Ini standard = [] {
		Ini values = cod_hud_snapshot(Ini{});
		ini_set(values, CODBOD_HUD_SLOT_LINES_KEY, "1");
		ini_set(values, cod_hud_key(CODBOD_RAIL), "1");
		return values;
	}();
	const std::string modern = cod_preset_path(t, "hud", 1);
	if (!getenv("ATIV_SHOT") && g_settings_writable && !exists(modern))
		ini_save(cod_hud_snapshot(ini_load(t.path)), modern, "# Black Ops Declassified Modern HUD");
	cod_preset_row(t, "hud", "Standard", true, standard, cod_hud_snapshot);
	ImGui::Spacing();
	const float em = ImGui::GetFontSize();
	const ImVec2 native(960, 544);
	const float available = ImGui::GetContentRegionAvail().x;
	const bool adjacent = available >= 39 * em;
	const float width = std::min(adjacent ? available * 0.54f : available, 32 * em);
	const ImVec2 size(width, width * native.y / native.x);
	const ImVec2 origin = ImGui::GetCursorScreenPos(), end(origin.x + size.x, origin.y + size.y);
	static int selected = CODBOD_MAP, drag = -1;
	static ImVec2 initial;
	const auto key = [](int element, const char *suffix = "") { return cod_hud_key(element, suffix); };
	bool linked_compass = true;
	for (const char *suffix : {"", "_x", "_y", "_scale"})
		if (ini_find(*t.x, key(CODBOD_COMPASS, suffix))) linked_compass = false;
	const CodBodHudWidget &map = codbod_hud_widgets[CODBOD_MAP], &compass = codbod_hud_widgets[CODBOD_COMPASS];
	const CodBodHudWidget legacy_map = {map.id, map.label, map.caption,
		std::min(map.left, compass.left), std::max(map.right, compass.right),
		std::min(map.top, compass.top), std::max(map.bottom, compass.bottom)};
	const auto is_linked = [&](int element) { return linked_compass && (element == CODBOD_MAP || element == CODBOD_COMPASS); };
	const auto number = [&](int element, const char *suffix, const char *fallback) {
		return strtof(tget(t, key(element, suffix).c_str(), fallback).c_str(), nullptr);
	};
	const auto scale_factor = [&](int element) {
		return linked_compass && element == CODBOD_COMPASS ? 1.0f : codbod_hud_scale_factor(number(element, "_scale", "100"));
	};
	const auto limits = [&](int element, bool vertical) {
		const CodBodHudWidget &item = is_linked(element) ? legacy_map : codbod_hud_widgets[element];
		const float extent = vertical ? native.y : native.x;
		ImVec2 range;
		codbod_hud_offset_limits(vertical ? item.top : item.left, vertical ? item.bottom : item.right,
		                         extent, scale_factor(element), &range.x, &range.y);
		return ImVec2(100 * range.x / extent, 100 * range.y / extent);
	};
	const auto move = [&](int element) {
		const bool linked = is_linked(element);
		const CodBodHudWidget &item = linked ? legacy_map : codbod_hud_widgets[element];
		const float scale = scale_factor(element);
		const int source = linked ? CODBOD_MAP : element;
		return ImVec2(codbod_hud_offset(number(source, "_x", "0"), item.left, item.right, native.x, scale),
		              codbod_hud_offset(number(source, "_y", "0"), item.top, item.bottom, native.y, scale));
	};
	const auto bounds = [&](int element, ImVec2 &a, ImVec2 &b) {
		const CodBodHudWidget &item = codbod_hud_widgets[element];
		const float scale = scale_factor(element);
		const ImVec2 shift = move(element);
		const ImVec2 center((item.left + item.right) * 0.5f + shift.x, (item.top + item.bottom) * 0.5f + shift.y);
		const ImVec2 radius((item.right - item.left) * 0.5f * scale, (item.bottom - item.top) * 0.5f * scale);
		a = ImVec2(origin.x + size.x * (center.x - radius.x) / native.x, origin.y + size.y * (center.y - radius.y) / native.y);
		b = ImVec2(origin.x + size.x * (center.x + radius.x) / native.x, origin.y + size.y * (center.y + radius.y) / native.y);
	};
	const auto visible = [&](int element) {
		const int source = is_linked(element) ? CODBOD_MAP : element;
		return atoi(tget(t, key(source).c_str(), codbod_hud_default_visible(source) ? "1" : "0").c_str()) != 0;
	};
	const auto separate_compass = [&](int element) {
		if (!is_linked(element)) return;
		/* Keep the old combined position until either part is actually edited. */
		const ImVec2 shift = move(CODBOD_COMPASS);
		const std::string x = fmt_g(100 * shift.x / native.x), y = fmt_g(100 * shift.y / native.y);
		target_write(t, key(CODBOD_COMPASS), visible(CODBOD_MAP) ? "1" : "0");
		target_write(t, key(CODBOD_COMPASS, "_x"), x);
		target_write(t, key(CODBOD_COMPASS, "_y"), y);
		target_write(t, key(CODBOD_COMPASS, "_scale"), "100");
		target_write(t, key(CODBOD_MAP, "_x"), x);
		target_write(t, key(CODBOD_MAP, "_y"), y);
		linked_compass = false;
	};
	const auto write = [&](int element, const char *suffix, const std::string &value) {
		separate_compass(element);
		target_write(t, key(element, suffix), value);
	};
	const auto reset = [&](int element) {
		write(element, "", codbod_hud_default_visible(element) ? "1" : "0");
		write(element, "_x", "0");
		write(element, "_y", "0");
		write(element, "_scale", "100");
	};
	ImGui::BeginGroup();
	ImGui::InvisibleButton("Mission HUD preview", size);
	const bool active = ImGui::IsItemActive(), started = ImGui::IsItemActivated();
	const ImGuiIO &io = ImGui::GetIO();
	if (started) {
		drag = -1;
		float smallest = FLT_MAX;
		for (int i = 0; i < CODBOD_HUD_COUNT; i++) {
			ImVec2 a, b;
			bounds(i, a, b);
			if (io.MousePos.x < a.x || io.MousePos.x > b.x || io.MousePos.y < a.y || io.MousePos.y > b.y) continue;
			const float area = (b.x - a.x) * (b.y - a.y);
			if (area > smallest || (area == smallest && i != selected)) continue;
			smallest = area;
			drag = i;
		}
		if (drag >= 0) {
			selected = drag;
			initial = move(drag);
		}
	}
	if (active && drag >= 0 && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
		separate_compass(drag);
		const ImVec2 delta = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left, 0);
		const auto drag_axis = [&](const char *axis, float value) {
			const ImVec2 range = limits(drag, axis[1] == 'y');
			write(drag, axis, fmt_g(std::clamp(roundf(value * 10) / 10, range.x, range.y)));
		};
		drag_axis("_x", 100 * (initial.x / native.x + delta.x / size.x));
		drag_axis("_y", 100 * (initial.y / native.y + delta.y / size.y));
	}
	if (!active) drag = -1;

	ImDrawList *draw = ImGui::GetWindowDrawList();
	draw->AddRectFilled(origin, end, ui::u32(ui::bg));
	const ImVec2 middle(origin.x + size.x * 0.5f, origin.y + size.y * 0.5f);
	draw->AddLine(ImVec2(origin.x, middle.y), ImVec2(end.x, middle.y), ui::u32(ui::muted, 0.17f));
	draw->AddLine(ImVec2(middle.x, origin.y), ImVec2(middle.x, end.y), ui::u32(ui::muted, 0.17f));
	draw->PushClipRect(origin, end, true);
	const auto box = [&](int i, bool highlight) {
		ImVec2 a, b;
		bounds(i, a, b);
		const bool on = visible(i);
		if (highlight) draw->AddRectFilled(a, b, ui::u32(ui::accent, on ? 0.15f : 0.06f));
		draw->AddRect(a, b, ui::u32(highlight ? ui::accent : ui::muted, highlight ? 1.0f : on ? 0.58f : 0.22f));
	};
	for (int i = 0; i < CODBOD_HUD_COUNT; i++) if (i != selected) box(i, false);
	box(selected, true);
	struct { ImVec2 a, b; } captions[CODBOD_HUD_COUNT];
	int caption_count = 0;
	const auto caption = [&](int i, bool highlight) {
		const char *text = codbod_hud_widgets[i].caption;
		ImVec2 a, b;
		bounds(i, a, b);
		const ImVec2 label = ImGui::CalcTextSize(text);
		const float scale = std::min({1.0f, (b.x - a.x - 4) / label.x, (b.y - a.y - 2) / label.y});
		if (scale * em < 10) return;
		const ImVec2 pos((a.x + b.x - label.x * scale) * 0.5f, (a.y + b.y - label.y * scale) * 0.5f);
		const ImVec2 label_a(pos.x - 2, pos.y), label_b(pos.x + label.x * scale + 2, pos.y + label.y * scale);
		for (int c = 0; c < caption_count; c++) {
			const auto &prev = captions[c];
			if (label_a.x < prev.b.x && label_b.x > prev.a.x && label_a.y < prev.b.y && label_b.y > prev.a.y) return;
		}
		captions[caption_count++] = {label_a, label_b};
		if (highlight) draw->AddRectFilled(label_a, label_b, ui::u32(ui::bg, 0.82f));
		draw->AddText(ImGui::GetFont(), em * scale, pos, ui::u32(highlight ? ui::text : ui::muted, visible(i) ? 1.0f : 0.45f), text);
	};
	caption(selected, true);
	for (int i = 0; i < CODBOD_HUD_COUNT; i++) if (i != selected) caption(i, false);
	draw->PopClipRect();
	draw->AddRect(origin, end, ui::u32(ui::muted, 0.45f));
	ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + size.x);
	ImGui::TextDisabled("Drag to move. Use the element list to select overlapping boxes.");
	ImGui::PopTextWrapPos();
	ImGui::EndGroup();
	if (adjacent) ImGui::SameLine(0, em);
	ImGui::BeginGroup();
	const float panel_width = ImGui::GetContentRegionAvail().x;
	ImGui::PushItemWidth(panel_width * 0.64f);
	if (ImGui::BeginCombo("Element", codbod_hud_widgets[selected].label, ImGuiComboFlags_HeightLarge)) {
		for (int i = 0; i < CODBOD_HUD_COUNT; i++) {
			if (ImGui::Selectable(codbod_hud_widgets[i].label, selected == i, 0, ImVec2(15 * em, 2.4f * em))) selected = i;
			const ImVec2 end = ImGui::GetItemRectMax(), start = ImGui::GetItemRectMin();
			cod_hud_sample(i, ImVec2(end.x - 4.1f * em, start.y + 2), ImVec2(end.x - 2, start.y + 2.3f * em));
			if (selected == i) ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}
	const ImVec2 sample = ImGui::GetCursorScreenPos();
	cod_hud_sample(selected, sample, ImVec2(sample.x + 7.5f * em, sample.y + 4.2f * em));
	ImGui::Dummy(ImVec2(7.5f * em, 4.2f * em));
	ImGui::PushID(selected);
	bool shown = visible(selected);
	if (ImGui::Checkbox("Visible", &shown)) write(selected, "", shown ? "1" : "0");
	float scale = 100 * scale_factor(selected);
	if (ImGui::SliderFloat("Size", &scale, CODBOD_HUD_MIN_SCALE, CODBOD_HUD_MAX_SCALE, "%.0f%%", ImGuiSliderFlags_AlwaysClamp))
		write(selected, "_scale", fmt_g(scale));
	const ImVec2 shift = move(selected);
	float x = 100 * shift.x / native.x, y = 100 * shift.y / native.y;
	const ImVec2 horizontal = limits(selected, false), vertical = limits(selected, true);
	if (ImGui::DragFloat("Horizontal offset", &x, 0.25f, horizontal.x, horizontal.y, "%.1f%%", ImGuiSliderFlags_AlwaysClamp)) write(selected, "_x", fmt_g(x));
	if (ImGui::DragFloat("Vertical offset", &y, 0.25f, vertical.x, vertical.y, "%.1f%%", ImGuiSliderFlags_AlwaysClamp)) write(selected, "_y", fmt_g(y));
	ImGui::PopID();
	if (ImGui::Button("Reset element")) reset(selected);
	if (panel_width >= 19 * em) ImGui::SameLine();
	if (ImGui::Button("Restore HUD defaults")) {
		for (int i = 0; i < CODBOD_HUD_COUNT; i++) reset(i);
		target_write(t, CODBOD_HUD_SLOT_LINES_KEY, "0");
	}
	bool lines = atoi(tget(t, CODBOD_HUD_SLOT_LINES_KEY, "0").c_str()) != 0;
	if (ImGui::Checkbox("Grenade and knife outlines", &lines))
		target_write(t, CODBOD_HUD_SLOT_LINES_KEY, lines ? "1" : "0");
	ImGui::PopItemWidth();
	ImGui::TextDisabled("Save or Play applies changes on launch.");
	ImGui::EndGroup();
}

static void cod_trophies_page(const std::string &id, bool refresh) {
	using namespace codbod_trophies;
	static int language_override = -1;
	static Catalog catalog;
	static ProgressCounts saved_progress{};
	static std::filesystem::path prior_title, prior_fs;
	static bool prior_language = false;
	static Uint64 next_poll = 0;

	const auto title = std::filesystem::u8path(g_dump) / "decrypted" / id;
	const char *active_fs = getenv("RECOMP_FS");
	const auto fs = active_fs && *active_fs ? std::filesystem::u8path(active_fs) : title / "recomp" / "fs";
	const Uint64 now = SDL_GetTicks();
	static bool preferred_russian = false;
	if (refresh || title != prior_title || fs != prior_fs || now >= next_poll) {
		preferred_russian = codbod_preferred_russian(ini_load(game_settings_path(id)));
	}
	bool russian = language_override < 0 ? preferred_russian : language_override != 0;
	if (ImGui::SmallButton(russian ? "English##trophy_language" : "Русский##trophy_language")) {
		russian = !russian;
		language_override = russian ? 1 : 0;
	}
	const bool changed_catalog = title != prior_title || russian != prior_language;
	if (changed_catalog || (refresh && catalog.trophies.empty())) {
		catalog = load_catalog(title, russian);
		prior_title = title;
		prior_language = russian;
	}
	if (changed_catalog || refresh || fs != prior_fs || now >= next_poll) {
		refresh_unlocks(catalog, fs);
		saved_progress = read_progress(fs / "savedata0" / "profile.dat");
		prior_fs = fs;
		next_poll = now + 1000;
	}

	const auto icon = [&](const Trophy &trophy) -> Tex {
		if (trophy.icon_png.empty()) return {};
		const auto key = "trophy:" + title.u8string() + ":" + std::to_string(trophy.id) + (trophy.earned_tick ? ":earned" : ":locked");
		const auto it = g_tex.find(key);
		if (it != g_tex.end()) return it->second;
		const Tex image = upload_rgba_texture(codbod_trophy_ui::load_art(trophy));
		return g_tex.emplace(key, image).first->second;
	};
	const auto progress = [&](const Trophy &trophy) -> CodBodTrophyProgress {
		const auto [current, target] = saved_progress[trophy.id];
		using Metric = CodBodTrophyMetric;
		const auto kind = trophy.id == 30 ? Metric::WavesCleared :
			(trophy.id == 3 || trophy.id == 4 || trophy.id == 7) ? Metric::BestAttempt : Metric::Count;
		return {current, target, kind};
	};
	codbod_trophy_page(catalog, russian, icon, progress);
}

static void hub_ui(SDL_Window *win) {
	const ImGuiViewport *vp = ImGui::GetMainViewport();
	const float em = ImGui::GetFontSize();
	ImGui::SetNextWindowPos(vp->WorkPos); ImGui::SetNextWindowSize(vp->WorkSize);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f); ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
	ImGui::Begin("##hub", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus);
	ImGui::PopStyleVar(2);
	const bool busy = g_task.running, narrow = vp->WorkSize.x < 44 * em;

	const Game *featured = nullptr;
    for (const Game &g : g_games) if (g.id == "PCSB00232") featured = &g;
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const ImVec2 extent = ImGui::GetContentRegionAvail();
    const float width = extent.x;
    static int page = []() {
        const char *v=getenv("ATIV_SHOT_UI");
        return getenv("ATIV_SHOT") && v && !strncmp(v,"page:",5) ? std::clamp(atoi(v+5),0,13) : -1;
    }();
    const bool ready = featured && featured->built;
    static std::string status;
    const auto save = [&]() {
        while (!edits.empty()) {
            auto entry = edits.begin();
            Ini disk = ini_load(entry->first);
            for (auto &e : entry->second.kv) ini_set(disk, e.first, e.second);
            if (!ini_save(disk, entry->first, entry->first == shared_path() ? SHARED_HEADER : GAME_HEADER)) {
                status = "Could not save settings";
                return false;
            }
            edits.erase(entry);
        }
        status = "Settings saved";
        return true;
    };
    const auto quit = [] {
        SDL_Event event{};
        event.type = SDL_EVENT_QUIT;
        SDL_PushEvent(&event);
    };
    static bool home_refresh = true;
    static unsigned home_revision = 0;
    static bool russian = false;
    static std::string profile_name;
    using reclassified::Action;
    static Action group = page == 0 || page == 8 ? Action::Information : page == 13 ? Action::Profile : Action::Settings;
    static const bool motion = launcher_motion();
    static codbod_profile_dashboard::View profile_view;
    static std::vector<CodBodProfileChoice> user_profiles;
    static double account_left = -1;
    static double profile_entered = -1, profile_exit = -1;
    static float profile_close_from = 1;
    static bool account_open, account_pinned, account_focus, account_create, account_suppressed, reopen_account;
    static int profile_avatar_mode, profile_avatar_tone;
    static char new_profile_name[49] = {};
    constexpr double profile_duration = .275;
    if (page != 13) profile_exit = -1;
    if (profile_exit >= 0 && ImGui::GetTime()-profile_exit>=profile_duration) {
        profile_exit = -1;
        page = -1;
        home_refresh = true;
        reopen_account = true;
    }
    const bool home = page < 0;
    const bool profiles_ready = codbod_profiles_available();
    const bool compact = width < 47 * em;
    const float rail = home || !compact ? std::clamp(width*.31f,em*11,em*23.4f) : 0;
    if (home_refresh || home_revision != g_codbod_profile_revision) {
        Ini ini = ini_load(shared_path());
        if (featured && featured->imported)
            for (const auto &entry : ini_load(game_settings_path(featured->id)).kv)
                ini_set(ini, entry.first, entry.second);
        russian = codbod_preferred_russian(ini);
        profile_name = codbod_profile_line(g_codbod_profile_root + "/profile-name.txt");
        if (profile_name.empty() && g_codbod_profile_id == "default") profile_name = online_name(ini);
        const auto *avatar_setting = ini_find(ini,"codbod_profile_avatar");
        profile_avatar_mode = avatar_setting ? std::clamp(atoi(avatar_setting->c_str()),0,3) : 0;
        const auto *tone_setting = ini_find(ini,"codbod_profile_avatar_tone");
        profile_avatar_tone = tone_setting ? std::clamp(atoi(tone_setting->c_str()),0,3) : profile_avatar_mode;
        if (profiles_ready) user_profiles = codbod_profile_choices();
        if (profile_name.empty()) profile_name = russian ? "Профиль" : "Profile";
        home_revision = g_codbod_profile_revision;
        home_refresh = false;
    }
    static const auto portrait = [] {
        std::string path = g_root + "/assets/brand/" + reclassified::cover_file;
        const char *base = SDL_GetBasePath();
        if (base && exists(std::string(base)+reclassified::cover_file)) path = std::string(base)+reclassified::cover_file;
        const Tex main = texture(path);
        return std::pair<Tex,Tex>{main,blurred_cover(path,main)};
    }();
    const reclassified::Cover art{portrait.first,portrait.second,origin,extent};
    static const Tex wordmark = [] {
        SDL_IOStream *bytes = SDL_IOFromConstMem(reclassified::wordmark_png, sizeof reclassified::wordmark_png);
        return g_tex["embedded:reclassified-wordmark"] =
            upload_rgba_texture(bytes ? SDL_LoadPNG_IO(bytes, true) : nullptr);
    }();
    const float profile_right = origin.x+width-23.f*em/16.f;
    const auto show_account = [&](bool pin) {
        if (!account_open) account_create = false;
        account_open = true;
        account_pinned |= pin;
        account_focus |= pin;
        account_left = -1;
    };
    const auto hide_account = [&] {
        account_open = account_pinned = account_focus = false;
        account_left = -1;
        ImGui::SetWindowFocus("##hub");
    };
    if (reopen_account) {
        reopen_account = false;
        if (home) show_account(true);
    }
    bool profile_corner_pressed = false;
    bool profile_hovered = false;
    switch (reclassified::shell(art,wordmark,profile_name,profile_avatar_mode,profile_avatar_tone,account_open,
                                russian,ready && !busy,motion,home || page==13,home ? Action::None : group,rail,profile_hovered)) {
        case Action::Play:
            if (account_open) hide_account();
            if (save()) start_play(*featured);
            break;
        case Action::Settings:
            if (account_open) hide_account();
            if (home || group != Action::Settings) page = 2;
            group = Action::Settings;
            break;
        case Action::Information:
            if (account_open) hide_account();
            if (home || group != Action::Information) page = 8;
            group = Action::Information;
            break;
        case Action::Profile:
            if (page==13) profile_corner_pressed = true;
            else if (account_open && account_pinned) {
                hide_account();
                account_suppressed = profile_hovered;
            } else show_account(true);
            break;
        case Action::Close:
            if (account_open) hide_account();
            ImGui::OpenPopup("Quit launcher?");
            break;
        case Action::None:
            break;
    }
    if (!profile_hovered) account_suppressed = false;
    const bool other_popup = ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel);
    if (home && profile_hovered && !account_open && !account_suppressed && !other_popup) show_account(false);
    const bool account_escape = account_open && ImGui::IsKeyPressed(ImGuiKey_Escape,false) && !ImGui::IsAnyItemActive();
    if (account_escape) {
        hide_account();
        account_suppressed = profile_hovered;
    }
    const float amount = reclassified::animated(ImGui::GetID("account menu reveal"),account_open,motion,.18f,reclassified::arrive);
    if (account_open || amount>.001f) {
        ImGui::SetNextWindowPos(ImVec2(profile_right,origin.y+(74.f-5.f*(1.f-amount))*em/16.f),ImGuiCond_Always,ImVec2(1.f,0.f));
        ImGui::SetNextWindowSize(ImVec2(std::min(em*17.75f,extent.x-em*3),0),ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(0);
        if (account_focus) {
            ImGui::SetNextWindowFocus();
            account_focus = false;
        }
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(em*.5f,em*.5f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize,0);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,ImVec2(em*.45f,em*.20f));
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha,amount);
        const auto flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_AlwaysAutoResize;
        bool in_account = false;
        if (ImGui::Begin("##account-menu",nullptr,flags | (account_open ? 0 : ImGuiWindowFlags_NoInputs))) {
            const auto corner = ImGui::GetWindowPos(), dimensions = ImGui::GetWindowSize();
            reclassified::glass(*ImGui::GetWindowDrawList(),art,corner,ImVec2(corner.x+dimensions.x,corner.y+dimensions.y),
                                em*.88f,amount,ImVec4(.137f,.137f,.149f,.96f));
            in_account = ImGui::IsWindowHovered(ImGuiHoveredFlags_RootAndChildWindows);
            if (profiles_ready) {
                ImGui::BeginDisabled(busy);
                ImGui::BeginChild("account-profiles",ImVec2(0,std::min(float(user_profiles.size()),5.f)*em*2.28f));
                for (const auto &choice : user_profiles) {
                    const bool current = choice.id==g_codbod_profile_id;
                    const char *label = current ? profile_name.c_str() :
                        choice.id=="default" && choice.name=="Default" && russian ? "По умолчанию" : choice.name.c_str();
                    if (reclassified::account_row(choice.id.c_str(),label,current ? profile_avatar_mode : 0,
                                                current ? profile_avatar_tone : 0,current,motion) && !current &&
                        save() && start_codbod_profile_task("activate",choice.id)) hide_account();
                    if (current) ImGui::SetItemDefaultFocus();
                }
                ImGui::EndChild();
                ImGui::Separator();
                if (reclassified::account_row("create",russian ? "Создать профиль" : "Create profile",-1,0,false,motion)) {
                    account_create = !account_create;
                    account_pinned = true;
                }
                if (codbod_profile_dashboard::detail_begin("account-create",account_create,em*5.7f,motion)) {
                    const bool entered = ImGui::InputText("##new-profile",new_profile_name,sizeof new_profile_name,
                                                         ImGuiInputTextFlags_EnterReturnsTrue);
                    if ((ImGui::SmallButton(russian ? "Создать" : "Create") || entered) && *new_profile_name &&
                        save() && start_codbod_profile_task("create",new_profile_name)) {
                        new_profile_name[0] = 0;
                        hide_account();
                    }
                    codbod_profile_dashboard::detail_end();
                }
                ImGui::EndDisabled();
            }
            if (reclassified::account_row("profile settings",russian ? "Настройки профиля" : "Profile settings",-2,0,false,motion)) {
                if (page!=13) {
                    profile_view = {};
                    profile_entered = ImGui::GetTime();
                }
                profile_exit = -1;
                page = 13;
                group = Action::Profile;
                hide_account();
            }
        }
        ImGui::End();
        ImGui::PopStyleVar(4);
        if (account_open) {
            if (profile_hovered || in_account) account_left = -1;
            else if (account_left<0) account_left = ImGui::GetTime();
            if ((!profile_hovered && !in_account && ImGui::IsMouseClicked(0)) ||
                (!account_pinned && account_left>=0 && ImGui::GetTime()-account_left>=.17)) hide_account();
        }
    }
    if (home) {
        if (!ready || busy || !g_failed.empty() || status == "Could not save settings") {
            ImGui::SetCursorScreenPos(ImVec2(origin.x + em, origin.y + extent.y * .85f));
            if (!ready && ImGui::Button(russian ? "Файлы игры" : "Game files")) {
                group = Action::Information;
                page = 0;
            }
            if (busy) {
                task_line();
                if (ImGui::SmallButton(russian ? "Отмена" : "Cancel task")) task_cancel();
            } else if (!g_failed.empty() || status == "Could not save settings") {
                ImGui::TextColored(ui::error, "%s", g_failed.empty() ? status.c_str() : g_failed.c_str());
            }
        }
    } else {
    constexpr const char *english[] = {"Game files", "Display", "Graphics", "Gameplay", "Controls", "Sound & online",
        "Storage", "Vita sync", "About", "Mission HUD", "Trophies", "Offline cheats", "QoL", "Profiles"};
    constexpr const char *localized[] = {"Файлы игры", "Экран", "Графика", "Игра", "Управление", "Звук и сеть",
        "Хранилище", "Синхронизация Vita", "О проекте", "HUD миссий", "Трофеи", "Офлайн-читы", "Удобства", "Профили"};
    const auto &sections = russian ? localized : english;
    constexpr int settings[] = {2, 1, 3, 4, 9, 12, 5, 6, 7, 11, 10};
    constexpr int information[] = {8, 6, 7, 0};
    constexpr int profiles[] = {13, 10};
    const int *pages = settings;
    size_t count = std::size(settings);
    if (group == Action::Information) { pages = information; count = std::size(information); }
    else if (group == Action::Profile) { pages = profiles; count = std::size(profiles); }
    if (std::find(pages, pages + count, page) == pages + count) {
        pages = settings;
        count = std::size(settings);
    }
    const bool profile_sheet = page==13;
    const float gap = compact ? em * .75f : std::clamp(width * .035f, em * 1.4f, em * 3);
    const float pane_w = profile_sheet ? std::min(em*35.75f,profile_right-origin.x-rail-em*(compact ? .64f : 1.03f)) : width-rail-gap*2;
    const float pane_x = profile_sheet ? profile_right-pane_w : origin.x+rail+gap;
    const float profile_alpha = !profile_sheet || !motion ? 1.f :
        profile_exit>=0 ? profile_close_from*(1.f-reclassified::unfold(float((ImGui::GetTime()-profile_exit)/profile_duration))) :
        reclassified::arrive(float((ImGui::GetTime()-profile_entered)/profile_duration));
    const float pane_y = profile_sheet ? origin.y+(70.f-8.f*(1.f-profile_alpha))*em/16.f :
        origin.y+em*4.65f;
    const float pane_footer = origin.y + extent.y - em * 4.5f;
    if (!compact && !profile_sheet) {
        const float divider = origin.x + rail;
        ImGui::GetWindowDrawList()->AddLine(ImVec2(divider, origin.y + 1),
            ImVec2(divider, origin.y + extent.y - 1), IM_COL32(55, 56, 59, 255));
    }
    const bool from_profile = page==10 && group==Action::Profile;
    bool back = !account_escape && !ImGui::IsAnyItemActive() &&
        !ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel) && ImGui::IsKeyPressed(ImGuiKey_Escape,false);
    if (back && profile_sheet && (profile_view.rename || profile_view.appearance)) {
        profile_view.rename = profile_view.appearance = false;
        back = false;
    }
    int next=page;
    if (!profile_sheet) {
        ImGui::SetCursorScreenPos(ImVec2(pane_x,pane_y));
        if (ImGui::Button(from_profile ? (russian ? "← Профиль" : "← Profile") :
                                         (russian ? "← На главную" : "← Home"))) back = true;
        if (!from_profile) {
            const float selector_w = std::min(pane_w * .51f, em * 13);
            ImGui::SetCursorScreenPos(ImVec2(pane_x+pane_w-selector_w,pane_y));
            ImGui::SetNextItemWidth(selector_w);
            if (ImGui::BeginCombo("##section",sections[page])) {
                for (size_t i=0;i<count;++i) {
                    const int option = pages[i];
                    if (ImGui::Selectable(sections[option],option==page)) next = option;
                    if (option==page) ImGui::SetItemDefaultFocus();
                }
                ImGui::EndCombo();
            }
            const int count_i = int(count);
            const int page_index = int(std::find(pages,pages+count,next)-pages);
            next = pages[(page_index+tab_step()+count_i)%count_i];
        }
    }
    const float content_y = profile_sheet ? pane_y : pane_y+ImGui::GetFrameHeightWithSpacing();
    ImGui::SetCursorScreenPos(ImVec2(pane_x, content_y));
    ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(.106f,.11f,.119f,profile_sheet ? 0.f : 1.f));
    const float sheet_bottom = origin.y+extent.y-em*(busy || !edits.empty() ? 4.5f : 1.65f);
    const float max_content = std::max(em*6,(profile_sheet ? sheet_bottom : pane_footer)-content_y);
    if (profile_sheet) {
        ImGui::SetNextWindowSizeConstraints(ImVec2(pane_w,em*3),ImVec2(pane_w,max_content));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding,em*1.31f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(em,em));
        ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(0,0,0,0));
        ImGui::BeginChild("content",ImVec2(pane_w,0),ImGuiChildFlags_Borders |
                          ImGuiChildFlags_AlwaysUseWindowPadding | ImGuiChildFlags_AutoResizeY,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::PopStyleColor();
        ImGui::PopStyleVar(2);
        const auto corner = ImGui::GetWindowPos(), dimensions = ImGui::GetWindowSize();
        reclassified::glass(*ImGui::GetWindowDrawList(),art,corner,ImVec2(corner.x+dimensions.x,corner.y+dimensions.y),
                            em*1.31f,profile_alpha,ImVec4(.106f,.110f,.126f,.85f));
    } else ImGui::BeginChild("content",ImVec2(pane_w,max_content),
                             ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding);
    ImGui::PopStyleColor();
    static Ini page_ini;
    static int loaded = -1;
    static unsigned loaded_profile = 0;
    static bool was_busy = false;
    const bool page_refresh = next != loaded || loaded_profile != g_codbod_profile_revision || (was_busy && !busy);
    if (page_refresh || g_settings_open || !g_game_settings.empty()) {
        page_ini = ini_load(shared_path());
        const auto merge = [&](const Ini &x){ for (auto &e:x.kv) ini_set(page_ini,e.first,e.second); };
        if (edits.count(shared_path())) merge(edits.at(shared_path()));
        if (featured && ((next>=1 && next<=5) || next==9 || next==11 || next==12 || next==13)) {
            auto path=game_settings_path(featured->id);
            merge(ini_load(path));
            if (edits.count(path)) merge(edits.at(path));
        }
        loaded = next;
        loaded_profile = g_codbod_profile_revision;
    }
    was_busy = busy;
    static double transition_start = -1;
    if (page != next || page_refresh) {
        transition_start = ImGui::GetTime();
        if (!profile_sheet) ImGui::SetScrollY(0);
    }
    page = next;
    float phase = motion ? std::clamp(float((ImGui::GetTime()-transition_start)/.28),0.f,1.f) : 1.f;
    float remaining = (1.f-phase)*(1.f-phase)*(1.f-phase);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha,profile_sheet ? profile_alpha : (1.f-.55f*remaining));
    if (profile_sheet) {
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding,em*.55f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize,1);
        ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(1,1,1,.09f));
        ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(1,1,1,.045f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered,ImVec4(1,1,1,.12f));
        if (ImGui::Button("←##profile-back",ImVec2(em*2.125f,em*2.125f))) back = true;
        ImGui::SetItemTooltip("%s",russian ? "К выбору профиля" : "Back to profile chooser");
        ImGui::PopStyleColor(3);
        ImGui::PopStyleVar(2);
        ImGui::SameLine(0,em*.60f);
        ImGui::AlignTextToFramePadding();
        ImGui::PushFont(reclassified::emphasis,std::clamp(width*.021f,em*1.10f,em*1.625f));
        ImGui::TextUnformatted(russian ? "Настройки профиля" : "Profile settings");
        ImGui::PopFont();
        if (width>=33*em) ImGui::Dummy(ImVec2(0,em*.54f));
        const float used = ImGui::GetCursorScreenPos().y-content_y;
        ImGui::SetNextWindowSizeConstraints(ImVec2(0,0),ImVec2(FLT_MAX,std::max(em*2,max_content-used-em)));
        ImGui::BeginChild("profile-body",ImVec2(0,0),ImGuiChildFlags_AutoResizeY,ImGuiWindowFlags_NoScrollWithMouse);
        static codbod_profile_dashboard::Scroll profile_scroll;
        profile_scroll.update(page_refresh,motion,em);
    } else {
        ui::heading(sections[page],em*2.15f);
        ImGui::Separator();
    }
    bool prepare_shaders = false;
    if (page == 2 && featured && featured->id == "PCSB00232") {
        ImGui::BeginDisabled(!ready || busy);
        prepare_shaders = ImGui::Button(russian ? "Подготовить шейдеры" : "Prepare shaders");
        ImGui::EndDisabled();
        ImGui::TextWrapped("%s", russian ? "Компиляция записанных шейдеров и графических конвейеров перед игрой."
                           : "Compile recorded shaders and graphics pipelines before playing.");
        ImGui::Separator();
    }
    if(page==0) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg,ui::card);
        ImGui::BeginChild("readiness", ImVec2(0,0),ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
        ui::dot(ready?ui::ready:ui::warn);
        ImGui::TextUnformatted(ready?"Ready to play":featured && featured->imported?"Build required":"Install required");
        if(featured && featured->imported) ImGui::TextWrapped("%s",(g_dump+"/decrypted/"+featured->id).c_str());
        ImGui::EndChild();
        ImGui::PopStyleColor();
        ImGui::BeginDisabled(busy);
        if(ImGui::Button(ready?"Import another copy...":"Import game files...",ImVec2(-1,0))) g_add_open=true;
        if(featured && featured->imported && !ready && ImGui::Button("Build game")) {
            if(featured->unsupported) start_experimental(*featured); else start_build(*featured);
        }
        ImGui::EndDisabled();
        if(ImGui::Button("System setup")) {g_setup_step=0;g_setup_open=true;}
    } else if(page==8) {
        reclassified::heading(wordmark);
        ImGui::Text("Version %s", reclassified::version);
        ImGui::TextUnformatted("PS Vita native PC port");
        if(ImGui::Button("Shared settings")) g_settings_open=true;
        ImGui::SameLine(); if (ImGui::Button("System setup")) { g_setup_step = 0; g_setup_open = true; }
        if(ImGui::Button(g_drawer?"Hide session log":"Show session log")) g_drawer=!g_drawer;
        if(g_drawer){std::lock_guard<std::mutex> l(g_log_lock); ImGui::TextUnformatted(g_log.c_str());}
    } else if (page == 9) {
        if (featured && featured->imported) cod_hud_page(SetTarget{&page_ini, game_settings_path(featured->id), GAME_HEADER, true});
        else ImGui::TextDisabled("Import Black Ops Declassified to edit its mission HUD.");
    } else if (page == 10) {
        if (featured && featured->imported) cod_trophies_page(featured->id, page_refresh);
        else ImGui::TextDisabled("Import Black Ops Declassified to view its trophies.");
    } else if (page == 11) {
        if (featured && codbod_cheats_available(*featured)) {
            SetTarget destination{&page_ini, game_settings_path(featured->id), GAME_HEADER, true};
            codbod_cheat_page(codbod_preferred_russian(page_ini), motion,
                [&](const char *key) { return tget(destination, key, "0") == "1"; },
                [&](const char *key, bool on) { target_write(destination, key, on ? "1" : "0"); },
                [](const char *) { return true; });
        } else ImGui::TextDisabled("This build does not provide offline cheats.");
    } else if (page == 12) {
        if (featured && featured->imported && ui::rows_begin("qol options")) {
            SetTarget destination{&page_ini, game_settings_path(featured->id), GAME_HEADER, true};
            toggle_row(destination, "Kill marker", "Flashes the crosshair red when you defeat an enemy.", CODBOD_KILL_MARKER_KEY, true);
            toggle_row(destination, "Player posture", "Shows the new stance for one second when it changes.", CODBOD_QOL_POSTURE_KEY, true);
            toggle_row(destination, "Equipment bindings", "Show the button or touch gesture when the equipment is available.", CODBOD_QOL_EQUIP_KEY, true);
            toggle_row(destination, "Weapon switch binding", "Shows the assigned weapon-switch control beside the ammunition counter.", CODBOD_QOL_WEAPON_KEY, true);
            ui::rows_end();
        }
    } else if (page == 13) {
        if (profiles_ready) {
            static codbod_profile_dashboard::Summary summary;
            static std::string import_path, export_path;
            if (page_refresh) {
                summary = {};
                const auto fs = std::filesystem::u8path(g_codbod_profile_root) / "fs";
                const auto time = read_playtime(fs.parent_path());
                summary.has_playtime = time.sessions>0;
                summary.played_seconds = time.seconds;
                const auto title = std::filesystem::u8path(g_dump) / "decrypted" / "PCSB00232";
                auto catalog = codbod_trophies::load_catalog(title,russian);
                codbod_trophies::refresh_unlocks(catalog,fs);
                for (const auto &trophy : catalog.trophies) if (trophy.grade>=1 && trophy.grade<=4) {
                    ++summary.total[trophy.grade-1];
                    if (trophy.earned_tick) ++summary.earned[trophy.grade-1];
                }
                const auto progress = codbod_trophies::read_progress(fs/"savedata0"/"profile.dat",&summary.waves);
                if (progress[28].second) summary.operations = progress[28].first;
                if (progress[29].second) summary.trials = progress[29].first;
            }
            if (!busy && !import_path.empty()) {
                start_codbod_profile_task("import", import_path);
                import_path.clear();
            }
            if (!busy && !export_path.empty()) {
                start_codbod_profile_task("export", export_path);
                export_path.clear();
            }
            codbod_profile_dashboard::draw(russian, profile_view, summary, profile_name, g_codbod_profile_id,
                profile_avatar_mode, profile_avatar_tone, g_task.running || profile_exit>=0, motion,
                [&](const char *verb,const std::string &value) {
                    if (!strcmp(verb, "trophies")) { page = 10; return true; }
                    if (!save()) return false;
                    static const SDL_DialogFileFilter format[] = {{"CoD-BOD profile archive", "zip"}};
                    if (!strcmp(verb, "import")) pick_file(win, &import_path, format, 1);
                    else if (!strcmp(verb, "export")) pick_save_file(win, &export_path, format, 1);
                    else return start_codbod_profile_task(verb, value);
                    return true;
                }, [&](int shape,int tone) {
                    if (!g_settings_writable || !save()) return false;
                    const auto path = featured ? game_settings_path(featured->id) : shared_path();
                    Ini disk = ini_load(path);
                    ini_set(disk,"codbod_profile_avatar",std::to_string(shape));
                    ini_set(disk,"codbod_profile_avatar_tone",std::to_string(tone));
                    if (!ini_save(disk,path,featured ? GAME_HEADER : SHARED_HEADER)) {
                        status = "Could not save settings";
                        return false;
                    }
                    profile_avatar_mode = shape;
                    profile_avatar_tone = tone;
                    profile_notice("Avatar saved","Аватар сохранён");
                    return true;
                });
        } else ImGui::TextDisabled("Launch the local CoD-BOD package to manage its profiles.");
    } else {
        const bool own=featured && featured->imported && page<=5;
        SetTarget destination{&page_ini,own?game_settings_path(featured->id):shared_path(),own?GAME_HEADER:SHARED_HEADER,true};
        const int tabs[]={0,0,0,0,1,2,3,4};
        if (page == 1 && own) { cod_display_page(destination); ImGui::Separator(); }
        if (page == 4 && own) cod_controls_page(destination);
        else settings_rows(tabs[page],destination,own,page);
        if(page==3 && featured && ImGui::Button("Additional game options")) g_game_settings=featured->id;
        if(page==6 && featured && ImGui::Button("Open saved games")) {
            const char *fs = getenv("RECOMP_FS");
            open_folder((fs && *fs ? std::string(fs) : g_dump+"/decrypted/"+featured->id+"/recomp/fs")+"/savedata0");
        }
        if (page == 6) {
            if (ImGui::Button(russian ? "Файлы игры" : "Game files")) { group = Action::Information; page = 0; }
            ImGui::SameLine();
            if (ImGui::Button(russian ? "Профили" : "Profiles")) { group = Action::Profile; page = 13; }
        }
    }
    if (profile_sheet) {
        codbod_profile_dashboard::scroll_edges(em,motion);
        ImGui::EndChild();
    }
    ImGui::PopStyleVar();
    ImGui::EndChild();
    if (ImGui::Shortcut(ImGuiMod_Ctrl|ImGuiKey_S)) save();
    if (prepare_shaders && save()) start_play_now(*featured, "confirm");
    if (!profile_sheet || busy || !edits.empty() || !g_failed.empty() || status=="Could not save settings") {
        ImGui::SetCursorScreenPos(ImVec2(pane_x,pane_footer+em*.45f));
        if (busy) {
            task_line();
            ImGui::SameLine();
            if (ImGui::SmallButton(russian ? "Отмена" : "Cancel task")) task_cancel();
        } else {
            const char *message = !edits.empty() ? (russian ? "Есть несохранённые изменения" : "Unsaved changes")
                : !g_failed.empty() ? g_failed.c_str() : status.c_str();
            ImGui::TextDisabled("%s",message);
        }
    }
    if (!profile_sheet || !edits.empty()) {
        const float save_w = std::min(em*8,pane_w*.39f);
        ImGui::SetCursorScreenPos(ImVec2(pane_x+pane_w-save_w,pane_footer+em*.25f));
        if (ui::primary_button(russian ? "Сохранить" : "Save",ImVec2(save_w,0))) save();
    }
    if (back || profile_corner_pressed) {
        if (page==13 && motion) {
            if (profile_exit<0) {
                profile_close_from = profile_alpha;
                profile_exit = ImGui::GetTime();
            }
        } else {
            reopen_account = page==13;
            if (from_profile) profile_entered = ImGui::GetTime();
            page = from_profile ? 13 : -1;
            home_refresh = true;
        }
    }
    }
    if (g_profile_notice.english) {
        const auto elapsed = SDL_GetTicks()-g_profile_notice.started;
        if (elapsed>=3300) g_profile_notice = {};
        else {
            const float appear = reclassified::arrive(float(elapsed)/185.f);
            const float disappear = reclassified::soften((float(elapsed)-3140.f)/160.f);
            const float opacity = motion ? appear*(1.f-disappear) : 1.f;
            const char *label = russian ? g_profile_notice.russian : g_profile_notice.english;
            const float font_size = em*.82f;
            const auto text_size = ImGui::GetFont()->CalcTextSizeA(font_size,FLT_MAX,0,label);
            const float bottom = origin.y+extent.y-em*(1.15f-.38f*(1.f-(motion ? appear : 1.f)));
            const ImVec2 a(profile_right-text_size.x-em*1.72f,bottom-em*2.36f), b(profile_right,bottom);
            auto &toast = *ImGui::GetForegroundDrawList();
            toast.AddRectFilled(a,b,ui::u32(ImVec4(.14f,.144f,.157f,.96f),opacity),em*.50f);
            toast.AddRect(a,b,ui::u32(ImVec4(.91f,.92f,.93f,.17f),opacity),em*.50f);
            toast.AddText(ImGui::GetFont(),font_size,ImVec2(a.x+em*.86f,a.y+(b.y-a.y-font_size)*.5f),
                          ui::u32(reclassified::ink,opacity),label);
        }
    }
    if(ImGui::BeginPopupModal("Quit launcher?",nullptr,ImGuiWindowFlags_AlwaysAutoResize)){
        ImGui::TextUnformatted(busy ? "Close after cancelling the current task?" :
                               edits.empty() ? "Close the launcher?" : "Close and discard unsaved changes?");
        if(ImGui::Button(russian ? "Отмена" : "Cancel")) ImGui::CloseCurrentPopup();
        ImGui::SameLine(); if(ImGui::Button(russian ? "Закрыть" : "Quit")) quit();
        ImGui::EndPopup();
    }
    /* Add a game, as its own dialog */
	if (g_add_open && !ImGui::IsPopupOpen("Add a game")) ImGui::OpenPopup("Add a game");
	ImGui::SetNextWindowSize(ImVec2(narrow ? vp->WorkSize.x * 0.94f : 38 * em, 0), ImGuiCond_Always);
	ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(1.6f * em, 1.3f * em)); ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	if (ImGui::BeginPopupModal("Add a game", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove)) {
		ImGui::PopStyleVar(2);
		ui::heading("Add a game", em * 1.4f);
		ImGui::PushTextWrapPos(0);
		if (add_form(win)) { g_add_open = false; ImGui::CloseCurrentPopup(); }
		ImGui::SameLine(); if (ImGui::Button("Cancel")) { g_add_open = false; ImGui::CloseCurrentPopup(); }
		ImGui::Dummy(ImVec2(0, em * 0.3f)); ImGui::Separator(); ImGui::Dummy(ImVec2(0, em * 0.1f)); licences_row(win);
		ImGui::PopTextWrapPos();
		ImGui::EndPopup();
	} else ImGui::PopStyleVar(2);
	sac_modal();
	online_name_modal();
	vplay_modal();
	setup_modal(win);
	settings_modal();
	game_settings_modal();
	ImGui::End();
}

/* ---- ATIV_SHOT: one frame into a file, no visible window */
static int shot(SDL_Window *win, const char *path, int w, int h) {
	SDL_GPUTextureCreateInfo ci = {};
	ci.type = SDL_GPU_TEXTURETYPE_2D; ci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM; ci.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
	ci.width = (Uint32)w; ci.height = (Uint32)h; ci.layer_count_or_depth = 1; ci.num_levels = 1;
	SDL_GPUTexture *t = SDL_CreateGPUTexture(g_gpu, &ci);
	SDL_GPUTransferBufferCreateInfo dc = {}; dc.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD; dc.size = (Uint32)(w * h * 4);
	SDL_GPUTransferBuffer *down = SDL_CreateGPUTransferBuffer(g_gpu, &dc);
	if (!t || !down) { fprintf(stderr, "ATIV_SHOT: out of GPU memory\n"); return 1; }
	const int frames = 40;
	for (int f = 0; f < frames; f++) {   /* ImGui sizes auto-sized windows on the first frames; a modal's dim fades in */
		ImGui_ImplSDLGPU3_NewFrame(); ImGui_ImplSDL3_NewFrame();
		ImGui::GetIO().DisplaySize = ImVec2((float)w, (float)h); ImGui::GetIO().DisplayFramebufferScale = ImVec2(1, 1); ImGui::GetIO().DeltaTime = 1.0f / 60;
		ImGui::NewFrame(); hub_ui(win); ImGui::Render();
		ImDrawData *dd = ImGui::GetDrawData();
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(g_gpu);
		ImGui_ImplSDLGPU3_PrepareDrawData(dd, cmd);
		SDL_GPUColorTargetInfo ti = {}; ti.texture = t; ti.clear_color = SDL_FColor{ui::bg.x, ui::bg.y, ui::bg.z, 1}; ti.load_op = SDL_GPU_LOADOP_CLEAR; ti.store_op = SDL_GPU_STOREOP_STORE;
		SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &ti, 1, nullptr);
		ImGui_ImplSDLGPU3_RenderDrawData(dd, cmd, rp);
		SDL_EndGPURenderPass(rp);
		if (f == frames - 1) {
			SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
			SDL_GPUTextureRegion src = {}; src.texture = t; src.w = (Uint32)w; src.h = (Uint32)h; src.d = 1;
			SDL_GPUTextureTransferInfo dst = {}; dst.transfer_buffer = down; dst.pixels_per_row = (Uint32)w; dst.rows_per_layer = (Uint32)h;
			SDL_DownloadFromGPUTexture(cp, &src, &dst);
			SDL_EndGPUCopyPass(cp);
		}
		SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
		SDL_WaitForGPUFences(g_gpu, true, &fence, 1); SDL_ReleaseGPUFence(g_gpu, fence);
	}
	const uint8_t *px = (const uint8_t *)SDL_MapGPUTransferBuffer(g_gpu, down, false);
	FILE *f = fopen(path, "wb");
	if (!f || !px) { fprintf(stderr, "ATIV_SHOT: can't write %s\n", path); return 1; }
	fprintf(f, "P6 %d %d 255\n", w, h);
	for (int i = 0; i < w * h; i++) fwrite(px + 4 * i, 1, 3, f);
	fclose(f); SDL_UnmapGPUTransferBuffer(g_gpu, down);
	fprintf(stderr, "ATIV_SHOT: %s\n", path);
	return 0;
}

/* the repository (or an install of it): ATIV_ROOT, else the one the launcher sits in -- launcher/nativ, or beside it
 * at the top -- wherever it was moved, else where it was built */
/* the launcher's own program, for a Steam shortcut to run (vitarecomp steam): on Linux the AppImage when it runs as one */
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
static std::string self_exe(void) {
#ifdef _WIN32
	wchar_t w[MAX_PATH * 4]; DWORD n = GetModuleFileNameW(nullptr, w, MAX_PATH * 4);
	int m = WideCharToMultiByte(CP_UTF8, 0, w, (int)n, nullptr, 0, nullptr, nullptr); std::string s((size_t)m, '\0');
	WideCharToMultiByte(CP_UTF8, 0, w, (int)n, &s[0], m, nullptr, nullptr); return s;
#elif defined(__APPLE__)
	char b[4096]; uint32_t n = sizeof b; if (_NSGetExecutablePath(b, &n) != 0) return "";
	if (char *full = realpath(b, nullptr)) { std::string s = full; free(full); return s; }
	return b;
#else
	if (const char *a = getenv("APPIMAGE")) if (*a) return a;
	char b[4096]; ssize_t n = readlink("/proc/self/exe", b, sizeof b - 1); if (n <= 0) return ""; b[n] = 0; return b;
#endif
}
static std::string find_root(void) {
	if (const char *r = getenv("ATIV_ROOT")) if (*r) return r;
	if (const char *b = SDL_GetBasePath())
		for (const char *up : {"..", "."}) {
			std::string r = std::string(b) + up;
#ifdef _WIN32
			char full[MAX_PATH * 4]; if (_fullpath(full, r.c_str(), sizeof full)) r = full;
#else
			if (char *full = realpath(r.c_str(), nullptr)) { r = full; free(full); }
#endif
			while (r.size() > 1 && (r.back() == '/' || r.back() == '\\')) r.pop_back();
			if (exists(r + "/pipeline/vitarecomp.py")) return r;
		}
	return REPO_ROOT;
}

/* the player's library (pipeline/datadir.py makes the same choice; the stages get this one as ATIV_DUMP): ATIV_DUMP, else
 * <root>/dump when it exists (a checkout, an install from before), else the platform's per-user data folder -- local, not
 * roaming, on Windows: a game is gigabytes -- so an update replaces the install without touching what the player made */
static std::string default_library(void);
static std::string library_dir(void) {
	if (const char *d = getenv("ATIV_DUMP")) if (*d) return d;
	if (portable_install()) return g_root + "/library";
	if (exists(g_root + "/dump")) return g_root + "/dump";
	{	/* the folder the player moved it to (Settings, Library: vitarecomp library move writes hub.ini's library_dir) */
		std::string hub = pref_dir() + "hub.ini";
		if (FILE *f = fopen(hub.c_str(), "r")) {
			char line[1024]; std::string v;
			while (fgets(line, sizeof line, f)) if (!strncmp(line, "library_dir=", 12)) { v = line + 12; while (!v.empty() && (v.back() == '\n' || v.back() == '\r')) v.pop_back(); }
			fclose(f);
			if (!v.empty() && exists(v)) return v;
		}
	}
	return default_library();
}
static std::string default_library(void) {
	const char *home = getenv("HOME"); std::string base;
#ifdef _WIN32
	const char *la = getenv("LOCALAPPDATA"), *up = getenv("USERPROFILE");
	base = la && *la ? la : std::string(up ? up : ".") + "/AppData/Local";
#elif defined(__APPLE__)
	base = std::string(home ? home : ".") + "/Library/Application Support";
#else
	const char *xdg = getenv("XDG_DATA_HOME");
	base = xdg && *xdg ? xdg : std::string(home ? home : ".") + "/.local/share";
#endif
	(void)home;
	return base + "/ProjectNativ/Nativ/library";
}

static std::string profile_json_string(const std::string &value) {
    std::string result = "\"";
    for (unsigned char ch : value) {
        if (ch=='"' || ch=='\\') { result+='\\'; result+=char(ch); }
        else if (ch<32) {
            char escaped[7];
            snprintf(escaped,sizeof escaped,"\\u%04x",unsigned(ch));
            result+=escaped;
        } else result+=char(ch);
    }
    return result+'"';
}

#include "codbod_web_settings.h"

// Resolve per launch so profile switches and shader preparation see the same
// choices. Keep experiment overrides in EXTRA_ENV and the parent process intact.
static bool cascade_graphics_env(Step &step, const Game &game) {
    auto settings = codbod_web::merge_settings(game_settings_path(game.id));
    codbod_web::materialize_graphics(settings);
    auto read = [&](const char *key, const char *fallback) {
        const auto value = codbod_web::get(settings,key,fallback);
        return codbod_web::accepted(key,value) ? value : std::string(fallback);
    };
    const auto fsr_version = codbod_web::get(settings,"codbod_fsr_version","3.1.6");
    if (!codbod_web::accepted("codbod_fsr_version",fsr_version)) {
        fprintf(stderr,"Unsupported FSR version. Select 3.1.6 or 2.3.4 in Graphics.\n");
        return false;
    }
    auto atlas = read("codbod_shadow_atlas","1");
    auto lod = read("codbod_texture_lod","1");
    step.env.emplace_back("RECOMP_CODBOD_WORLD_GRID=" + read("codbod_world_grid","1"));
    step.env.emplace_back("RECOMP_CODBOD_FSR=" + read("codbod_fsr_mode","0"));
    step.env.emplace_back("RECOMP_CODBOD_FSR_VERSION=" + fsr_version);
    step.env.emplace_back("RECOMP_CODBOD_PROFILE_HALO=" + read("codbod_halo","1"));
    step.env.emplace_back("RECOMP_CODBOD_POINT_SPECULAR=" + read("codbod_specular","1"));
    step.env.emplace_back("RECOMP_CODBOD_SPOT_SPECULAR=" + read("codbod_specular","1"));
    step.env.emplace_back("RECOMP_CODBOD_PROFILE_BLOOM=" + read("codbod_bloom","0"));
    if (game.version=="1.02") step.env.emplace_back("RECOMP_CODBOD_MODEL_LOD=" + read("codbod_model_lod","5"));
    // gfx_gpu.c keeps the legacy flag encoding: enabled (1) means 3072.
    step.env.emplace_back(std::string("RECOMP_SHADOW_ATLAS2048=") +
                          (atlas=="1" ? "0" : atlas=="2" ? "2" : "1"));
    if (game.version=="1.02") step.env.emplace_back("RECOMP_CODBOD_TEXTURE_LOD=" + lod);
    return true;
}
#include "cascade_storage.h"
#include "../runtime/core/codbod_kill_count.h"

static bool valid_avatar_id(const std::string &value) {
    return (value.size()==1 && value[0]>='0' && value[0]<='9') ||
        (value.size()==2 && (value[0]=='1' || value[0]=='2') &&
         value[1]>='0' && value[1]<=(value[0]=='1' ? '9' : '8'));
}

static int profile_state_cli(const std::string &catalog_hint) {
    if (!codbod_profiles_available() || (!catalog_hint.empty() && !cascade_edition(catalog_hint))) return 2;
    const auto fs=std::filesystem::u8path(g_codbod_profile_root)/"fs";
    auto active_settings=codbod_web::merge_settings(game_settings_path("PCSB00232"));
    const auto edition=codbod_web::get(active_settings,"codbod_edition","PCSB00232");
    // The shell can select the only installed title without modifying the
    // user's settings. The hint affects only the catalog for this read.
    const std::string catalog=catalog_hint.empty() ? (cascade_edition(edition) ? edition : "PCSB00232") : catalog_hint;
    const auto title=std::filesystem::u8path(g_dump)/"decrypted"/catalog;
    auto trophies=codbod_trophies::load_catalog(title,true);
    codbod_trophies::refresh_unlocks(trophies,fs);
    const auto playtime=read_playtime(fs.parent_path());
    int waves=-1, best_operation=-1, operations_melee=-1, vehicles_destroyed=-1;
    std::array<int,3> records{-1,-1,-1};
    const auto progress=codbod_trophies::read_progress(fs/"savedata0"/"profile.dat",&waves,&best_operation,&operations_melee,&vehicles_destroyed,&records);
    printf("{\"active\":%s,",profile_json_string(g_codbod_profile_id).c_str());
    printf("\"trophyEdition\":%s,",profile_json_string(catalog).c_str());
    const auto metric=[](const char *key,int64_t value) {
        printf("\"%s\":",key);
        if (value>=0) printf("%lld",static_cast<long long>(value)); else printf("null");
    };
    metric("firstLaunch",playtime.first_launch); printf(",");
    metric("lastLaunch",playtime.last_launch); printf(",");
    metric("playSeconds",playtime.sessions ? static_cast<int64_t>(playtime.seconds) : -1); printf(",");
    metric("playSessions",playtime.valid ? static_cast<int64_t>(playtime.sessions) : -1); printf(",");
    metric("lastPlaySeconds",playtime.sessions ? static_cast<int64_t>(playtime.last) : -1); printf(",");
    metric("longestPlaySeconds",playtime.sessions ? static_cast<int64_t>(playtime.longest) : -1);
    printf(",\"gameStats\":{");
    metric("operations",progress[28].second ? progress[28].first : -1); printf(",");
    metric("trials",progress[29].second ? progress[29].first : -1); printf(",");
    metric("bestOperationMs",best_operation>0 ? best_operation : -1); printf(",");
    metric("operationsThreeStars",progress[31].second ? progress[31].first : -1); printf(",");
    metric("trialsThreeStars",progress[32].second ? progress[32].first : -1); printf(",");
    metric("hostilesThreeStars",progress[33].second ? progress[33].first : -1); printf(",");
    metric("bestFiveSeconds",records[0]); printf(",");
    metric("bestHeadshots",records[1]); printf(",");
    metric("bestMelee",records[2]); printf(",");
    metric("knifeKills",operations_melee); printf(",");
    metric("vehiclesDestroyed",vehicles_destroyed); printf(",");
    const auto stats_root = fs.u8string();
    const auto personal = codbod_read_recorded_kills(stats_root.c_str());
    metric("killsTracked",personal); printf(",");
    int64_t counts[256]{};
    if (codbod_read_combat(stats_root.c_str(),counts)) {
        // Event codes are stable across profile exports. Old unclassified kills
        // belong to the personal total, never to a particular weapon.
        metric("steps",counts['0']); printf(",");
        metric("distance",counts['1']+counts['2']); printf(",");
        metric("sprintDistance",counts['2']); printf(",");
        metric("sprints",counts['3']); printf(",");
        metric("jumps",counts['4']); printf(",");
        metric("barrelBlasts",counts['r']); printf(",");
        metric("cars",counts['v']); printf(",");
        metric("headshots",counts['j']); printf(",");
        metric("stunned",counts['c']); printf(",");
        metric("blinded",counts['i']); printf(",");
        metric("deaths",counts['d']); printf(",");
        metric("defeats",counts['f']); printf(",");
        metric("shots",counts['s']); printf(",");
        metric("reloads",counts['l']); printf(",");
        metric("sentries",counts['e']); printf(",");
        metric("grenadeKills",counts['g']); printf(",");
        metric("unknownKills",counts['u']); printf(",");
        for (const char code : std::string("ABCDEFGHIJKLMNOPQRSTUVWXYZabkmthpx")) {
            char key[] = "item_A";
            key[5] = code;
            metric(key,counts[static_cast<unsigned char>(code)]); printf(",");
        }
    }
    metric("waves",waves); printf("},\"earnedTrophies\":[");
    bool first=true;
    for (const auto &trophy : trophies.trophies) if (trophy.earned_tick) {
        printf("%s%d",first ? "" : ",",trophy.id);
        first=false;
    }
    printf("],\"activeLocalCheats\":[");
    first=true;
    for (const char *action : {"unlock","mission-stars","special-stars","mission-score","special-score",
                               "mission-time","special-time","wave-stars","wave-score","wave-progress","account","trophies"}) {
        if (!exists(g_codbod_profile_root+"/fs/.local-cheats/"+action+".json")) continue;
        printf("%s\"%s\"",first ? "" : ",",action);
        first=false;
    }
    printf("],\"trophyEarnedAt\":{");
    first=true;
    constexpr uint64_t unix_epoch_tick=62135596800000000ULL;
    for (const auto &trophy : trophies.trophies) if (trophy.earned_tick>=unix_epoch_tick) {
        const auto seconds=(trophy.earned_tick-unix_epoch_tick)/1000000ULL;
        printf("%s\"%d\":%llu",first ? "" : ",",trophy.id,static_cast<unsigned long long>(seconds));
        first=false;
    }
    printf("},\"trophyProgress\":{");
    first=true;
    int platinum_progress=0;
    for (const auto &trophy : trophies.trophies) if (trophy.id && trophy.earned_tick) ++platinum_progress;
    if (trophies.trophies.size()>1) {
        printf("\"0\":[%d,%zu]",platinum_progress,trophies.trophies.size()-1);
        first=false;
    }
    for (size_t id=1;id<progress.size();++id) if (progress[id].second) {
        printf("%s\"%zu\":[%d,%d]",first ? "" : ",",id,progress[id].first,progress[id].second);
        first=false;
    }
    printf("},\"settings\":");
    codbod_web::print_pairs(codbod_web::settings_snapshot(active_settings));
    Ini factory_settings;
    printf(",\"settingDefaults\":");
    codbod_web::print_pairs(codbod_web::settings_snapshot(factory_settings,false));
    printf(",\"shaderCachePath\":%s",profile_json_string(codbod_profile_env("RECOMP_SHADER_CACHE")).c_str());
    printf(",\"libraryPath\":%s,\"savePath\":%s,\"hud\":[",profile_json_string(g_dump).c_str(),
           profile_json_string(g_codbod_profile_root+"/fs/savedata0").c_str());
    for (int i=0;i<CODBOD_HUD_COUNT;++i) {
        const auto &item=codbod_hud_widgets[i];
        printf("%s{\"key\":%s,\"bounds\":[%d,%d,%d,%d]}",i ? "," : "",
               profile_json_string(cod_hud_key(i)).c_str(),item.left,item.right,item.top,item.bottom);
    }
    printf("],\"profiles\":[");
    const auto store=codbod_profile_env("ATIV_CODBOD_PROFILE_STORE");
    first=true;
    // Keep an absent legacy name distinct from a nickname literally set to "Default".
    // The WebView supplies its own localized placeholder without saving it.
    for (const auto &entry : codbod_profile_choices(false)) {
        const bool legacy=entry.id=="default";
        const auto root=legacy ? codbod_profile_env("ATIV_CODBOD_LEGACY_PROFILE") : store+"/"+entry.id;
        if (!exists(root+"/settings.ini") || !exists(root+"/fs/app0.link")) continue;
        auto config=ini_load(root+"/launcher/settings.ini");
        for (const auto &setting : ini_load(root+"/settings.ini").kv) ini_set(config,setting.first,setting.second);
        const auto *shape=ini_find(config,"codbod_profile_avatar");
        const auto *tone=ini_find(config,"codbod_profile_avatar_tone");
        const int shape_id=shape && valid_avatar_id(*shape) ? atoi(shape->c_str()) : 0;
        const auto name=legacy && entry.name.empty() ? online_name(config) : entry.name;
        printf("%s{\"id\":%s,\"directory\":%s,\"name\":%s,\"shape\":%d,\"tone\":%d}",first ? "" : ",",
               profile_json_string(entry.id).c_str(),profile_json_string(root).c_str(),profile_json_string(name).c_str(),
               shape_id,tone ? std::clamp(atoi(tone->c_str()),0,3) : std::min(shape_id,3));
        first=false;
    }
    puts("]}");
    return 0;
}

static int task_cli(const std::string &t) {   /* ATIV_TASK */
	size_t c = t.find(':'); std::string kind = t.substr(0, c), arg = c == std::string::npos ? "" : t.substr(c + 1);
    // The WebView may still show the previous profile if a snapshot failed.
    // Bind the operation to the exact profile this backend resolved at startup.
    if (const char *expected = getenv("ATIV_EXPECTED_PROFILE")) {
        if (!codbod_profiles_available() || g_codbod_profile_id != expected) return 2;
    }
    if (kind=="profile-state") return profile_state_cli(arg);
    if (kind=="settings-write" || kind=="preset-save" || kind=="preset-apply") {
        if (!codbod_profiles_available()) return 2;
        const auto path=game_settings_path("PCSB00232");
        return (kind=="settings-write" ? codbod_web::persist(path,arg) :
                codbod_web::preset(path,arg,kind=="preset-save")) ? 0 : 1;
    }
    if (kind=="profile-avatar") {
        // The last digit is the tone. Earlier launchers used one digit for the ID.
        if (!codbod_profiles_available() || arg.size()<2 || arg.size()>3 ||
            !valid_avatar_id(arg.substr(0,arg.size()-1)) || arg.back()<'0' || arg.back()>'3') return 2;
        const auto path=g_codbod_profile_root+"/settings.ini";
        Ini ini=ini_load(path);
        ini_set(ini,"codbod_profile_avatar",arg.substr(0,arg.size()-1));
        ini_set(ini,"codbod_profile_avatar_tone",arg.substr(arg.size()-1));
        return ini_save(ini,path,GAME_HEADER) ? 0 : 1;
    }
	library_scan();
	const Game *g = nullptr; for (const Game &x : g_games) if (x.id == arg) g = &x;
	if ((kind == "play" || kind == "build" || kind == "prepare") && !g) { fprintf(stderr, "ATIV_TASK: no game %s in the library\n", arg.c_str()); return 2; }
    if (kind=="profile-local-record" || kind=="profile-local-reset") {
        if (!codbod_profiles_available() || g_codbod_profile_root.empty() || arg.empty()) return 2;
        std::vector<std::string> command{python_exe(),"-I",g_root+"/pipeline/codbod_cheats.py",
                                        "--local-record",arg,"--profile-fs",g_codbod_profile_root+"/fs"};
        if (kind=="profile-local-reset") command.push_back("--reset-local");
        task_start("Updating local records","profile","PCSB00232",
            {step("Updating the selected local save",std::move(command))});
    }
    else if (kind=="profile-grant-trophies") {
        if (!codbod_profiles_available() || g_codbod_profile_root.empty() || !arg.empty()) return 2;
        task_start("Granting local trophies","profile","PCSB00232",
            {step("Updating the selected local trophy journal",
                  {python_exe(),"-I",g_root+"/pipeline/codbod_cheats.py","--grant-local",g_codbod_profile_root+"/fs"})});
    }
	else if (kind == "play") start_play_now(*g);
	else if (kind == "prepare" && (arg == "PCSB00232" || arg == "PCSE00097" || arg == "PCSB00213" || arg == "PCSG00135")) start_play_now(*g, "1");
	else if (kind == "build") start_build(*g);
    else if ((kind == "source-check" || kind == "source-stage" || kind == "source-install" || kind == "source-archive") && !arg.empty())
        task_start("Checking game source", "import", "PCSB00232",
            {step("PCSB00232", {python_exe(), "-I", g_root + "/pipeline/cascade_source.py",
                               kind.substr(7), arg})});
	else if (kind == "scan") task_start("Searching a folder", "scan", "", {step("Searching", vitarecomp({"scan", arg, "--out", scan_file()}))});
	else if (kind == "licences") task_start("Importing licences", "licences", "", {step("", vitarecomp({"licenses", "import", arg}))});
	else if (kind == "firmware") task_start("Installing the firmware", "firmware", "", {step("Decrypting the system update", vitarecomp({"firmware", arg})), step("Installed")});
    else if (kind=="storage-move" || kind=="storage-portable" || kind=="storage-recover") {
        std::vector<std::string> command{python_exe(),"-I",g_root+"/pipeline/cascade_storage.py",kind.substr(8)};
        if (kind!="storage-recover") {
            if (arg.empty()) return 2;
            command.push_back(arg);
        }
        task_start("Reclassified storage","storage","",{step("Verifying Reclassified data",std::move(command))});
    }
    else if (kind=="import-game" && !arg.empty()) task_start("Importing game", "import", "PCSB00232",
        {step("Importing CoD-BOD",vitarecomp({"import","PCSB00232",arg}))});
	else if (kind.rfind("profile-", 0) == 0 && start_codbod_profile_task(kind.substr(8), arg)) {}
	else { fprintf(stderr, "ATIV_TASK: play|prepare:PCSB00232|build|scan|licences|firmware\n"); return 2; }
	if (!g_task.reader.joinable()) return 2;   // Launch validation failed before task_start.
	const char *cancel = getenv("ATIV_TASK_CANCEL");
	Uint64 t0 = SDL_GetTicks();
	while (g_task.running) {
		SDL_Delay(50);
		if (cancel && SDL_GetTicks() - t0 > (Uint64)(atof(cancel) * 1000)) { task_cancel(); cancel = nullptr; }
	}
	g_task.reader.join();
#ifdef _WIN32
	_setmode(_fileno(stdout), _O_BINARY);   /* (the log as the steps wrote it: no second \r before each \n) */
#endif
	fwrite(g_log.data(), 1, g_log.size(), stdout);
	if (kind == "scan" && g_task.ok) { scan_load(scan_file()); printf("(%zu found)\n", g_found.size()); }
	return g_task.ok ? 0 : 1;
}

#ifdef __APPLE__
/* the Mac app's own checks, before its window: where it runs from (a temporary copy macOS makes of a downloaded app
 * opened where it landed, or a read-only disk image: it belongs in Applications), the download's quarantine on its own
 * files (cleared once the player has opened it), and Apple's Command Line Tools (every game build needs their compiler
 * and SDK: Apple's to install, not ours to ship). False: it said why and the launcher stops. */
static bool mac_preflight(void) {
	struct statfs fs;
	const bool in_place = g_root.find("/AppTranslocation/") == std::string::npos && !(statfs(g_root.c_str(), &fs) == 0 && (fs.f_flags & MNT_RDONLY));
	if (!in_place) {
		const SDL_MessageBoxButtonData b[2] = {{SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Open Applications"}, {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Quit"}};
		const SDL_MessageBoxData m = {SDL_MESSAGEBOX_INFORMATION, nullptr, "Project Nativ", "Drag Project Nativ into your Applications folder first, then open it from there.", 2, b, nullptr};
		int hit = 0; SDL_ShowMessageBox(&m, &hit);
		if (hit == 1) SDL_OpenURL("file:///Applications");
		return false;
	}
	const size_t c = g_root.rfind("/Contents/Resources");   /* (inside the app: its bundle) */
	const std::string app = c != std::string::npos ? g_root.substr(0, c) : g_root;
	if (getxattr(app.c_str(), "com.apple.quarantine", nullptr, 0, 0, 0) >= 0) (void)!system(("xattr -dr com.apple.quarantine '" + app + "' 2>/dev/null").c_str());
	if (system("xcode-select -p >/dev/null 2>&1") != 0) {
		(void)!system("xcode-select --install >/dev/null 2>&1");
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Project Nativ", "Project Nativ builds each game on your Mac with Apple's free Command Line Tools.\n\nInstall them from the window that just opened, then open Project Nativ again.", nullptr);
		return false;
	}
	return true;
}
#endif

/* nativ --play <title>: that game started as the launcher opens (built first when it needs it, the launcher showing that), and
 * the launcher closed when the game ends -- what a Steam shortcut runs (Add to Steam, the card's menu), so Steam's Game Mode
 * starts the game and sees it end */
static std::string g_autoplay;
int main(int argc, char **argv) {
	if (argc >= 2 && !strcmp(argv[1], "--vita-sync")) {   /* nativ --vita-sync ...: Vita sync from a terminal (vitasync.cpp's cli) */
		g_root = find_root(); g_dump = library_dir();
		vsync::init(pref_dir(), g_dump + "/backups/vita-sync", host_name());
		return vsync::cli(argc - 2, argv + 2);
	}
	for (int i = 1; i + 1 < argc; i++) if (!strcmp(argv[i], "--play")) g_autoplay = argv[i + 1];
	g_root = find_root();
	if (!exists(g_root + "/pipeline/vitarecomp.py")) {   /* (the launcher apart from its folder: run from inside the zip, or copied out alone) */
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Project Nativ", "Project Nativ can't find the rest of its files.\n\nIf you opened it from inside the zip, extract the whole zip first (on Windows: right-click it, Extract All), then open Project Nativ from the extracted folder.", nullptr);
		return 1;
	}
	cascade_resolve_storage();
	g_dump = library_dir();
	set_env("ATIV_DUMP", g_dump);   /* (the stages it runs: the same library whatever their own rule finds) */
	if (portable_install()) {
		set_env("ATIV_PREFS", pref_dir());
		set_env("RECOMP_SETTINGS_SHARED", pref_dir() + "settings.ini");
	}
	refresh_codbod_profile();   /* a named profile owns both settings files, including portable installs */
	const char *shot_path = getenv("ATIV_SHOT");
#ifdef SIGPIPE
	signal(SIGPIPE, SIG_IGN);
#endif
#ifdef __APPLE__
	if (!shot_path && !getenv("ATIV_TASK") && !mac_preflight()) return 0;
#endif
	if (!getenv("PYTHONPYCACHEPREFIX")) set_env("PYTHONPYCACHEPREFIX", pref_dir() + "pycache");   /* (the stages' compiled Python beside the settings: an install is never written) */
	if (!getenv("PYTHONUTF8")) set_env("PYTHONUTF8", "1");   /* (the stages' Python in UTF-8 mode: Windows' cp1252 default crashed an add on a game title outside it) */
#if !defined(_WIN32) && !defined(__APPLE__)
	if (!getenv("ZIG_GLOBAL_CACHE_DIR")) {   /* (Linux's compiler's own cache, kept per user: an AppImage's install can't be written, and it outlives an update) */
		const char *x = getenv("XDG_CACHE_HOME"), *h = getenv("HOME");
		set_env("ZIG_GLOBAL_CACHE_DIR", (x && *x ? std::string(x) : std::string(h ? h : "/tmp") + "/.cache") + "/ProjectNativ/zig");
	}
#endif
	if (const char *t = getenv("ATIV_TASK")) return task_cli(t);   /* (after the caches above: a task's steps run as the window's do) */
	if (!shot_path) {   /* (the last launcher's log kept beside this one's) */
		const std::string d = pref_dir();
		if (!d.empty()) { g_log_file = d + "launcher.log"; remove((d + "launcher.prev.log").c_str()); rename(g_log_file.c_str(), (d + "launcher.prev.log").c_str()); }
	}
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) { fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return 1; }
	int sw = 1280, sh = 800;
	if (const char *s = getenv("ATIV_SHOT_SIZE")) sscanf(s, "%dx%d", &sw, &sh);
	const SDL_DisplayID display = SDL_GetPrimaryDisplay();
	const float scale = shot_path ? 1.0f : std::max(1.0f, SDL_GetDisplayContentScale(display));
	int width = int(1120 * scale), height = int(850 * scale);
	SDL_Rect bounds{};
	if (SDL_GetDisplayUsableBounds(display, &bounds)) {
		const float fit = std::min({1.f, bounds.w * .92f / width, bounds.h * .92f / height});
		width = int(width * fit);
		height = int(height * fit);
	}
	SDL_Window *win = shot_path ? SDL_CreateWindow(reclassified::title, sw, sh, SDL_WINDOW_HIDDEN)
	                            : SDL_CreateWindow(reclassified::title, width, height, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
	g_gpu = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_METALLIB, false, nullptr);
	if (!win || !g_gpu || (!shot_path && !SDL_ClaimWindowForGPUDevice(g_gpu, win))) { fprintf(stderr, "window/GPU: %s\n", SDL_GetError()); return 1; }
	if (!shot_path) SDL_SetGPUSwapchainParameters(g_gpu, win, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, SDL_GPU_PRESENTMODE_VSYNC);
	SDL_SetWindowMinimumSize(win, 420, 480);
	window_icon(win);

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO &io = ImGui::GetIO();
	io.IniFilename = nullptr;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;   /* a controller (or the arrows) moves through everything; L1/R1 the tabs */
	ui::title_face = ui::load_system_font(io, onest_ttf, sizeof onest_ttf);
	ImFontConfig emphasis;
	emphasis.FontDataOwnedByAtlas = false;
	emphasis.RasterizerMultiply = 1.35f;
	reclassified::emphasis = io.Fonts->AddFontFromMemoryTTF((void*)onest_ttf,sizeof onest_ttf,16,&emphasis);
	codbod_load_stance_art(g_root.c_str());
	ui::apply(16.0f, scale); g_dpi_scale = scale;
	ImGui_ImplSDL3_InitForSDLGPU(win);
	ImGui_ImplSDLGPU3_InitInfo info = {};
	info.Device = g_gpu; info.ColorTargetFormat = shot_path ? SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM : SDL_GetGPUSwapchainTextureFormat(g_gpu, win); info.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
	ImGui_ImplSDLGPU3_Init(&info);

	prefs_load();
	apply_ui_scale();
	g_settings_writable = !shot_path || getenv("ATIV_PREFS");
	if (g_settings_writable && g_codbod_profile_id == "default") settings_migrate();
	set_env("RECOMP_SETTINGS_SHARED", shared_path());   /* the games it starts read the same shared file (runtime/core/main.c) */
	library_scan();
	if (!shot_path) { vsync::init(pref_dir(), g_dump + "/backups/vita-sync", host_name()); vsync::set_on_synced(vsync_synced); vsync_library(); vsync::start(); }
	else if (getenv("ATIV_PREFS")) vsync::init(pref_dir(), g_dump + "/backups/vita-sync", "");   /* (a screenshot: a test folder's pairing shown, nothing sent) */
	g_setup_open = g_prefs["setup_done"] != "1" || !g_firmware;   /* first run, or the firmware still missing */
	if (!g_autoplay.empty() && !shot_path) {
		const Game *g = nullptr; for (const Game &x : g_games) if (x.id == g_autoplay) g = &x;
		if (g && g->imported && !g_setup_open) start_play(*g);
		else {
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Project Nativ", ("Project Nativ can't start " + g_autoplay + " yet: add it to your library first.").c_str(), nullptr);
			g_autoplay.clear();
		}
	}
	if (!g_firmware && g_prefs["setup_done"] == "1") g_setup_step = 1;
	if (shot_path) {
		std::string ui_sel = getenv("ATIV_SHOT_UI") ? getenv("ATIV_SHOT_UI") : "library";
		g_setup_open = ui_sel.rfind("setup", 0) == 0;
		if (g_setup_open) g_setup_step = ui_sel.size() > 6 ? atoi(ui_sel.c_str() + 6) : 0;
		g_add_open = ui_sel == "add" || ui_sel == "add:vita"; g_open_vita_popup = ui_sel == "add:vita";
		if (const char *f = getenv("ATIV_SHOT_SCAN")) { scan_load(f); g_add_kind = 0; g_scan_path = "/Volumes/Vita/ux0"; }
		g_drawer = ui_sel == "log";
		g_sac_open = ui_sel.rfind("sac", 0) == 0; g_sac_game = "PCSE00640"; g_sac_rebuilt = ui_sel == "sac:again";
		g_settings_open = ui_sel.rfind("settings", 0) == 0; if (g_settings_open && ui_sel.size() > 9) g_settings_tab = atoi(ui_sel.c_str() + 9);
		if (ui_sel.rfind("game:", 0) == 0) g_game_settings = ui_sel.substr(5);
		if (ui_sel.rfind("name:", 0) == 0) g_name_game = ui_sel.substr(5);
		if (ui_sel.rfind("vplay:", 0) == 0) {   /* the choice before a game starts, with sample saves */
			for (const Game &g : g_games) if (g.id == ui_sel.substr(6)) { g_vplay.id = g.id; g_vplay.name = g.name; }
			g_vplay.check.kind = vsync::CONFLICT;
			g_vplay.check.vita = {"16 Nov, 21:12", "Sample: the Vita's newest save"}; g_vplay.check.pc = {"Today, 00:38", "Sample: this PC's newest save"};
			g_vplay.phase = VP_CHOICE;
		}
		if (getenv("ATIV_SHOT_NOFW") && *getenv("ATIV_SHOT_NOFW")) { g_firmware = false; g_firmware_version.clear(); }
		if (const char *u = getenv("ATIV_SHOT_UPDATE")) { g_update.tag = u; g_update.page = "https://example.invalid/"; }   /* (the notice, without asking anyone) */
		files_check();   /* (an install's own check, as at start: what a damaged copy shows) */
		int r = shot(win, shot_path, sw, sh);
		SDL_WaitForGPUIdle(g_gpu);
		ImGui_ImplSDL3_Shutdown(); ImGui_ImplSDLGPU3_Shutdown(); ImGui::DestroyContext();
		SDL_DestroyGPUDevice(g_gpu); SDL_DestroyWindow(win); SDL_Quit();
		return r;
	}

	update_check_start(); files_check_start();
	bool quit = false;
	while (!quit) {
		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (!capture_binding_key(e)) ImGui_ImplSDL3_ProcessEvent(&e);
			if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && e.window.windowID == SDL_GetWindowID(win))) quit = true;
		}
		if (SDL_GetWindowFlags(win) & SDL_WINDOW_MINIMIZED) { SDL_Delay(50); continue; }
		static const bool idle_gate = [] { const char *e = getenv("ATIV_HUB_IDLE_GATE"); return e && *e && *e != '0'; }();   /* (default OFF: unset or 0 = the loop below runs exactly as before) */
		if (idle_gate && g_task.running && (g_task.kind == "play" || g_task.kind == "cheat-play" || g_task.kind == "profile-play")) { SDL_Delay(50); continue; }   /* (a play task in flight - the launched kinds the completion branch below checks: the hub sits behind the game, so pause the ImGui redraw (a second GPU client) and skip the 1.5 s rescan; the game's end is picked up within one delay (g_refresh is sticky), and that branch's own library_scan() refreshes the library once) */
		pick_poll();
		{	/* a touch screen in use: bigger targets (finger-sized frame padding), until a mouse moves again */
			static bool touch; static ImVec2 pad = ImGui::GetStyle().FramePadding;
			bool t = io.MouseSource == ImGuiMouseSource_TouchScreen;   /* (the SDL backend tags touch-driven pointer events) */
			if (t != touch) { touch = t; ImGui::GetStyle().FramePadding = t ? ImVec2(pad.x * 1.4f, pad.y * 1.8f) : pad; }
		}
		static Uint64 last_scan;
		if (g_task.running && SDL_GetTicks() - last_scan > 1500) { library_scan(); last_scan = SDL_GetTicks(); }   /* (a long add: its card follows) */
		if (g_refresh.exchange(false)) {
			const bool launched = g_task.kind == "play" || g_task.kind == "cheat-play" || g_task.kind == "profile-play";
			if (g_task.kind == "profile") {
				if (g_task.ok) {
					refresh_codbod_profile();
					if (g_task.name=="Profile import") profile_notice("Profile imported","Профиль импортирован");
					else if (g_task.name=="Profile export") profile_notice("Profile exported","Профиль экспортирован");
					else if (g_task.name=="Profile rename") profile_notice("Name saved","Имя сохранено");
					else if (g_task.name=="Profile reset") profile_notice("Progress reset","Прогресс сброшен");
					else if (g_task.name=="Profile delete") profile_notice("Profile deleted","Профиль удалён");
					else if (g_task.name=="Profile create") profile_notice("Profile created","Профиль создан");
				}
				else {
					std::lock_guard<std::mutex> lock(g_log_lock);
					const size_t at = g_log.find("Cannot ", g_task.log_from);
					if (at != std::string::npos) g_failed = g_log.substr(at, g_log.find('\n', at) - at);
				}
			}
			if (g_task.kind == "play") vsync_after_play(g_task.game, !g_autoplay.empty() && g_task.ok);   /* (Nativ's save to a paired Vita; before quitting, when --play quits) */
			if (launched && !g_autoplay.empty() && g_task.ok) quit = true;   /* (--play: the game ended, and with it the launcher Steam started) */
			else if (launched) { SDL_RestoreWindow(win); SDL_RaiseWindow(win); }   /* (the game closed: back to the library) */
			library_scan();
			if (g_task.kind == "scan" && g_task.ok) scan_load(scan_file());
			if (g_task.kind == "report" && g_task.ok) open_folder(g_dump + "/reports");
			if (g_task.kind == "library" && g_task.ok && g_prefs["portable_pending"] == "1") {   /* (Make this install portable: the marker, now the library is here) */
				if (FILE *o = fopen((g_root + "/portable.txt").c_str(), "w")) { fputs("Project Nativ keeps its library and settings in this folder (library, settings).\n", o); fclose(o); }
				prefs_set("portable_pending", ""); set_env("ATIV_PREFS", pref_dir()); set_env("RECOMP_SETTINGS_SHARED", pref_dir() + "settings.ini");
			}
			if (g_task.kind == "library") { std::string was = g_dump; set_env("ATIV_DUMP", ""); g_dump = library_dir(); set_env("ATIV_DUMP", g_dump); prefs_load(); if (g_dump != was) library_scan(); }   /* (a move: the library's new place) */
			if (launched) {   /* Windows refused the game (vitarecomp's SAC_BLOCKED line): the Smart App Control dialog */
				bool blocked;
				{ std::lock_guard<std::mutex> l(g_log_lock); blocked = !g_task.ok && g_log.find("Smart App Control is on", g_task.log_from) != std::string::npos; }
				if (blocked && g_sac_game != g_task.game) g_sac_rebuilt = false;   /* (another game: its first refusal) */
				if (blocked) { g_sac_game = g_task.game; g_sac_open = true; } else g_sac_rebuilt = false;
			}
		}
		ImGui_ImplSDLGPU3_NewFrame(); ImGui_ImplSDL3_NewFrame(); ImGui::NewFrame();
		hub_ui(win);
		ImGui::Render();
		ImDrawData *dd = ImGui::GetDrawData();
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(g_gpu);
		SDL_GPUTexture *swap = nullptr;
		if (cmd && SDL_WaitAndAcquireGPUSwapchainTexture(cmd, win, &swap, nullptr, nullptr) && swap && dd->DisplaySize.x > 0) {
			ImGui_ImplSDLGPU3_PrepareDrawData(dd, cmd);
			SDL_GPUColorTargetInfo ti = {};
			ti.texture = swap; ti.clear_color = SDL_FColor{ui::bg.x, ui::bg.y, ui::bg.z, 1}; ti.load_op = SDL_GPU_LOADOP_CLEAR; ti.store_op = SDL_GPU_STOREOP_STORE;
			SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &ti, 1, nullptr);
			ImGui_ImplSDLGPU3_RenderDrawData(dd, cmd, rp);
			SDL_EndGPURenderPass(rp);
		}
		if (cmd) SDL_SubmitGPUCommandBuffer(cmd);
	}
	task_cancel();
	if (g_task.reader.joinable()) g_task.reader.join();
	vsync::stop();
	SDL_WaitForGPUIdle(g_gpu);
	for (auto &kv : g_tex) if (kv.second.t) SDL_ReleaseGPUTexture(g_gpu, kv.second.t);
	ImGui_ImplSDL3_Shutdown(); ImGui_ImplSDLGPU3_Shutdown(); ImGui::DestroyContext();
	SDL_ReleaseWindowFromGPUDevice(g_gpu, win); SDL_DestroyGPUDevice(g_gpu); SDL_DestroyWindow(win); SDL_Quit();
	return 0;
}
