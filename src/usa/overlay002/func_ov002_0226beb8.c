#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern int Card_GetName(int a0);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_0226bd54(int side, int kind, int index);
extern void Ov002_AiPickTarget(int side, int id, int callback);
extern void Ov002_FormatText(char *out, int format, int text);
int func_ov002_0226beb8(int side, int id) {
    unsigned short card = data_ov002_022cf08c.requestValues[1];
    unsigned int i, found;
    Ov002CardWord *slot;
    char buffer[256];
    switch(data_ov002_022cf08c.requestState) {
    case 0:
        found = 0;
        data_ov002_022cf08c.replyValues[0] = 0;
        data_ov002_022cf08c.replyValues[1] = 0;
        data_ov002_022cf08c.replyValues[2] = id;
        i = found;
        if (i < data_ov002_022cf08c.players[side&1].handCount) do {
            if (func_ov002_0226bd54(side, 0xb, i)) { found = 1; break; }
            i++;
        } while (i < data_ov002_022cf08c.players[side&1].handCount);
        if (!found) return 1;
        switch (id) {
        case 0x135b: break;
        case 0x132b: func_ov002_021ae320(side, 0x1f); break;
        case 0x137c: func_ov002_021ae320(side, 0x2e); break;
        case 0x1579: case 0x17c3: func_ov002_021ae320(side, 0x11e); break;
        case 0x16d3:
            Ov002_FormatText(buffer, 0x60, Card_GetName(card));
            func_ov002_021ae320(side, (int)buffer); break;
        case 0x15dc: case 0x1888: func_ov002_021ae320(side, 0x1f); break;
        case 0x15e8: func_ov002_021ae320(side, 0xf3); break;
        case 0x1a19: func_ov002_021ae320(side, 0x46); break;
        }
        if (data_ov002_022cd664[side] == 1) Ov002_AiPickTarget(side, id, (int)func_ov002_0226bd54);
        else func_ov002_02259204((int)func_ov002_0226bd54);
        data_ov002_022cf08c.requestState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            data_ov002_022cf08c.replyValues[0] = data_ov002_022cf08c.selectedIndex;
            slot = &data_ov002_022cf08c.players[side&1].hand[data_ov002_022cf08c.selectedIndex];
            data_ov002_022cf08c.replyValues[1] = slot->index*2 + slot->player;
            data_ov002_022cf08c.requestState++;
            return 0;
        }
        data_ov002_022cf08c.requestState--;
        return 0;
    case 2:
        Ov002_QueueShowTargetCopy(side, 0xb, data_ov002_022cf08c.replyValues[1]);
        data_ov002_022cf08c.requestState++;
        return 0;
    }
    return 1;
}
