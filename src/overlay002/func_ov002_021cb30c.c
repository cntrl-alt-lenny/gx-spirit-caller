#include "game/ov002_duel.h"

typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u16 a,b,c; char pad[0x806]; int active,state; } State;
extern State data_ov002_022ce950;

extern Ov002Slot data_ov002_022cd4b8[];
extern int data_ov002_022cd3f4;
typedef struct { int value; char pad[0x34]; } Status;
extern Status data_ov002_022cd454[];

extern void func_ov002_021b1e80(int a0,int a1);
extern int func_ov002_0229ade0(int a,int b,int c,int d);
extern int func_ov002_0229cd70(int a,int b,int c);
extern void *func_ov002_0229cd5c(void *dst, int size);
void func_ov002_021cb30c(void) {
    int player = (data_ov002_022ce950.a & 0x8000) ? 1 : 0;
    int index = data_ov002_022ce950.b;
    int dest = data_ov002_022ce950.c;
    Loc from,to;
    switch(data_ov002_022ce950.state) {
    case 0:
        from.player = (u16)player;
        from.kind = 0;
        from.index = (u16)index;
        from.b15 = data_ov002_022cf16c.players[player & 1].slots[index].value;
        from.b14 = data_ov002_022cf16c.players[player & 1].slots[index].active;
        to.player = (u16)player;
        to.kind = (u16)index;
        to.index = 0xff;
        to.b15 = from.b15;
        to.b14 = from.b14;
        func_ov002_0229ade0(0x18,(u16)(data_ov002_022cf16c.players[player & 1].slots[index].card.index*2+data_ov002_022cf16c.players[player & 1].slots[index].card.player)|0x60000,*(u16 *)&from,*(u16 *)&to);
        data_ov002_022ce950.state++;
        break;
    case 1:
        func_ov002_021b1e80(player,index);
        func_ov002_0229cd70((int)&data_ov002_022cd4b8[dest],(int)&data_ov002_022cf16c.players[player & 1].slots[index],0x14);
        data_ov002_022cd4b8[dest].card.used = data_ov002_022cd454[data_ov002_022cd3f4 ^ dest].value > 0 ? 1:0;
        func_ov002_0229cd5c(&data_ov002_022cf16c.players[player & 1].slots[index],0x14);
        data_ov002_022cf16c.leavingSlots &= ~(1 << (index + (player << 4)));
        data_ov002_022ce950.active = 0;
        break;
    }
}
