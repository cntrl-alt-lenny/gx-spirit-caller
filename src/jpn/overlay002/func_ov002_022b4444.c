#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 attr; u16 tile, pad; } Sprite;
extern char gSharedState[], data_ov002_022d008c[], gOv002_DuelSpriteOamManager[];
extern int gOv002_DuelInfo[];
extern int rand(void);
typedef struct { int value; } Player;
typedef struct {
    int head[2], phase, side, fields[3], progress, rest[11];
    Player players[2];
    int timer, mode;
} State;
void Ov002_DrawPortraitsAndTurn(State *p) {
    Sprite s, extra;
    int i, x, pos, cursor, n;
    void *queue;
    s.attr = 0xc0002000;
    s.tile = 0x400;
    for (i=0;i<2;i++) {
        if (i == (gOv002_DuelInfo[1]^1)) {
            x=(4-p->phase)*16+0xcf;
            s.tile=(s.tile&~0x3ff)|0xa0;
        } else {
            int enabled;
            x=1-((4-p->phase)<<4);
            s.tile=(s.tile&~0x3ff)|0x20;
            enabled=1;
            if (*(int *)(gSharedState+0xb88)!=1 && *(int *)(gSharedState+0xb88)!=2) enabled=0;
            if (enabled) {
                extra.attr=0x40002001 | ((x&511)<<16);
                extra.tile=0x19c;
                NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&extra,1);
            }
        }
        if (p->timer>128 && p->players[i].value!=0 && (p->mode==1 || (unsigned int)p->mode==2)) x+=rand()%5-2;
        s.attr=((x&511)<<16)|((s.attr&0xfe00ff00)|1);
        NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&s,1);
    }
    if (p->side<0) return;
    if ((p->progress>128)^(p->side==(gOv002_DuelInfo[1]^1))) {
        int a=p->progress-128;
        if (a<0) a=-a;
        { int b=(4-p->phase)*16+0xce; pos=b+(64-a/2); }
        s.tile=(s.tile&~0x3ff)|0xa0;
    } else {
        int a=p->progress-128;
        if (a<0) a=-a;
        pos=-(((4-p->phase)<<4)+(64-a/2));
        s.tile=(s.tile&~0x3ff)|0x20;
    }
    cursor=pos;
    n=*(unsigned int *)(data_ov002_022d008c+0xcf0)+1;
    if ((unsigned int)n>=99) n=99;
    s.attr=0x2000;
    s.tile=0x400;
    cursor-=15;
    if (n!=0) {
    queue=gOv002_DuelSpriteOamManager;
    do {
        int t=0x2400+(n%10)*64;
        s.attr=(((cursor+40)&511)<<16)|((s.attr&0xfe00ff00)|0x2a);
        s.tile=(s.tile&~0x3ff)|(t/32);
        NNS_G2dEntryOamManagerOam(queue,&s,1);
        cursor-=7;
        n/=10;
    } while(n!=0);
    }
    s.attr=(s.attr&0x3fff3fff)|0xc0004000;
    s.tile=(s.tile&~0xf000)|0xf000;
    s.attr &= ~0xc00;
    s.attr &= ~0x2000;
    s.tile &= ~0x3ff;
    s.attr=(s.attr&0xfe00ff00)|0x12|((pos&511)<<16);
    NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&s,1);
    s.attr=(s.attr&0xfe00ff00)|((pos&511)<<16);
    NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&s,1);
    if ((p->progress>128)^(p->side==gOv002_DuelInfo[1])) {
        *(u16 *)0x050003fe=0x7a6e;
        *(u16 *)0x050003fc=0x69c9;
    } else {
        *(u16 *)0x050003fe=0x459e;
        *(u16 *)0x050003fc=0x3519;
    }
}
