#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Obj {
    u16 id;
    u16 side:1, rest:15;
    u16 pad:2, skip:1, rest4:13;
};
struct Node { unsigned int id:13, flag:1, pad:8, sub:8, rest:2; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, void *card, int flag);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
int Ov002_ResolveLightforceSword(struct Obj *p) {
    struct Node *node;
    unsigned char kind;
    if (p->skip) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf08c.players[(1 - p->side) & 1].handCount == 0) return 0;
        Ov002_RequestRandomHandChoice(1 - p->side, 0);
        return 0x7f;
    case 0x7f:
        node = Ov002_GetCardWord(1 - p->side, HAND, data_ov002_022cf08c.replyValues[0]);
        kind = (data_ov002_022cf08c.turnPlayer == p->side) + 6;
        Ov002_AddPlayerEffect((1 - p->side), p->id, (u16)((kind << 4) | 1), (u16)(node->sub * 2 + node->flag));
        Ov002_QueueRemoveFromPlayByHandCopy(1 - p->side, node, 0x81);
        return 0;
    }
    return 0;
}
