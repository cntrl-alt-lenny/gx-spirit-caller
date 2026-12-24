#include "../game/ov002_duel.h"

union Event { u32 value; struct { u32 slot:9; u32 player:1; u32 flag:1; u32 flip:1; u32 kind:4; u32 rest:16; } b; };

extern unsigned int Card_GetType(int id);
extern int Card_IsFusion(int unused0);
extern int Ov002_IsCardActiveAt(int a0,int a1,int a2);
extern void Ov002_QueueCommand(u16 a0,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueCardActivation(int arg0,int arg1,int idx);
extern void Ov002_AddPlayerEffect(int player,int a,int b,int c);
extern void Ov002_QueueSetSlotFlag(int a,int b,int c,int d);
extern int func_ov002_021e2fc4(int a,int b,int c);
extern void func_ov002_02244efc(int a,u32 b);
void Ov002_QueueMoveCopyDeckToGrave(int arg0,int idx,int arg2) {
    int player;
    int id;
    id = data_ov002_022cf08c.records[idx].id;
    player = idx & 1;
    union Event event;

    int kind = Card_IsFusion(id) ? 12 : 13;
    event.b.flip = arg0 ^ arg2;
    event.b.player = arg0;
    event.b.kind = 14;
    event.b.slot = idx;
    event.b.flag = 0;

    Ov002_QueueCommand(0x3f, (u16)((arg0 & 1) | ((kind & 31) << 1) | ((idx & 1023) << 6)), (player & 1) | 0x5c, arg2 ? 1 : 0);
    switch (id) {
    case 0x14a5:
        Ov002_QueueCardActivation(player,14,idx);
    case 0x16f9:
        Ov002_AddPlayerEffect(player,(u16)id,1,(u16)idx);
        break;
    case 0x106d: case 0x1653: case 0x1655:
        if (!arg2) break;
    case 0x1185: case 0x12a2: case 0x1309: case 0x13e3: case 0x1687: case 0x16f5: case 0x17c5: case 0x19fe:
        func_ov002_021e2fc4(((player << 31) & 0x80000000) | 0x4e0000 | 0x38000000 | (u16)id,(u16)idx,event.value);
        break;
    }
    if (Card_GetType(id) == 9) {
        int i;
        for (i=0;i<=4;i++) {
            if (Ov002_IsCardActiveAt(player,i,0x1a8d)) Ov002_QueueSetSlotFlag(player,i,5,1);
        }
    }
    func_ov002_02244efc(0x1c,event.value);
}
