/* Game-only caption artwork. The native frame keeps mouse hit testing, Snap,
 * accessibility, the system menu, transitions and the three window buttons. */
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <SDL3/SDL.h>

static const COLORREF background = RGB(25,26,29);
static SDL_Surface *wordmark;
static HANDLE private_font;

static void *asset(int id, DWORD *size) {
    HRSRC res = FindResourceW(NULL, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10));
    if (!res) return NULL;
    *size = SizeofResource(NULL, res);
    return LockResource(LoadResource(NULL, res));
}

static int scaled(int px, UINT dpi) { return MulDiv(px, dpi, 96); }

/* Windows still owns the button hit areas. Only the artwork changes. */
static int hot, down, fade[3];
static const int hits[3] = {HTMINBUTTON,HTMAXBUTTON,HTCLOSE};

static void animate(HWND badge) {
    BOOL pending = FALSE;
    for (int i=0;i<3;i++) {
        int goal = hot == hits[i] ? 6 : 0;
        fade[i] += (goal > fade[i]) - (goal < fade[i]);
        pending |= fade[i] != goal;
    }
    if (!pending) KillTimer(badge,1);
    InvalidateRect(badge,NULL,FALSE);
}

static COLORREF blend(COLORREF a,COLORREF b,int amount) {
    return RGB((GetRValue(a)*(6-amount)+GetRValue(b)*amount)/6,
               (GetGValue(a)*(6-amount)+GetGValue(b)*amount)/6,
               (GetBValue(a)*(6-amount)+GetBValue(b)*amount)/6);
}

static void controls(HWND badge,HDC dc,RECT bar,UINT dpi) {
    int width = scaled(46,dpi), d = scaled(5,dpi), y = bar.bottom/2;
    for (int i=0;i<3;i++) {
        RECT button = {bar.right-width*(3-i),0,bar.right-width*(2-i),bar.bottom};
        int x = (button.left+button.right)/2;
        COLORREF hover = i==2 ? (down ? RGB(224,94,0) : RGB(255,123,33)) : RGB(59,57,55);
        SetDCBrushColor(dc,blend(background,hover,fade[i]));
        FillRect(dc,&button,GetStockObject(DC_BRUSH));
        HPEN pen = CreatePen(PS_SOLID,i==2 ? scaled(2,dpi) : 1,
            blend(RGB(230,230,230),0,i==2 ? fade[i] : 0));
        HGDIOBJ old = SelectObject(dc,pen);
        if (i==0) {
            MoveToEx(dc,x-d,y,NULL); LineTo(dc,x+d+1,y);
        } else if (i==1) {
            HGDIOBJ brush = SelectObject(dc,GetStockObject(HOLLOW_BRUSH));
            if (IsZoomed(GetWindow(badge,GW_OWNER))) {
                int t=scaled(2,dpi);
                Rectangle(dc,x-d+t,y-d,x+d+1,y+d-t+1);
                RECT front={x-d,y-d+t,x+d-t+1,y+d+1};
                FillRect(dc,&front,GetStockObject(DC_BRUSH));
                Rectangle(dc,front.left,front.top,front.right,front.bottom);
            } else Rectangle(dc,x-d,y-d,x+d+1,y+d+1);
            SelectObject(dc,brush);
        } else {
            MoveToEx(dc,x-d,y-d,NULL); LineTo(dc,x+d,y+d);
            MoveToEx(dc,x-d,y+d,NULL); LineTo(dc,x+d,y-d);
        }
        SelectObject(dc,old);
        DeleteObject(pen);
    }
}

