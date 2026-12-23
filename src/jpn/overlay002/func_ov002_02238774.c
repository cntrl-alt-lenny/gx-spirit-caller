#include "../game/ov002_selection.h"

typedef struct { u16 id; u16 bit0:1; u16 padbits:13; u16 bit14:1; u16 bit15:1; u16 pad[2]; u16 value; } Obj;
struct Global { char pad[0x5a8]; int state; };
struct Card { u32 id:13; u32 bit13:1; u32 pad:8; u32 slot:8; u32 rest:2; };
struct State { char pad[12]; u32 count; char pad2[272]; struct Card cards[1]; };
struct Big { char pad[0xd50]; int active; char pad2[16]; int kind; };
extern struct Global data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern int data_ov002_022cd664[];
extern struct Big data_ov002_022d008c;
extern void func_ov002_021ae320(int a,int b);
extern int func_ov002_021e26d0(int self_thing,int arg1);
extern void func_ov002_022591d0(int arg);
extern void func_ov002_0226afa4(int arg0,int arg1);
extern int func_ov002_0226ea6c(int,int,int,int);
extern int func_ov002_02271988(int arg0,int arg1,int arg2);
extern void func_ov002_02290b8c(int arg);
int func_ov002_02238774(Obj *p) {

    struct State *state;
    struct Card *card;
    int offset;
    int side = p->bit0 ^ p->bit14;
    switch(data_ov002_022ce1a8.state) {
    case 0x80: {
        u32 i;



        if (p->value == 0) return 0;
        offset = side & 1;
        i = 0;
        if (i < *(u32 *)(data_ov002_022cf098+offset * 0x868)) {


            do {
                if (func_ov002_0226ea6c(side, ((struct State *)(data_ov002_022cf08c+(side & 1) * 0x868))->cards[i].bit13 + (((struct State *)(data_ov002_022cf08c+(side & 1) * 0x868))->cards[i].slot << 1), 1, p->value)) {
                    func_ov002_021ae320(side,0x27);
                    return 0x7f;
                }
                i++;

            } while (i < ((struct State *)(data_ov002_022cf08c+(side & 1) * 0x868))->count);
        }
        func_ov002_021e26d0(side,1);
        return 0x78;
    }
    case 0x7f:
        data_ov002_022cd220.option = p->value;
        if (data_ov002_022cd664[side] == 1) func_ov002_02290b8c(side);
        else func_ov002_022591d0(6);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022d008c.active == 0) return 0x80;
        if (data_ov002_022d008c.kind != 4 && data_ov002_022d008c.kind != 6) return 0x7f;
        func_ov002_02271988(data_ov002_022d008c.kind == 4 ? 1 : 0,0,p->value+1);
        return 0x7d;
    case 0x7d:
        return data_ov002_022cd220.flag3 ? 0x7f : 0;
    case 0x78:
        func_ov002_0226afa4(1-side,p->id);
        return 0x77;
    case 0x77:
        func_ov002_021e26d0(side,0);
        return 0;
    }
    return 0;
}










