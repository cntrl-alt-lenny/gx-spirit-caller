#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Slot {
    unsigned id : 13;
    unsigned lo : 1;
    unsigned mid : 8;
    unsigned hi : 8;
    unsigned rest : 2;
};
struct State { char pad[0x48c]; struct Context *context; };
struct Context { char pad[0xc]; unsigned short value; };

extern struct State data_ov002_022ce1a8;
extern int Card_IsMonster(int id);
extern unsigned int Card_GetType(int id);
extern int func_ov002_021c37e4(int side, int copy);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForBeastSoulSwap(int player, int unused, int idx) {
    int stride = 0x868;
    Ov002Player *base = data_ov002_022cf08c.players;
    int side = player & 1;
    unsigned int offset = side * stride;
    struct Slot *slots;
    offset += (u32)base;
    slots = (struct Slot *)(offset + 0x120);
    int id = slots[idx].id;
    if (Card_IsMonster(id) == 0) return;
    if (Card_GetType(id) != 11) return;
    if (func_ov002_021c37e4(player, slots[idx].hi * 2 + slots[idx].lo) != data_ov002_022ce1a8.context->value) return;
    if (func_ov002_021ca360(player, id) == 0) return;
    Ov002_AddToCardList(player, HAND, idx);
}