static LRESULT CALLBACK paint_brand(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_TIMER) { animate(hwnd); return 0; }
    if (msg == WM_NCHITTEST) return HTTRANSPARENT;
    if (msg == WM_ERASEBKGND) return 1;
    if (msg != WM_PAINT) return DefWindowProcW(hwnd, msg, wp, lp);
    PAINTSTRUCT ps;
    HDC target = BeginPaint(hwnd, &ps);
    RECT r;
    GetClientRect(hwnd, &r);
    HDC dc = CreateCompatibleDC(target);
    HBITMAP buffer = CreateCompatibleBitmap(target,r.right,r.bottom);
    HGDIOBJ saved = SelectObject(dc,buffer);
    SetDCBrushColor(dc, background);
    FillRect(dc, &r, GetStockObject(DC_BRUSH));
    UINT dpi = GetDpiForWindow(hwnd);
    int w = scaled(146, dpi), h = MulDiv(w, wordmark->h, wordmark->w);
    BITMAPINFO bm = {0};
    bm.bmiHeader = (BITMAPINFOHEADER){sizeof(BITMAPINFOHEADER),wordmark->w,-wordmark->h,1,32,BI_RGB};
    SetStretchBltMode(dc, HALFTONE);
    SetBrushOrgEx(dc, 0, 0, NULL);
    StretchDIBits(dc, scaled(10,dpi), (r.bottom-h)/2, w,h, 0,0,wordmark->w,wordmark->h,
                  wordmark->pixels,&bm,DIB_RGB_COLORS,SRCCOPY);
    HFONT font = CreateFontW(-scaled(12,dpi),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,
                             0,0,ANTIALIASED_QUALITY,0,private_font ? L"Onest" : L"Segoe UI");
    HGDIOBJ prev = SelectObject(dc,font);
    SetBkMode(dc,TRANSPARENT);
    SetTextColor(dc,RGB(193,194,198));
    r.left = w + scaled(22,dpi);
    r.right -= scaled(138,dpi);
    DrawTextA(dc,"Version " RECLASSIFIED_VERSION,-1,&r,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
    SelectObject(dc,prev);
    DeleteObject(font);
    GetClientRect(hwnd,&r);
    controls(hwnd,dc,r,dpi);
    BitBlt(target,0,0,r.right,r.bottom,dc,0,0,SRCCOPY);
    SelectObject(dc,saved);
    DeleteObject(buffer);
    DeleteDC(dc);
    EndPaint(hwnd,&ps);
    return 0;
}

static void position_brand(HWND game, HWND badge) {
    UINT dpi = GetDpiForWindow(game);
    POINT p = {0,0};
    ClientToScreen(game,&p);
    RECT client;
    GetClientRect(game,&client);
    RECT frame;
    if (FAILED(DwmGetWindowAttribute(game,DWMWA_EXTENDED_FRAME_BOUNDS,&frame,sizeof frame)))
        GetWindowRect(game,&frame);
    int top = IsZoomed(game) ? p.y - GetSystemMetricsForDpi(SM_CYCAPTION,dpi) - scaled(8,dpi) : frame.top+1;
    int height = p.y-top;
    if (!IsWindowVisible(game) || IsIconic(game) ||
        (GetWindowLongW(game,GWL_STYLE) & WS_CAPTION) != WS_CAPTION ||
        height<scaled(18,dpi) || height>scaled(64,dpi) || client.right<scaled(325,dpi)) {
        ShowWindow(badge,SW_HIDE);
        return;
    }
    RECT previous;
    GetClientRect(badge,&previous);
    if (previous.right!=client.right || previous.bottom!=height) {
        int radius=IsZoomed(game)?0:scaled(14,dpi);
        HRGN clip=CreateRoundRectRgn(0,0,client.right+1,height+radius+1,radius,radius);
        if (!SetWindowRgn(badge,clip,FALSE)) DeleteObject(clip);
        InvalidateRect(badge,NULL,FALSE);
    }
    SetWindowPos(badge,NULL,p.x,top,client.right,height,
                 SWP_NOZORDER|SWP_NOACTIVATE|SWP_SHOWWINDOW|SWP_NOOWNERZORDER);
}

