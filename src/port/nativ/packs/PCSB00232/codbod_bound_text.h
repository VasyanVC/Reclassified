/* Resolve inline controls when the title requests a localized string.
 * Keep the original text for non-controls and the separate HUD square
 * atlas path (reload vs. hold, including the layout editor's anchors). */
#include <uchar.h>
#include "../../runtime/ui/padbind.h"
#include "../../runtime/ui/cascade_bindings.h"
#include "../../runtime/ui/codbod_inline_icon.h"

enum { TEXT_LIMIT = 256 };
static const struct {
    const char *key;
    const char16_t *ru, *pl;
    int first, second;
} bound_lines[] = {
    {"UI_DESCRIP_TUTORIAL", u"Пройти обучение в режиме «Испытание на время»?<br>@ Подтвердить    @ Назад", u"Rozpocząć trening w trybie próby czasowej?<br>@ Zatwierdź    @ Wstecz",PBA_CROSS,PBA_CIRCLE},
    {"UI_CONTROL_BUTTON_SELECT",u"@ Счёт",u"@ Wynik",PBA_SELECT},
    {"UI_CONTROL_BUTTON_START",u"@ Меню",u"@ Menu",PBA_START},
    {"UI_CONTROL_DPAD_LEFT",u"@ Гранатомёт",u"@ Granatnik",PBA_LEFT},
    {"UI_CONTROL_DPAD_RIGHT",u"@ Награда за серию",u"@ Nagroda za serię",CAS_STREAK},
    {"UI_CONTROL_DPAD_UP",u"@ Выбор серии",u"@ Wybór serii",PBA_UP},
    {"UI_CONTROL_BUTTON_CIRCLE",u"@ Пригнуться / @ Лечь",u"@ Kucnij / @ Połóż się",PBA_CIRCLE,CAS_PRONE},
    {"UI_CONTROL_BUTTON_SQUARE",u"@ Взять / @ Перезарядить",u"@ Użyj / @ Przeładuj",CAS_INTERACT,PBA_SQUARE},
    {"UI_CONTROL_BUTTON_TRIANGLE",u"@ Сменить оружие",u"@ Zmień broń",PBA_TRIANGLE},
    {"UI_CONTROL_BUTTON_X",u"@ Прыжок",u"@ Skok",PBA_CROSS},
    {"UI_CONTROL_DPAD_DOWN",u"@ Бег",u"@ Sprint",CAS_SPRINT},
    {"UI_CONTROL_TRIGGER_L",u"@ Прицел",u"@ Celowanie",PBA_L},
    {"UI_CONTROL_TRIGGER_R",u"@ Огонь",u"@ Strzał",PBA_R},
    {"UI_LOD_STANDBY_GREANDETOUCH",u"@ Граната",u"@ Granat",CAS_LETHAL},
    {"UI_LOD_STANDBY_GRENADEDESC",u"@ Тактическая",u"@ Taktyczny",CAS_TACTICAL},
    {"UI_LOD_STANDBY_TRIANGLEDESC",u"@ Сменить",u"@ Zmień",PBA_TRIANGLE},
    {"UI_TUT_BD_SPRINT", u"В настройках выберите постоянный бег<br>или бег по кнопке @", u"W opcjach wybierz stały sprint<br>lub sprint na przycisk @", CAS_SPRINT},
    {"UI_TUT_BD_BREATH", u"Для задержки дыхания удерживайте @", u"Wstrzymaj oddech, przytrzymując @", CAS_BREATH},
    {"UI_TUT_BD_MELEE", u"Ближний бой  @", u"Atak wręcz  @", CAS_KNIFE},
    {"UI_TUT_BD_GRENADE", u"Граната  @<br>Тактическое снаряжение  @", u"Granat  @<br>Sprzęt taktyczny  @", CAS_LETHAL,CAS_TACTICAL},
    {"UI_TUT_SPBD_NIGHTVISION",u"Нажмите @",u"Naciśnij @",PBA_RIGHT},
    {"UI_TUT_SPBD_MORTAR",u"Для выбора точки удерживайте @",u"Przytrzymaj @, aby wybrać miejsce",TEXT_TOUCH},
    {"UI_HUD_HINTBREATH",u"Задержать дыхание  @",u"Wstrzymaj oddech  @",CAS_BREATH},
    {"UI_HUD_MAPINSTUCTIONS",u"Удерживайте @, чтобы выбрать место",u"Przytrzymaj @, aby wybrać miejsce",TEXT_TOUCH},
    {"UI_HUD_THROWBACKGRENADE",u"@ Отбросить гранату",u"@ Odrzuć granat",CAS_THROWBACK},
    {"UI_WEAPON_SENTRYGUN_PLACE",u"@ Установить турель",u"@ Rozstaw działko",PBA_R},
    {"UI_LOADINGTIP_03",u"Бросить гранату  @    Тактическое снаряжение  @",u"Rzuć granat  @    Sprzęt taktyczny  @",CAS_LETHAL,CAS_TACTICAL},
    {"UI_LOADINGTIP_04",u"Ближний бой  @",u"Atak wręcz  @",CAS_KNIFE},
    {"UI_LOADINGTIP_05",u"Использовать награду за серию  @",u"Użyj nagrody za serię  @",CAS_STREAK},
    {"UI_LOADINGTIP_06",u"Для задержки дыхания удерживайте @",u"Wstrzymaj oddech, przytrzymując @",CAS_BREATH},
};

