#include "../game/ov002_duel.h"

typedef struct { u16 value; u16 player:1; u16 rest:15; } Arg;
extern u32 data_ov002_022ce1a8[];

extern int gOv002_Battle[];
extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern void Ov002_ShowOpponentSelection(int player, const char *selection);
extern int Ov002_ReturnSlotToHand(int a, int b, int c);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern const char *Ov002_GetEffectOptionMessage(int id, int index);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
int Ov002_ResolveOrdealOfATraveler(Arg *p) {
    switch(data_ov002_022ce1a8[0x16a]) {
    case 0x80:
        if (data_ov002_022cf08c.players[p->player & 1].handCount == 0) return 0;
        Ov002_RequestRandomHandChoice(p->player, 0);
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8[0x16b] = data_ov002_022cf08c.replyValues[0];
        Ov002_RequestCardPromptWithValue(1-p->player, p->value, data_ov002_022cf08c.replyValues[0]);
        return 0x7e;
    case 0x7e:
        Ov002_ShowOpponentSelection(p->player,Ov002_GetEffectOptionMessage(p->value,data_ov002_022cf08c.replyValues[0]));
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
