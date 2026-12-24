#include "../game/ov002_duel.h"

typedef struct { u16 value; u16 player:1; u16 rest:15; } Arg;
extern u32 data_ov002_022ce1a8[];

extern int gOv002_Battle[];
extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int x);
extern void func_ov002_021ae350(int a, const char *src);
extern int Ov002_ReturnSlotToHand(int a, int b, int c);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern const char *func_ov002_021f4170(int a, int b);
extern void func_ov002_0226ae88(int arg0, int arg1);
extern void func_ov002_0226afc0(int arg0, int arg1, int arg2);
int Ov002_ResolveOrdealOfATraveler(Arg *p) {
    switch(data_ov002_022ce1a8[0x16a]) {
    case 0x80:
        if (data_ov002_022cf08c.players[p->player & 1].handCount == 0) return 0;
        func_ov002_0226ae88(p->player, 0);
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8[0x16b] = data_ov002_022cf08c.replyValues[0];
        func_ov002_0226afc0(1-p->player, p->value, data_ov002_022cf08c.replyValues[0]);
        return 0x7e;
    case 0x7e:
        func_ov002_021ae350(p->player,func_ov002_021f4170(p->value,data_ov002_022cf08c.replyValues[0]));
        return 0x7d;
    case 0x7d: {
        int id, ok;
        Ov002_QueueShowHandCard(p->player, data_ov002_022cf08c.players[p->player & 1].hand[data_ov002_022ce1a8[0x16b]].index * 2 + data_ov002_022cf08c.players[p->player & 1].hand[data_ov002_022ce1a8[0x16b]].player);
        id = data_ov002_022cf08c.players[p->player & 1].hand[data_ov002_022ce1a8[0x16b]].id;
        ok = 0;
        switch(data_ov002_022cf08c.replyValues[0]) {
        case 0: ok = Card_IsMonster(id); break;
        case 1: ok = Card_GetType(id) == 0x16; break;
        case 2: ok = Card_GetType(id) == 0x17; break;
        }
        if (!ok) Ov002_ReturnSlotToHand((int)p, gOv002_Battle[0],gOv002_Battle[7]);
        return 0;
    }
    }
    return 0;
}
