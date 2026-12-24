#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

typedef struct { u16 id; u16 bit0:1; u16 padbits:13; u16 bit14:1; u16 bit15:1; u16 pad[2]; u16 value; } Obj;
struct Global { char pad[0x5a8]; int state; };
struct Card { u32 id:13; u32 bit13:1; u32 pad:8; u32 slot:8; u32 rest:2; };
extern struct Global data_ov002_022ce288;


extern int data_ov002_022cd744[];

extern void func_ov002_021ae400(int a,int b);
extern void Ov002_QueueSetHandOpen(int self_thing,int arg1);
extern void func_ov002_022592b8(int arg);
extern void func_ov002_0226b094(int arg0,int arg1);
extern int func_ov002_0226eb5c(int,int,int,int);
extern int func_ov002_02271a78(int arg0,int arg1,int arg2);
extern void func_ov002_02290c9c(int arg);
int Ov002_ResolveMausoleumOfTheEmperor(Obj *p) {

    struct Card *card;
    int offset;
    int side = p->bit0 ^ p->bit14;
    switch(data_ov002_022ce288.state) {
    case 0x80: {
        u32 i;



        if (p->value == 0) return 0;
        offset = side & 1;
        i = 0;
        if (i < data_ov002_022cf16c.players[offset].handCount) {


            do {
                if (func_ov002_0226eb5c(side, data_ov002_022cf16c.players[side & 1].hand[i].player + (data_ov002_022cf16c.players[side & 1].hand[i].index << 1), 1, p->value)) {
                    func_ov002_021ae400(side,0x27);
                    return 0x7f;
                }
                i++;

            } while (i < data_ov002_022cf16c.players[side & 1].handCount);
        }
        Ov002_QueueSetHandOpen(side,1);
        return 0x78;
    }
    case 0x7f:
        data_ov002_022cd300.option = p->value;
        if (data_ov002_022cd744[side] == 1) func_ov002_02290c9c(side);
        else func_ov002_022592b8(6);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf16c.selectionDone == 0) return 0x80;
        if (data_ov002_022cf16c.selectedAction != 4 && data_ov002_022cf16c.selectedAction != 6) return 0x7f;
        func_ov002_02271a78(data_ov002_022cf16c.selectedAction == 4 ? 1 : 0,0,p->value+1);
        return 0x7d;
    case 0x7d:
        return data_ov002_022cd300.flag3 ? 0x7f : 0;
    case 0x78:
        func_ov002_0226b094(1-side,p->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(side,0);
        return 0;
    }
    return 0;
}
