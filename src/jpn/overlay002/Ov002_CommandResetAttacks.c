#include "../game/ov002_duel.h"

extern char data_ov002_022ce870[];

extern char gOv002_Battle[];
extern int Ov002_GetSlotCardId(int, int);
extern void func_ov002_021b204c(int, int, int);
extern int Ov002_CountMonsters(int);
extern void Ov002_WriteSlotFlag(int, int, int, int);
extern void func_ov002_021b1e40(int, int, int, int, int);
extern int Ov002_IsCardActiveAt(int, int, int);
extern int func_ov002_021be1f8(int, int, int);
void Ov002_CommandResetAttacks(void) {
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
        switch (Ov002_GetSlotCardId(player,i)) {
        case 0x186c: case 0x18a6: case 0x19c1: case 0x1a4e:
            func_ov002_021b204c(*(unsigned short *)(p+0x3a), (unsigned short)Ov002_GetSlotCardId(player,i),1);
            break;
        }
    }
    other=1-player;
    func_ov002_021b204c(data_ov002_022cf08c.players[other&1].slots[11].chain,0x1571,1);
    if (Ov002_CountMonsters(other)>=2) {
        s=data_ov002_022cf08c.players[other&1].slots;
        for (j=0;j<=4;j++,s++) {
            if(s->card.id) {
                Ov002_WriteSlotFlag(other,j,0x19,1);
                func_ov002_021b1e40(other,0xb,1,0x197d,0);
            }
        }
    }
    if (Ov002_CountMonsters(other)!=0) {
        saved=data_ov002_022cf08c.phase;
        data_ov002_022cf08c.phase=3;
        mask=0;
        for(j=0,p=(char *)base;j<=4;j++,p+=20) {
            if(Ov002_IsCardActiveAt(player,j,0x1a79)!=0 && *(unsigned short *)(p+0x36)==0) {
                if(func_ov002_021be1f8(player,j,1)!=0) mask |= 1<<j;
            }
        }
        for(j=0,p=(char *)base;j<=4;j++,p+=20) {
            if(mask & (1<<j)) *(int *)(p+0x3c)=1;
        }
        data_ov002_022cf08c.phase=saved;
    }
    *(int *)(gOv002_Battle+0x28)=0;
    *(int *)(data_ov002_022ce870+0x80c)=0;
}
