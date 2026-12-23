#include "../game/ov002_duel.h"

extern char data_ov002_022ce870[];

extern char data_ov002_022cd314[];
extern int func_ov002_021b9dec(int, int);
extern void func_ov002_021b204c(int, int, int);
extern int func_ov002_021bbe70(int);
extern void func_ov002_021c9aa0(int, int, int, int);
extern void func_ov002_021b1e40(int, int, int, int, int);
extern int func_ov002_021babc8(int, int, int);
extern int func_ov002_021be1f8(int, int, int);
void func_ov002_021cac10(void) {
    int player;
    int i;
    Ov002Slot *s;
    int other;
    int j;
    Ov002Player *base;
    char *p;
    int mask;
    int saved;
    player = (*(unsigned short *)data_ov002_022ce870 & 0x8000) ? 1 : 0;
    base = &data_ov002_022cf08c.players[player & 1];
    p = (char *)base;
    for (i=0; i<=4; i++, p+=20) {
        *(unsigned int *)(p+0x40) &= ~0x400000;
        *(unsigned int *)(p+0x40) &= ~0x800000;
        switch (func_ov002_021b9dec(player,i)) {
        case 0x186c: case 0x18a6: case 0x19c1: case 0x1a4e:
            func_ov002_021b204c(*(unsigned short *)(p+0x3a), (unsigned short)func_ov002_021b9dec(player,i),1);
            break;
        }
    }
    other=1-player;
    func_ov002_021b204c(data_ov002_022cf08c.players[other&1].slots[11].chain,0x1571,1);
    if (func_ov002_021bbe70(other)>=2) {
        s=data_ov002_022cf08c.players[other&1].slots;
        for (j=0;j<=4;j++,s++) {
            if(s->card.id) {
                func_ov002_021c9aa0(other,j,0x19,1);
                func_ov002_021b1e40(other,0xb,1,0x197d,0);
            }
        }
    }
    if (func_ov002_021bbe70(other)!=0) {
        saved=data_ov002_022cf08c.phase;
        data_ov002_022cf08c.phase=3;
        mask=0;
        for(j=0,p=(char *)base;j<=4;j++,p+=20) {
            if(func_ov002_021babc8(player,j,0x1a79)!=0 && *(unsigned short *)(p+0x36)==0) {
                if(func_ov002_021be1f8(player,j,1)!=0) mask |= 1<<j;
            }
        }
        for(j=0,p=(char *)base;j<=4;j++,p+=20) {
            if(mask & (1<<j)) *(int *)(p+0x3c)=1;
        }
        data_ov002_022cf08c.phase=saved;
    }
    *(int *)(data_ov002_022cd314+0x28)=0;
    *(int *)(data_ov002_022ce870+0x80c)=0;
}
