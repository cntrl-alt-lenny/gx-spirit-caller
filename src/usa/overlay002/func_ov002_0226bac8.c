#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern unsigned int Ov002_Random(unsigned int x);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_0226b9e0(int a, int b);
extern int func_ov002_0226ba08(int arg0, int arg1, int idx);
extern int func_ov002_0226ba68(int arg0, int arg1, int arg2);
extern void Ov002_AiPickTarget(int side, int id, int callback);
int func_ov002_0226bac8(int side, int id, int flag) {
    int callback = (int)func_ov002_0226b9e0;
    int other;
    Ov002CardWord *slot;
    switch (id) {
    case 0x1509: callback = (int)func_ov002_0226ba08; break;
    case 0x14ab: case 0x1546: case 0x1a70: callback = (int)func_ov002_0226ba68; break;
    }
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        if (data_ov002_022cf08c.players[(1-side)&1].handCount == 0) data_ov002_022cf08c.replyValues[0] = 0xffff;
        func_ov002_021ae320(side, 0xf4);
        data_ov002_022cf08c.requestState++;
        return 0;
    case 1:
        if (flag) Ov002_QueueSetHandOpen(1-side, 1);
        data_ov002_022cf08c.requestState++;
        return 0;
    case 2:
        if (data_ov002_022cd664[side] == 1) {
            if (flag) Ov002_AiPickTarget(side, id, callback);
            else {
                other = 1-side;
                Ov002_QueueCommand((other ? 0x8000 : 0) | 0x53, 0, 0, 0);
                data_ov002_022cf08c.replyValues[0] = Ov002_Random(data_ov002_022cf08c.players[other&1].handCount);
                data_ov002_022cf08c.requestState = 4;
                return 0;
            }
        } else func_ov002_02259204(callback);
        data_ov002_022cf08c.requestState++;
        return 0;
    case 3:
        if (!Ov002_IsTargetPicked()) { data_ov002_022cf08c.requestState = 0; return 0; }
        data_ov002_022cf08c.replyValues[0] = data_ov002_022cf08c.selectedIndex;
        data_ov002_022cf08c.requestState++;
        return 0;
    case 4:
        other = 1-side;
        slot = &data_ov002_022cf08c.players[other&1].hand[data_ov002_022cf08c.replyValues[0]];
        Ov002_QueueShowTargetCopy(other, 0xb, slot->index*2+slot->player);
        data_ov002_022cf08c.requestState++;
        return 0;
    case 5:
        if (flag) Ov002_QueueSetHandOpen(1-side, 0);
        data_ov002_022cf08c.requestState++;
        return 0;
    }
    return 1;
}
