#include "../game/ov002_duel.h"

struct Event { char pad[0x488]; int flag; };

extern struct Event data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern void func_ov002_021ae320(int,int);
extern int func_ov002_021b3dec(int,int,int);
extern int func_ov002_021b3ffc(int,int,int,int);
extern int func_ov002_021b40c4(int,int,int);
extern int func_ov002_021babc8(int,int,int);
extern int func_ov002_021bad9c(int,int,int);
extern void func_ov002_021d46ac(u16,u16,u16,u16);
extern int func_ov002_021d5b60(int,int,int,int);
extern void func_ov002_021d7880(void *,int,int);
extern void func_ov002_021df5e4(int,int);
extern int func_ov002_021e05f4(int,int,int);
extern void func_ov002_021e267c(int,int,int,int);
/* Original calls omit the unused parameter in these definitions. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern void func_ov002_021e2c30(int,int,int);
extern int func_ov002_021e2fc4(int,int,int);
extern void func_ov002_02244efc(int,u32);
extern void func_ov002_022591d0(int);
extern int func_ov002_022627fc(int);
int func_ov002_022628ac(void) {
    int player = data_ov002_022cf08c.turnPlayer;
    u32 flags = data_ov002_022cf08c.players[player & 1].slots[11].flags;
    int special = (flags >> 24) & 1;
    int blocked;
    int j;
    Ov002Player *base;
    u32 sign;
    if ((flags & 1) || special) blocked=1; else blocked=0;
    switch (data_ov002_022cf08c.stepState) {
    case 0:
        j = blocked | func_ov002_021b3dec(player,11,0x14ff);
        if (j | func_ov002_021b3dec(player,11,0x1548)) {
            if (data_ov002_022cd664[player] == 1 && func_ov002_022627fc(player))
                func_ov002_021d46ac((u16)((player ? 0x8000 : 0) | 0x23),5,0,0);
            else if (special)
                func_ov002_021ae320(player,0x132);
            else
                func_ov002_021ae320(player,0x133);
            func_ov002_021e2c30(player,0,0);
            return 1;
        }
        func_ov002_021d46ac((u16)((player ? 0x8000 : 0) | 0xc),0,0,0);
        func_ov002_021d46ac((u16)((player ? 0x8000 : 0) | 0x28),13,0,0);
        data_ov002_022cf08c.stepState++;
        return 0;
    case 1: {
        int other, j, i;
        if (data_ov002_022cf08c.players[player & 1].handCount == 0 && func_ov002_021bad9c(player,0x1911,-1))
            func_ov002_021e267c(player,0x1911,1,0);
        for (i=0;i<2;i++) {
            other = player ^ (i == 0 ? 1 : 0);
            if (func_ov002_021b3dec(other,11,0x1504)) {
                func_ov002_021df5e4(1-other,0x1504);
                func_ov002_021e2a4c();
                for (j=data_ov002_022cf08c.players[other & 1].handCount-1;j>=0;j--)
                    func_ov002_021d7880(other,j,1);
                func_ov002_021e2b6c();
            }
        }
        data_ov002_022cf08c.stepState++;
        return 0;
    }
    case 2:
        j=func_ov002_021b40c4(player,11,0x14fd);
        if (j>=0) {
            func_ov002_021e2fc4((((u32)player << 31) & 0x80000000) | 0x025014fd,(u16)j,0);
            func_ov002_021d5b60(player,11,0x14fd,j);
            return 0;
        }
        if (func_ov002_021b3ffc(player,11,0x1885,0)) {
            func_ov002_021df5e4(1-player,0x1885);
            data_ov002_022cf08c.stepState=7;
            return 0;
        }
        data_ov002_022cf08c.stepState++;
    case 3: {
        int j;
        Ov002Slot *card, *card2;
        Ov002CardWord *card3;
        u32 packed;
        int i;
        if (data_ov002_022cf08c.players[player & 1].deckCount) {
            base=&data_ov002_022cf08c.players[player & 1];
            sign=((u32)player << 31) & 0x80000000;
            for(j=0,card=base->slots;j<=4;j++,card++) {
                if(func_ov002_021babc8(player,j,0x14c4))
                    func_ov002_021e2fc4(sign | 0x200000 | (((u32)j<<16)&0x1f0000) | 0x14c4,(u16)(card->card.index*2+card->card.player),0);
            }
            for(i=0,card2=base->slots;i<=4;i++,card2++) {
                if(func_ov002_021babc8(player,i,0x1a97))
                    func_ov002_021e2fc4(sign | 0x200000 | (((u32)i<<16)&0x1f0000) | 0x1a97,(u16)(card2->card.index*2+card2->card.player),0);
            }
            blocked=data_ov002_022cf08c.players[player & 1].graveCount-1;
            if (blocked>=0) {
            card3=&base->grave[blocked];
            sign |= 0x004e1984;
            do {
                if(card3->id==0x1984)
                    func_ov002_021e2fc4(sign,(u16)(card3->index*2+card3->player),0);
            card3--;
            } while (--blocked>=0);
            }
        }
        data_ov002_022cf08c.stepState++;
        return 0;
    }
    case 4:
        if(func_ov002_021b3dec(player,11,0x14c4)) data_ov002_022cf08c.stepState+=3;
        else if(data_ov002_022cd664[player]==1) data_ov002_022cf08c.stepState+=2;
        else { func_ov002_022591d0(1); data_ov002_022cf08c.stepState++; }
        return 0;
    case 5:
        if(data_ov002_022cf08c.selectionDone) {
            if(data_ov002_022cf08c.selectedAction==12) { data_ov002_022cf08c.stepState++; return 0; }
            data_ov002_022cf08c.actionRunning=1;
            data_ov002_022cf08c.stepState--;
            return 0;
        }
        data_ov002_022cf08c.stepState--;
        return 0;
    case 6:
        func_ov002_021e05f4(player,1,0);
        data_ov002_022cf08c.stepState++;
        return 0;
    case 7:
        func_ov002_02244efc(1,0);
        data_ov002_022ce1a8.flag=0;
        data_ov002_022cf08c.stepState++;
        return 0;
    case 8:
        if(data_ov002_022ce1a8.flag) { data_ov002_022cf08c.stepState--; return 0; }
        data_ov002_022cf08c.stepState++;
        return 0;
    }
    return 1;
}
