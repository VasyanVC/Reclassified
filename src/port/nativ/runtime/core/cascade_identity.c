/* Reclassified Windows package only. Accept known files before mapping guest data. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct pin { const char *path, *hash, *alternate; };
struct edition { const char *id, *entry; const struct pin *files, *images; };
#include "cascade_pins.inc"

static int matches(BCRYPT_ALG_HANDLE alg, const char *path, const struct pin *pin, int retain) {
    wchar_t wide[4096];
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1, wide, 4096)) return 0;
    HANDLE file = CreateFileW(wide, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                              FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (file == INVALID_HANDLE_VALUE) return 0;
    BCRYPT_HASH_HANDLE ctx = NULL;
    static unsigned char buffer[1024*1024];
    unsigned char hash[32];
    char hex[65];
    int ok = 0;
    if (GetFileType(file) != FILE_TYPE_DISK || BCryptCreateHash(alg, &ctx, NULL, 0, NULL, 0, 0)) goto done;
    for (;;) {
        DWORD n;
        if (!ReadFile(file, buffer, sizeof buffer, &n, NULL)) goto done;
        if (!n) break;
        if (BCryptHashData(ctx, buffer, n, 0)) goto done;
    }
    if (BCryptFinishHash(ctx, hash, 32, 0)) goto done;
    for (int i=0;i<32;i++) sprintf(hex+i*2,"%02x",hash[i]);
    ok = !strcmp(hex,pin->hash) || (pin->alternate && !strcmp(hex,pin->alternate));
done:
    if (ctx) BCryptDestroyHash(ctx);
    /* Hold program images read-only for the lifetime of the process. */
    if (!retain || !ok) CloseHandle(file);
    return ok;
}

static int verify(BCRYPT_ALG_HANDLE alg, const struct edition *ed, const char *root) {
    char path[4096], list[4096];
    const char *mods = getenv("RECOMP_MODULES");
    if (!mods || strlen(mods) >= sizeof list) return 0;
    strcpy(list,mods);
    char *next = list;
    for (const struct pin *p=ed->images; p->path; ++p) {
        char *name = "game.img";
        if (p != ed->images) {
            if (!next) return 0;
            name = next;
            next = strchr(name,',');
            if (next) *next++ = 0;
        }
        if (!matches(alg,name,p,1)) return 0;
    }
    if (next) return 0;
    const struct pin *sets[] = {system_files, ed->files};
    for (int i=0;i<2;i++) {
        for (const struct pin *p=sets[i]; p->path; ++p) {
            int n=snprintf(path,sizeof path,"%s/%s",root,p->path);
            if (n<0 || n >= (int)sizeof path || !matches(alg,path,p,0)) {
                fprintf(stderr,"Reclassified: file check failed: %s\n",p->path);
                return 0;
            }
        }
    }
    return 1;
}

int cascade_identity(int argc, char **argv) {
    const char *id=getenv("RECOMP_CODBOD_EDITION"), *root=getenv("ATIV_DUMP");
    if (argc<3 || !root || !*root || !id || strcmp(argv[1],"game.img")) return 0;
#ifdef CASCADE_BASE
    if (!getenv("RECOMP_CODBOD_BASE")) return 0;
#else
    if (getenv("RECOMP_CODBOD_BASE")) return 0;
#endif
    for (const struct edition *ed=editions; ed->id; ++ed) {
        if (strcmp(id,ed->id) || strcmp(argv[2],ed->entry)) continue;
        BCRYPT_ALG_HANDLE alg;
        if (BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,NULL,0)) return 0;
        int ok=verify(alg,ed,root);
        BCryptCloseAlgorithmProvider(alg,0);
        return ok;
    }
    return 0;
}