/* Color is a private action ID, not the current physical button. */
static const char16_t *bound_cap(int action, char16_t buf[40]) {
    /* Reserve both margins inside the run, including at a line break.
     * The cap for a long binding extends past the glyph advance. */
    const char16_t *tag=codbod_inline_wide(codbod_inline_icon(action))?
        u"<font color=\"#ac0200\">   W   </font>":u"<font color=\"#ac0200\"> W </font>";
    unsigned n=0;
    do { buf[n]=tag[n]; } while(tag[n++]);
    const unsigned code=0x40+action;
    buf[18]=u"0123456789abcdef"[code>>4];
    buf[19]=u"0123456789abcdef"[code&15];
    return buf;
}

static int bound_format(const char *key, const char16_t *src, char16_t out[TEXT_LIMIT]) {
    if (strncasecmp(key,"UI_",3)) return 0;
    static const struct { const char *suffix, *control; } standby[]={
        {"CIRCLE","UI_CONTROL_BUTTON_CIRCLE"},{"DOWN","UI_CONTROL_DPAD_DOWN"},
        {"L1","UI_CONTROL_TRIGGER_L"},{"R1","UI_CONTROL_TRIGGER_R"},
        {"SQUARE","UI_CONTROL_BUTTON_SQUARE"},{"TRIANGLE","UI_CONTROL_BUTTON_TRIANGLE"},
        {"X","UI_CONTROL_BUTTON_X"},{"LEFTSTICK","UI_CONTROL_ANALOGSTICK_L"},
        {"RIGHTSTICK","UI_CONTROL_ANALOGSTICK_R"}
    };
    if (!strncasecmp(key,"UI_LOD_STANDBY_",15))
        for (unsigned i=0;i<sizeof standby/sizeof *standby;i++)
            if (!strcasecmp(key+15,standby[i].suffix)) { key=standby[i].control; break; }
    const int tut=!strncasecmp(key,"UI_TUT_BD_",10);
    const int nav=!strncasecmp(key,"UI_NAVHELP_",11);
    const int dialog=!strncasecmp(key,"UI_DIALOG_LABEL_",16);
    if (!tut && !nav && !dialog && strncasecmp(key,"UI_CONTROL_",11) &&
        strncasecmp(key,"UI_LOD_STANDBY_",15) && strcasecmp(key,"UI_DESCRIP_TUTORIAL") &&
        strncasecmp(key,"UI_LOADINGTIP_",14) &&
        strncasecmp(key,"UI_TUT_SPBD_",12) && strncasecmp(key,"UI_HUD_",7) &&
        strcasecmp(key,"UI_PROMPT_VAULT") && strcasecmp(key,"UI_WEAPON_SENTRYGUN_PLACE")) return 0;
    int pl=1, first=-1, second=-1, footer=0;
    const char16_t *line=src;
    for (unsigned i=0;src[i];i++) {
        if (i>=TEXT_LIMIT-1) return 0;
        if (src[i]>=0x400 && src[i]<0x500) pl=0;
        if (src[i]==u'✕') footer=tut;
    }
    for (unsigned i=0;i<sizeof bound_lines/sizeof *bound_lines;i++) {
        const size_t len=strlen(bound_lines[i].key);
        if (strncasecmp(key,bound_lines[i].key,len) || (key[len] && (!tut || strcasecmp(key+len,"LITE")))) continue;
        line=pl?bound_lines[i].pl:bound_lines[i].ru;
        first=bound_lines[i].first; second=bound_lines[i].second;
        break;
    }
    const int movement=!strcasecmp(key,"UI_CONTROL_ANALOGSTICK_L") && window_kbm_active();
    if (movement) {
        line=pl?u"Ruch @@@@":u"Движение @@@@";
    }
    if (!strcasecmp(key,"UI_CONTROL_ANALOGSTICK_R") && window_kbm_active())
        { line=pl?u"Widok @":u"Обзор @"; first=TEXT_MOUSE; }
    if (second==CAS_PRONE && !window_kbm_active()) {
        line=pl?u"@ Kucnij / przytrzymaj, aby się położyć":u"@ Пригнуться / удерживать, чтобы лечь";
    }
    if (nav && (strstr(key,"TOUCH") || strstr(key,"touch"))) {
        if (window_kbm_active()) {
            line=pl?u"@ Wybierz":u"@ Выбрать";
            first=TEXT_TOUCH;
        } else {
            line=pl?u"✕ Wybierz   ○ Wstecz":u"✕ Выбрать   ○ Назад";
        }
    }
    if (line==src && !nav && !dialog && strcasecmp(key,"UI_PROMPT_VAULT")) return 0;
    const int slots[]={first,second};
    const int directions[]={CAS_DIR+2,CAS_DIR,CAS_DIR+3,CAS_DIR+1};
    unsigned n=0,slot=0;
    int changed=line!=src;
    for (;;) {
        if (!*line) {
            if (!footer) break;
            footer=0;
            line=pl?u"<br>✕ <i>KONTYNUUJ</i>":u"<br>✕ <i>ПРОДОЛЖИТЬ</i>";
        }
        const char16_t c=*line++;
        int a=-1,b=-1;
        if (c=='@') {
            if (slot>=(movement?4u:2u)) return 0;
            a=movement?directions[slot]:slots[slot];
            slot++;
        }
        if (c==u'✕') a=PBA_CROSS;
        if (c==u'○') a=PBA_CIRCLE;
        if (c==u'↕') { a=PBA_UP; b=PBA_DOWN; }
        if (c==u'↔') { a=PBA_LEFT; b=PBA_RIGHT; }
        if (a<0) {
            if (n>=TEXT_LIMIT-1) return 0;
            out[n++]=c;
            continue;
        }
        changed=1;
        for (;a>=0;a=b,b=-1) {
            char16_t buf[40];
            for (const char16_t *p=bound_cap(a,buf);*p;p++) {
                if (n>=TEXT_LIMIT-1) return 0;
                out[n++]=*p;
            }
        }
    }
    out[n]=0;
    return changed?(int)n:0;
}

