#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short owner:1;
    unsigned short pad:5;
    unsigned short kind:6;
    unsigned short pad2:4;
    unsigned short pad3:6;
    unsigned short target:9;
    unsigned short pad4:1;
} Card;

extern int Ov002_CanTribute(int, int, int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_IsZoneUsable(int, int);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
/* This caller passes the integer owner flag in r0. */
extern int Ov002_CountListableCards(int, int, int);
extern int Ov002_SlotMatchesCardId(int, int, int);
extern int Ov002_SlotHasAttribute(int, int, int);
extern unsigned int Card_GetAttribute(int);
int func_ov002_021ec430(Card *p, int player, int idx) {
    unsigned int id;
    unsigned int kind;
    int v;
    kind = p->kind;
    id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (kind == 0x23) return 1;
    if (id == 0) return 0;
    if (Ov002_CanTribute(p->owner, player, idx) == 0) return 0;
    if (p->owner != player) {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    }
    if (Ov002_CountFreeMonsterZones(p->owner) == 0) {
        if (p->owner != player) return 0;
        if (Ov002_IsZoneUsable(player, idx) == 0) return 0;
    }
    switch (p->id) {
    case 0x13fc: return Ov002_GetSlotType(player, idx) == 10;
    case 0x140b:
    case 0x15a3:
        v = Ov002_GetSlotLevel(player, idx);
        if (v == 0) return 0;
        return Ov002_CountListableCards(p->owner, p->id, v) != 0;
    case 0x1713: return Ov002_SlotMatchesCardId(player, idx, 0xfc9);
    case 0x1715: return Ov002_GetSlotType(player, idx) == 20;
    case 0x187e: return Ov002_SlotMatchesCardId(player, idx, 0x13c3);
    case 0x1927: return Ov002_SlotHasAttribute(player, idx, 5);
    case 0x19b1:
    case 0x19b5: return Ov002_SlotMatchesCardId(player, idx, 0x18f6);
    case 0x1a2b:
    case 0x1a2c:
    case 0x1a2d:
    case 0x1a2e:
        if (data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[idx].card.player == p->target) return 0;
        return Ov002_SlotHasAttribute(player, idx, Card_GetAttribute(p->id));
    }
    return 1;
}
