#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short field:5; unsigned short rest:10; unsigned short pad:1; unsigned short pad2:5; unsigned short tag:9; unsigned short rest2:1; unsigned short extra[3]; unsigned short count; } Card;

extern int func_ov002_021c1e10(Card *, int, int);
extern int func_ov002_021c1d64(Card *, int, int);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GetSlotDefense(int, int);
extern int func_ov002_021b38e4(int, int, int);
extern int Ov002_GetSlotCardId(int, int);
extern int Card_IsArchfiend(int);
extern int Ov002_GetSlotAttack(int, int);
extern int Ov002_GetSlotBaseAttack(int, int);
extern int Ov002_SlotMatchesCardId(int, int, int);
extern void Ov002_ComputeCardStats(int, int, int *);
extern int Ov002_SlotHasAttribute(int, int, int);
extern int Card_IsEffectMonster(int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Card_IsLvMonster(int);
extern int Ov002_CountListableCards(void *, int, int);
int func_ov002_021e8edc(Card *self, int player, int idx) {
    int id;
    int kind;
    id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (idx >= 5) return 0;
    if (id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    kind = Ov002_GetSlotType(player, idx);
    switch (self->id) {
    case 0x14b9:
        if (data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[idx].card.player == self->tag) return 0;
        return kind == 3;
    case 0x14d3: return kind == 15 || kind == 18;
    case 0x14e0: return Ov002_GetSlotDefense(player, idx) <= 800;
    case 0x15e4: {
        int result = 0;
        unsigned int flags = data_ov002_022cf08c.players[player & 1].slots[idx].flags;
        if (((flags >> 22) & 1) + ((flags >> 23) & 1)) {
            if (func_ov002_021b38e4(player, idx, 0) != 0xffff) result = 1;
        }
        return result;
    }
    case 0x1690: return Card_IsArchfiend(Ov002_GetSlotCardId(player, idx));
    case 0x16c0: {
        int slot = self->field;
        int side = self->side;
        int tag = self->tag;
        Ov002Slot *s = &data_ov002_022cf08c.players[side & 1].slots[slot];
        int value;
        if (s->card.index * 2 + s->card.player != tag) break;
        if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) break;
        value = Ov002_GetSlotAttack(player, idx);
        return value > Ov002_GetSlotAttack(side, slot);
    }
    case 0x16ce: return kind == 11 || kind == 12;
    case 0x186a: return Ov002_GetSlotAttack(player, idx) <= self->count * 700;
    case 0x18c9: {
        int slot = self->field;
        int side = self->side;
        int tag = self->tag;
        Ov002Slot *s = &data_ov002_022cf08c.players[side & 1].slots[slot];
        int value;
        if (s->card.index * 2 + s->card.player != tag) break;
        if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) break;
        value = Ov002_GetSlotBaseAttack(player, idx);
        return value < Ov002_GetSlotAttack(side, slot);
    }
    case 0x190e: return Ov002_GetSlotAttack(player, idx) != 2000;
    case 0x1945: return Ov002_SlotMatchesCardId(player, idx, 0x17ee);
    case 0x19a9: {
        int slot = self->field;
        int side = self->side;
        int tag = self->tag;
        Ov002Slot *s = &data_ov002_022cf08c.players[side & 1].slots[slot];
        int value;
        int buf[11];
        if (s->card.index * 2 + s->card.player != tag) break;
        if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) break;
        value = Ov002_GetSlotAttack(side, slot);
        Ov002_ComputeCardStats(player, idx, buf);
        return buf[5] >= value || buf[6] >= value;
    }
    case 0x19f1: return Ov002_SlotHasAttribute(player, idx, 5);
    case 0x1a6d:
        if (data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[idx].card.player == self->tag) return 0;
        return Card_IsEffectMonster(id);
    case 0x1a7c: return Ov002_CountFreeMonsterZones(player) != 0;
    case 0x1afb:
        if (Card_IsLvMonster(id) == 0) return 0;
        if (self->pad == 0) {
            if (Ov002_CountListableCards((void *)self->side, self->id, (unsigned short)id | ((unsigned short)data_ov002_022cf08c.players[player & 1].slots[idx].card.player << 16)) == 0) return 0;
        }
        return 1;
    }
    return 0;
}