#ifndef CODBOD_BOUND_TEXT_TEST
// The successful NLS lookup leaves the key at sp+0x48 and UTF-16 in r0.
// Intern immutable strings: Scaleform can retain the result after return.
extern uint32_t guest_alloc(uint32_t size,uint32_t align);
void recomp_ihook_codbod_bound_text(Cpu *c, int reg) {
    (void)reg;
    if (!c->r[0]) return;
    const char *key=(const char *)G(c->r[13]+0x48);
    char16_t line[TEXT_LIMIT];
    const int n=bound_format(key,(const char16_t *)G(c->r[0]),line);
    if (!n) return;
    const char *enable=getenv("RECOMP_CODBOD_PROMPTS");
    if (enable && strcmp(enable,"1")) return;
    static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
    static uint32_t base,used;
    enum { POOL=256*1024 };
    const uint32_t size=(n+1)*sizeof(char16_t);
    pthread_mutex_lock(&lock);
    if (!base) {
        const uint32_t addr=guest_alloc(POOL,64);
        if (addr && plat_commit_range(G(addr),POOL)) base=addr;
    }
    if (base) {
        uint32_t pos=0;
        while (pos<used) {
            uint32_t len=RD32(base+pos);
            if (len==size && !memcmp(G(base+pos+4),line,size)) break;
            pos+=4+((len+3)&~3u);
        }
        if (pos==used && used+4+((size+3)&~3u)<=POOL) {
            memcpy(G(base+pos),&size,4);
            memcpy(G(base+pos+4),line,size);
            used+=4+((size+3)&~3u);
            if (getenv("RECOMP_CODBOD_PROMPT_TRACE"))
                fprintf(stderr,"    CoD bound text: %.31s length=%d\n",key,n);
        }
        if (pos<used) c->r[0]=base+pos+4;
    }
    pthread_mutex_unlock(&lock);
}
#endif
