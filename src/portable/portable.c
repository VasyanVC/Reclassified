/* Reclassified 0.0.2. No registry changes or elevated install. */
#define UNICODE 1
#define _UNICODE 1
#include <windows.h>
#include <wchar.h>
#ifdef RECLASSIFIED_SDK
#include <shellapi.h>
static int managed, preparing;
#endif
#include <strsafe.h>
static wchar_t base[1024], path[1200], app[1200], cmd[1250], envPath[4096];
static void fail(const wchar_t *reason) {
    MessageBoxW(NULL,reason,L"Reclassified 0.0.2",MB_ICONERROR|MB_OK);
    ExitProcess(72);
}
static const wchar_t *local(const wchar_t *rel) {
#ifdef RECLASSIFIED_SDK
    // Route all generated paths together. App files stay in the installation.
    if (managed && !wcsncmp(rel,L"Data",4) && (rel[4]==0 || rel[4]==L'\\')) {
        if (FAILED(StringCchPrintfW(path,1200,L"%ls\\recompdata%ls",base,rel+4))) fail(L"Path too long.");
        return path;
    }
#endif
    if (FAILED(StringCchPrintfW(path,1200,L"%ls\\%ls",base,rel))) fail(L"Path too long.");
    return path;
}
static void env(const wchar_t *name,const wchar_t *val) {
    if (!SetEnvironmentVariableW(name,val)) fail(L"Could not configure portable environment.");
}
static void dir(const wchar_t *rel) {
    local(rel);
    if (!CreateDirectoryW(path,NULL) && GetLastError()!=ERROR_ALREADY_EXISTS)
        fail(L"Extract the complete archive to a writable local folder with a shorter path.");
    DWORD a=GetFileAttributesW(path);
    if (a==INVALID_FILE_ATTRIBUTES || !(a&FILE_ATTRIBUTE_DIRECTORY) || (a&FILE_ATTRIBUTE_REPARSE_POINT))
        fail(L"Use a regular folder for the portable application and its data.");
}
static void file(const wchar_t *rel) {
    if(GetFileAttributesW(local(rel))==INVALID_FILE_ATTRIBUTES)
        fail(L"Incomplete package. Extract the entire ZIP to a writable local folder.");
}
static int prefix(const wchar_t *s,const wchar_t *p) {return !_wcsnicmp(s,p,wcslen(p));}
int WINAPI wWinMain(HINSTANCE current,HINSTANCE prev,LPWSTR args,int show) {
    DWORD n=GetModuleFileNameW(NULL,base,1024);
    if (!n || n>=1024 || !wcsrchr(base,L'\\')) fail(L"Cannot resolve the application folder.");
    *wcsrchr(base,L'\\')=0;
#ifdef RECLASSIFIED_SDK
    wchar_t host[4]={0};
    managed=GetEnvironmentVariableW(L"RECOMPLAUNCHER",host,4)==1 && host[0]==L'1';
    if (managed) {
        // Reject foreign roots rather than writing to the wrong installation.
        wchar_t data[1200],full[1200];
        DWORD len=GetEnvironmentVariableW(L"RECOMPLAUNCHER_DATA",data,1200);
        if (len) {
            if (len>=1200) return 73;
            DWORD count=GetFullPathNameW(data,1200,full,NULL);
            if (!count || count>=1200) return 73;
            while (count && full[count-1]==L'\\') full[--count]=0;
            const wchar_t *canonical=wcsncmp(full,L"\\\\?\\",4)==0 ? full+4 : full;
            const wchar_t *expected=local(L"Data");
            if (!wcsncmp(expected,L"\\\\?\\",4)) expected+=4;
            if (_wcsicmp(canonical,expected)) return 73;
        }
    }
#endif
    file(L"App\\Bin\\LauncherShell.exe"); file(L"App\\Bin\\Launcher.exe");
    file(L"App\\Bin\\LauncherWeb\\index.html"); file(L"App\\Nativ\\python\\python.exe");
    file(L"App\\WebView2\\msedgewebview2.exe"); file(L"App\\Nativ\\7zip\\7z.exe");
    dir(L"Data"); dir(L"Data\\Temp"); dir(L"Data\\Library"); dir(L"Data\\player");
    dir(L"Data\\profiles"); dir(L"Data\\WebView"); dir(L"Data\\cache"); dir(L"Data\\DotNet");
    HANDLE test=CreateFileW(local(L"Data\\.write-check"),GENERIC_WRITE,0,NULL,CREATE_NEW,
        FILE_ATTRIBUTE_TEMPORARY|FILE_FLAG_DELETE_ON_CLOSE,NULL);
    if(test==INVALID_HANDLE_VALUE) fail(L"Data is not writable. Move the folder to a writable location.");
    CloseHandle(test);
    wchar_t flag[4]={0};
    int qa=GetEnvironmentVariableW(L"ATIV_WEB_QA",flag,4)==1 && flag[0]==L'1';
    int mute=GetEnvironmentVariableW(L"RECOMP_VOLUME",flag,4)==1 && flag[0]==L'0';
    LPWCH block=GetEnvironmentStringsW();
    if (!block) fail(L"Could not read the environment.");
    for(wchar_t *s=block;*s;s+=wcslen(s)+1) {
        wchar_t *e=wcschr(s,L'=');
        if (!e || e==s) continue;
        *e=0;
        if(prefix(s,L"SDL_") || prefix(s,L"ATIV_") || prefix(s,L"RECOMP_") || prefix(s,L"CODBOD_") || prefix(s,L"WEBVIEW2_")
           || prefix(s,L"PYTHON") || prefix(s,L"CASCADE_") || !_wcsicmp(s,L"EXTRA_ENV") || prefix(s,L"DOTNET_")) {
           if(!qa || (_wcsicmp(s,L"ATIV_WEB_SIZE") && _wcsicmp(s,L"ATIV_WEB_QA") &&
             _wcsicmp(s,L"WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS") && _wcsicmp(s,L"ATIV_SHELL_HIBERNATE") &&
             _wcsicmp(s,L"ATIV_TELEMETRY_RECORD_INPUT") && _wcsicmp(s,L"RECOMP_HEADLESS")))
               env(s,NULL);
        }
        *e=L'=';
    }
    FreeEnvironmentStringsW(block);
    wchar_t win[1024],system[1024];
    DWORD a=GetWindowsDirectoryW(win,1024),b=GetSystemDirectoryW(system,1024);
    if(!a || a>=1024 || !b || b>=1024 || FAILED(StringCchPrintfW(envPath,4096,
        L"%ls;%ls;%ls",local(L"App\\Nativ\\python"),system,win))) fail(L"Cannot locate Windows.");
    env(L"PATH",envPath);
    #include "settings.h"
#ifdef RECLASSIFIED_SDK
    if (managed) {
        int count=0;
        LPWSTR *argv=CommandLineToArgvW(GetCommandLineW(),&count);
        if (!argv) return 74;
        // Only these literal input paths reach the native picker. Never run a command from a path.
        for(int i=1;i<count;i++) {
            const wchar_t *arg=argv[i];
            if (!wcscmp(arg,L"--rl-prepare")) {
                preparing=1;
                env(L"ATIV_RL_PREPARE",L"1");
            }
            else if (prefix(arg,L"--rl-game=")) env(L"ATIV_RL_GAME",arg+10);
            else if (prefix(arg,L"--rl-update=")) env(L"ATIV_RL_UPDATE",arg+12);
            else if (prefix(arg,L"--rl-system=")) env(L"ATIV_RL_SYSTEM",arg+12);
            else if (!wcscmp(arg,L"--rl-quiet-menu")) env(L"ATIV_RL_QUIET_MENU",L"1");
        }
        LocalFree(argv);
    }
#endif
    if(qa) {
        env(L"ATIV_SESSION_LOG_DIR",local(L"Data\\telemetry"));
        env(L"SDL_AUDIODRIVER",L"dummy");
        if(GetEnvironmentVariableW(L"RECOMP_HEADLESS",flag,4)==1 && flag[0]==L'1')
            env(L"EXTRA_ENV",L"RECOMP_VOLUME=0 RECOMP_SHOT=489 RECOMP_SHOT_FROM=489 RECOMP_SHOT_LAST=489");
    }
    else env(L"ATIV_SHELL_HIBERNATE",L"release");
    if(mute||qa) env(L"RECOMP_VOLUME",L"0");
    if(!SetCurrentDirectoryW(local(L"App\\Bin"))) fail(L"Application folder unavailable.");
    StringCchCopyW(app,1200,local(L"App\\Bin\\LauncherShell.exe"));
    StringCchPrintfW(cmd,1250,L"\"%ls\"",app);
    STARTUPINFOW si={0}; si.cb=sizeof(si); PROCESS_INFORMATION pi={0};
    BOOL inherit=FALSE;
#ifdef RECLASSIFIED_SDK
    if (preparing) {
        // Preserve the host's progress pipe only for the headless setup step.
        si.hStdOutput=GetStdHandle(STD_OUTPUT_HANDLE);
        si.hStdError=GetStdHandle(STD_ERROR_HANDLE);
        si.hStdInput=GetStdHandle(STD_INPUT_HANDLE);
        if (si.hStdOutput && si.hStdOutput!=INVALID_HANDLE_VALUE) {
            si.dwFlags|=STARTF_USESTDHANDLES;
            inherit=TRUE;
        }
    }
#endif
    if(!CreateProcessW(app,cmd,NULL,NULL,inherit,0,NULL,NULL,&si,&pi)) fail(L"Cannot start LauncherShell.exe.");
    CloseHandle(pi.hThread);
    DWORD code=1;
    if(WaitForSingleObject(pi.hProcess,INFINITE)==WAIT_OBJECT_0) GetExitCodeProcess(pi.hProcess,&code);
    CloseHandle(pi.hProcess);
    return (int)code;
}
