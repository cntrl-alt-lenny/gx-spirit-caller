#include "../game/ov002_duel.h"

struct F021f4a4c_Self {
    unsigned short pad0;
    struct { unsigned short bit0:1; unsigned short rest:15; } f2;
    int pad4;
    unsigned short masks[2];
    unsigned short count;
};
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3a4(int x);
extern int func_ov002_021dea94(int arg0, int arg1);
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern int func_ov002_021f495c(struct F021f4a4c_Self *self, int unused1);
extern int func_ov002_022576f4(void *self);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
int func_ov002_021f9888(struct F021f4a4c_Self *self, int arg) {
    int side, first, second;
    Ov002Player *player;
    Ov002CardWord *card;
    switch (data_ov002_022ce1a8.step) {
    case 0:
        self->masks[1]=0;
        self->masks[0]=0;
        self->count=0;
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        func_ov002_021ae320(self->f2.bit0, 0x12);
        data_ov002_022cf08c.dialogResult=1;
        data_ov002_022ce1a8.step++;
        return 0;
    case 2: case 5:
        if (data_ov002_022cf08c.dialogResult == 0) {
            data_ov002_022ce1a8.step=7;
            return 0;
        }
        func_ov002_02259274(self->f2.bit0,1,(int)func_ov002_021e7494);
        data_ov002_022ce1a8.step++;
        return 0;
    case 3: case 6:
        if (func_ov002_0225930c()) {
            side=data_ov002_022cf08c.selectedPlayer;
            first=data_ov002_022cf08c.selectedArea;
            second=data_ov002_022cf08c.selectedIndex;
            player=&data_ov002_022cf08c.players[side & 1];
            self->masks[side] |= 1 << (first+second);
            card=&player->slots[first+second].card;
            func_ov002_0229acd0(0x28,side,first+second,card->index*2+card->player);
            self->count++;
            data_ov002_022ce1a8.step++;
            return 0;
        } else {
            data_ov002_022ce1a8.step-=2;
            return 0;
        }
    case 4:
        if (self->count >= func_ov002_022576f4(self)) {
            data_ov002_022ce1a8.step=7;
            return 0;
        }
        if (data_ov002_022cd664[self->f2.bit0] == 1) {
            data_ov002_022cf08c.dialogResult=0;
        } else {
            func_ov002_021ae3a4(0x138);
        }
        data_ov002_022ce1a8.step++;
        return 0;
    case 7:
        func_ov002_021dea94(self->f2.bit0,self->masks[0] | self->masks[1]<<16);
        func_ov002_021f495c(self,arg);
        return 1;
    }
    return 0;
}
