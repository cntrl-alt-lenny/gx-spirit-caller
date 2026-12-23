#include "../game/ov002_duel.h"

extern int func_ov002_021b3dec(int, int, int);
extern int func_ov002_021b3ef8(int, int, int, int);
extern void func_ov002_021df5e4(int, int);
extern void func_ov002_021d7880(int side, int, int);
extern int func_ov002_021deb3c(int, int, int, unsigned short);
extern void func_ov002_021d5a90(int, int, int, int);
int func_ov002_022644cc(int arg) {
    int i, j, side;
    for (i=0; i<2; i++) {
        side = arg ^ i;
        if (func_ov002_021b3dec(side, 11, 0x1379)) {
            for (j=data_ov002_022cf08c.players[side & 1].handCount-1; j>=0; j--) {
                Ov002CardWord *c = &data_ov002_022cf08c.players[side & 1].hand[j];
                if (func_ov002_021b3ef8(side, 11, 0x1379, c->index*2+c->player)) {
                    func_ov002_021df5e4(side, 0x1379);
                    func_ov002_021d7880(side, j, 0);
                }
            }
            {
            for(j=5;j<=10;j++) {

                if(data_ov002_022cf08c.players[side & 1].slots[j].card.id && data_ov002_022cf08c.players[side & 1].slots[j].active==0) {
                    if(func_ov002_021b3ef8(side,11,0x1379,data_ov002_022cf08c.players[side & 1].slots[j].card.index*2+data_ov002_022cf08c.players[side & 1].slots[j].card.player)) {
                        func_ov002_021df5e4(side,0x1379);
                        func_ov002_021deb3c(side,j,0,0x1379);
                    }
                }
            }
            }
            func_ov002_021d5a90(side,11,0x1379,1);
            return 0;
        }
    }
    return 1;
}