static LRESULT CALLBACK follow_game(HWND game, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    HWND badge = (HWND)data;
    if (msg==WM_NCMOUSEMOVE || msg==WM_NCMOUSELEAVE || msg==WM_NCLBUTTONDOWN || msg==WM_NCLBUTTONUP || msg==WM_CAPTURECHANGED) {
        int next = (msg==WM_NCMOUSEMOVE || msg==WM_NCLBUTTONDOWN) ? (int)wp : 0;
        if (next!=HTCLOSE && next!=HTMINBUTTON && next!=HTMAXBUTTON) next=0;
        if (next!=hot || msg==WM_NCLBUTTONDOWN || down) {
            hot=next;
            down=msg==WM_NCLBUTTONDOWN;
            SetTimer(badge,1,15,NULL);
            if (hot) {
                TRACKMOUSEEVENT track = {sizeof track,TME_LEAVE|TME_NONCLIENT,game,0};
                TrackMouseEvent(&track);
            }
        }
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(game,follow_game,id);
        if (IsWindow(badge)) DestroyWindow(badge);
        if (private_font) RemoveFontMemResourceEx(private_font);
        SDL_DestroySurface(wordmark);
    }
    LRESULT result = DefSubclassProc(game,msg,wp,lp);
    if (msg == WM_WINDOWPOSCHANGED || msg == WM_DPICHANGED || msg == WM_STYLECHANGED || msg == WM_SHOWWINDOW)
        position_brand(game,badge);
    return result;
}

void reclassified_style_window(void *handle) {
    HWND game = (HWND)handle;
    if (!game) return;
    for (int small = 0; small <= 1; ++small) {
        HICON icon = LoadImageW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(1), IMAGE_ICON,
            GetSystemMetrics(small ? SM_CXSMICON : SM_CXICON),
            GetSystemMetrics(small ? SM_CYSMICON : SM_CYICON), LR_SHARED);
        if (icon) SendMessageW(game,WM_SETICON,small ? ICON_SMALL : ICON_BIG,(LPARAM)icon);
    }
    HIGHCONTRASTW hc = { sizeof hc };
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof hc,&hc,0) && (hc.dwFlags & HCF_HIGHCONTRASTON)) return;
    BOOL dark = TRUE;
    DWORD corner = 2;
    DwmSetWindowAttribute(game,20,&dark,sizeof dark);
    DwmSetWindowAttribute(game,33,&corner,sizeof corner);
    DwmSetWindowAttribute(game,35,&background,sizeof background);

    DWORD size;
    void *bytes = asset(2,&size);
    if (!bytes) return;
    SDL_Surface *src = SDL_LoadPNG_IO(SDL_IOFromConstMem(bytes,size),true);
    if (!src) return;
    wordmark = SDL_CreateSurface(src->w,src->h,SDL_PIXELFORMAT_BGRA32);
    if (wordmark) {
        SDL_FillSurfaceRect(wordmark,NULL,SDL_MapSurfaceRGB(wordmark,25,26,29));
        SDL_BlitSurface(src,NULL,wordmark,NULL);
    }
    SDL_DestroySurface(src);
    if (!wordmark) return;
    WNDCLASSW cls = {.lpfnWndProc=paint_brand,.hInstance=GetModuleHandleW(NULL),.lpszClassName=L"ReclassifiedCaption"};
    RegisterClassW(&cls);
    HWND badge = CreateWindowExW(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,
        cls.lpszClassName,L"",WS_POPUP,0,0,0,0,game,NULL,cls.hInstance,NULL);
    if (!badge || !SetLayeredWindowAttributes(badge,0,255,LWA_ALPHA) ||
        !SetWindowSubclass(game,follow_game,1,(DWORD_PTR)badge)) {
        if (badge) DestroyWindow(badge);
        SDL_DestroySurface(wordmark);
        return;
    }
    DWORD fonts;
    bytes = asset(3,&size);
    if (bytes) private_font = AddFontMemResourceEx(bytes,size,NULL,&fonts);
    position_brand(game,badge);
}
