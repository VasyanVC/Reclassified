/* Run against both extracted game.nlu files. Never edit the original data. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CODBOD_BOUND_TEXT_TEST
static int keyboard=1;
int window_kbm_active(void) {return keyboard;}
#include "../../packs/PCSB00232/codbod_bound_text.h"
PromptIcon window_codbod_movement_icon(int d) {return (PromptIcon){PROMPT_KEY,{"ADWS"[d]}};}
PromptIcon window_codbod_target_trigger(void) {return (PromptIcon){PROMPT_SHOULDER,"RT"};}
PromptIcon window_codbod_bound_icon(int a) {
    if (a==CAS_SPRINT) return keyboard?(PromptIcon){PROMPT_KEY,"K"}:(PromptIcon){0};
    if (a==PBA_DOWN) return (PromptIcon){PROMPT_STICK,"L3"};
    if (a==PBA_CROSS) return keyboard?(PromptIcon){PROMPT_KEY,"J"}:(PromptIcon){PROMPT_FACE,"B"};
    return (PromptIcon){PROMPT_KEY,"F"};
}
static int has(const char16_t *s,const char16_t *p) {
    for (;*s;s++) {
        unsigned i=0;
        while(p[i] && p[i]==s[i]) i++;
        if (!p[i]) return 1;
    }
    return 0;
}
int main(int argc,char **argv) {
    char16_t out[TEXT_LIMIT];
    assert(argc>1);
    for (int j=1;j<argc;j++) {
        FILE *f=fopen(argv[j],"rb");
        assert(f);
        char16_t *text=calloc(262145,sizeof *text);
        assert(text && fread(text,2,262144,f)>0 && *text==0xfeff);
        fclose(f);
        int changed=0,atlas=0;
        for(char16_t *p=text+1;*p;) {
            char16_t *row=p;
            while(*p && *p!=10 && *p!=13) p++;
            while(*p==10 || *p==13) *p++=0;
            char key[64]={0};
            int k=0;
            while(*row && *row!=' ' && k<63) key[k++]=(char)*row++;
            if (*row!=' ') continue;
            row++;
            const int match=bound_format(key,row,out);
            if (has(row,u"□")) { assert(!match); atlas++; continue; }
            for(char16_t *r=row;*r;r++)
                if (*r>8400 && *r!=0x2122) assert(match);
            if (!match) continue;
            changed++;
            assert(has(out,u"<font color=\"#ac02") && has(out,u"</font>"));
            assert(!has(out,u"[") && !has(out,u"]"));
            for(char16_t *r=out;*r;r++) assert(*r<=8400);
            if (!strcmp(key,"UI_TUT_BD_SPRINT")) {
                assert(has(out,u"#ac025d") && has(out,u"#ac0240"));
                assert(codbod_inline_icon(CAS_SPRINT).label[0]=='K');
                assert(codbod_inline_icon(PBA_CROSS).label[0]=='J');
                keyboard=0;
                assert(bound_format(key,row,out) && has(out,u"#ac025d") && has(out,u"#ac0240"));
                assert(codbod_inline_icon(CAS_SPRINT).style==PROMPT_STICK);
                assert(codbod_inline_icon(PBA_CROSS).label[0]=='B');
                keyboard=1;
            }
        }
        free(text);
        printf("%s: %d bound lines, %d atlas lines\n",argv[j],changed,atlas);
        assert(changed>=35 && atlas==72);
    }
}

