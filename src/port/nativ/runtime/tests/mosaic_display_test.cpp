// Windows + SDL3. Compile with assertions enabled and link SDL3.
// Simulate two monitors, including a stale SDL order and stale fullscreen location.
// Never move a real window or read/write profile preferences.
#ifdef NDEBUG
#error Run the display test with assertions enabled
#endif
#include <SDL3/SDL.h>
#include <windows.h>
#include <cassert>
#include <cstdio>
#include <string>
static SDL_WindowFlags fake_flags;
static SDL_DisplayID current = 1;
static bool bad_move;
static std::string sequence;
static bool position(SDL_Window*, int x, int y) {
    assert(!(fake_flags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED)));
    assert(x==y && SDL_WINDOWPOS_ISCENTERED(x));
    sequence += 'P';
    if(bad_move){bad_move=false;return false;}
    current=x&0xffff;
    return true;
}
static bool fake_full(SDL_Window*, bool enabled) {
    sequence += enabled?'F':'f';
    if(enabled) fake_flags|=SDL_WINDOW_FULLSCREEN;
    else fake_flags&=~SDL_WINDOW_FULLSCREEN;
    return true;
}
static bool maximize(bool enabled) {
    sequence += enabled?'M':'m';
    if(enabled) fake_flags|=SDL_WINDOW_MAXIMIZED;
    else fake_flags&=~SDL_WINDOW_MAXIMIZED;
    return true;
}
static SDL_DisplayID primary_id=1, stale_location=0, missing=0;
static Uint64 ticks=0;
static int queries=0;
static SDL_DisplayID *displays(int *count){
    *count=2;
    auto ids=(SDL_DisplayID*)SDL_malloc(2*sizeof(SDL_DisplayID));
    ids[0]=1;ids[1]=2;return ids;
}
#define SDL_GetDisplays displays
#define SDL_GetTicks() ticks
static bool info(HMONITOR monitor, MONITORINFO *ptr) {
    ++queries;
    if(missing && missing==(uintptr_t)monitor)return false;
    ptr->dwFlags=(uintptr_t)monitor==primary_id?MONITORINFOF_PRIMARY:0;
    if(ptr->cbSize==sizeof(MONITORINFO))return true;
    auto out=(MONITORINFOEXA*)ptr;
    snprintf(out->szDevice,32,"DISPLAY%u",(unsigned)(uintptr_t)monitor);
    return true;
}
#define SDL_GetWindowFlags(a) fake_flags
#define SDL_GetDisplayForWindow(a) (stale_location?stale_location:current)
#define SDL_GetWindowProperties(a) 99
#define MonitorFromWindow(a,b) ((HMONITOR)(uintptr_t)current)
#define SDL_GetDisplayProperties(a) (a)
#define SDL_GetPointerProperty(a,b,c) ((void*)(uintptr_t)(a))
#define GetMonitorInfoA info_mock
static bool info_mock(HMONITOR a, MONITORINFO *b){return info(a,b);}
#define SDL_SetWindowPosition position
#define SDL_SyncWindow(a) true
#define SDL_SetWindowFullscreen fake_full
#define SDL_RestoreWindow(a) maximize(false)
#define SDL_MaximizeWindow(a) maximize(true)
#define SDL_GetPrimaryDisplay() 1
static int writes;
static const char *test_env(const char *key) {
    return std::string(key) == "RECOMP_CODBOD_DISPLAY_REPLY" ? "mock" : nullptr;
}
#define SDL_getenv test_env
#define SDL_SaveFile(path,data,size) (++writes, true)
#include "../ui/mosaic_display.h"
int main(){
    SDL_Window *w=(SDL_Window*)(uintptr_t)1;
    assert(mosaic_initial_display(2)==1);
    int n = 0;
    for (SDL_WindowFlags state : {(SDL_WindowFlags)0,SDL_WINDOW_FULLSCREEN,SDL_WINDOW_MAXIMIZED}){
        fake_flags=state;
        current=1;
        sequence.clear();
        pending_display={2,"DISPLAY2"};
        mosaic_apply_display(w,0);
        std::string expected=state==SDL_WINDOW_FULLSCREEN?"fPF":state==SDL_WINDOW_MAXIMIZED?"mPM":"P";
        assert(current==2 && !display_failed && fake_flags==state && sequence==expected);
        ++n;
        sequence.clear();
        pending_display={1,""};
        mosaic_apply_display(w,0);
        assert(current==1 && !display_failed && fake_flags==state && sequence==expected);
        ++n;
        bad_move=true;
        pending_display={2,"DISPLAY2"};
        mosaic_apply_display(w,0);
        assert(current==1 && display_failed && fake_flags==state && selected_display.key.empty());
        ++n;
        sequence.clear();
        pending_display={2,"DISPLAY7"};
        mosaic_apply_display(w,0);
        assert(current==1 && display_failed && fake_flags==state && sequence.empty());
        ++n;
        auto tick=[&](int ms){ticks+=ms;mosaic_apply_display(w,0);};
        selected_display={}; primary_id=1; current=1;
        mosaic_apply_display(w,mosaic_initial_display(2));
        sequence.clear();
        const int before = writes;
        queries=0;
        for(int i=0;i<399;i++)tick(1);
        assert(!queries && sequence.empty());
        current=2; tick(401); assert(current==2&&sequence.empty());
        current=1;primary_id=2;tick(400);assert(current==1);
        primary_id=0;tick(160);assert(current==1&&sequence.empty());
        primary_id=2;tick(400);tick(160);
        assert(current==2&&sequence==expected&&fake_flags==state&&selected_display.key.empty());
        sequence.clear();
        primary_id=1;fake_flags|=SDL_WINDOW_MINIMIZED;tick(500);tick(500);
        assert(sequence.empty()&&current==2);
        fake_flags=state;tick(400);tick(160);assert(current==1&&sequence==expected);
        primary_id=2;tick(400);bad_move=true;tick(160);
        assert(display_failed&&current==1&&fake_flags==state);
        sequence.clear();tick(1499);assert(sequence.empty());
        tick(1);tick(160);assert(current==2&&!display_failed&&fake_flags==state);
        assert(writes==before);
        primary_id=1;tick(400);pending_display={2,"DISPLAY2"};tick(160);
        sequence.clear();tick(1000);tick(1000);
        assert(current==2&&sequence.empty()&&selected_display.id==2);
        pending_display={1,""};tick(1);
        assert(current==1&&selected_display.key.empty());
        primary_id=2;tick(400);primary_id=1;tick(160);assert(current==1);
        primary_id=2;tick(400);current=2;sequence.clear();tick(160);
        assert(sequence.empty()&&accepted_primary==2);
        primary_id=1;
        stale_location=1;tick(400);tick(160);
        assert(current==1 && accepted_primary==1);
        stale_location=0;
        pending_display={2,"DISPLAY2"};tick(1);missing=2;tick(400);tick(160);
        assert(current==1 && accepted_primary==1 && selected_display.key=="DISPLAY2");
        missing=0;pending_display={1,""};tick(1);
        assert(writes==before+4);
        n+=12;
    }
    printf("PASS %d simulated two-display moves and negative tests\n",n);
    int errors=0;

    for (SDL_WindowFlags state : {(SDL_WindowFlags)0,SDL_WINDOW_FULLSCREEN,SDL_WINDOW_MAXIMIZED}){
        fake_flags=state; current=1; stale_location=2;
        selected_display={}; pending_display={2,"DISPLAY2"};
        const int before=writes;
        mosaic_apply_display(w,0);
        printf("flags %llu actual %u selected %u failure %d writes %d\n",
            (unsigned long long)state,current,selected_display.id,(int)display_failed,writes-before);
        const bool applied=current==2 && !display_failed && selected_display.id==2 &&
            selected_display.key=="DISPLAY2" && writes==before+1;
        if(fake_flags!=state || !applied) ++errors;
        current=1; bad_move=true; selected_display={}; pending_display={2,"DISPLAY2"};
        const int saved=writes;
        mosaic_apply_display(w,0);
        assert(display_failed && current==1 && fake_flags==state && writes==saved && !selected_display.id);
    }
    assert(!errors);
}
