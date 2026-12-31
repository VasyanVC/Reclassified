#include <assert.h>
#include <stdio.h>
static unsigned events[256];
static void codbod_combat_event(unsigned char type, unsigned n) { events[type]+=n; }
#include "../../packs/PCSB00232/codbod_movement_stats.h"

int main(void) {
    for (unsigned hz=30; hz<=60; hz+=30) {
        CodbodMotion m={0};
        unsigned frame=0;
        for (int i=0;i<256;i++) events[i]=0;
        for (int i=0;i<=24;i++) {
            for (int camera=0;camera<2;camera++)
                codbod_sample_motion(&m,1,1,frame,hz,i/8.f,0,0,i>8?50:40,1,0);
            frame++;
        }
        assert(events['1']==1 && events['2']==2 && events['3']==1);
        assert(!codbod_accept_step(&m,2,frame));
        assert(codbod_accept_step(&m,1,frame));
        assert(!codbod_accept_step(&m,1,frame));
        for (int i=0;i<24;i++) {
            codbod_sample_motion(&m,1,1,frame++,hz,3,0,i<11?i*0.09f:0,40,0,i!=5);
        }
        assert(events['4']==1);
        codbod_sample_motion(&m,1,1,frame++,hz,3,0,0,40,0,0);
        for (int i=0;i<20;i++)
            codbod_sample_motion(&m,1,1,frame++,hz,3,0,0,40,1,1);
        codbod_sample_motion(&m,1,1,frame++,hz,50,5,3,40,1,1);
        codbod_sample_motion(&m,1,2,frame++,hz,50,5,3,50,1,1);
        assert(events['1']==1 && events['2']==2 && events['3']==1 && events['4']==1);
    }
    puts("PASS 30/60 Hz movement, duplicate view, held jump, wall, teleport and respawn");
}
