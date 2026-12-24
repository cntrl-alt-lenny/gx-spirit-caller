#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;

extern int gOv002_Battle[];
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_IsFieldSpell(int a);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int Ov002_IsNormalMonsterInSlot(int arg0, int arg1);
int func_ov002_021f26c4(Card *card, int side, int slot) {
    int id = data_ov002_022cf08c.players[side & 1].slots[slot].card.id;
    if (side != card->side) return 0;
    if (slot >= 5) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) return 0;
    if (id == 0) return 0;
    if (func_ov002_021c1e10(card, side, slot) == 0) return 0;
    switch (card->id) {
    case 0x157a:
        if (Ov002_GetSlotType(side, slot) == 7) {
            if (Ov002_GetSlotAttack(side, slot) <= 500) return 1;
        }
        return 0;
    case 0x1669:
        {
            unsigned int status = data_ov002_022cf08c.players[side & 1].slots[slot].active;
            unsigned int flags = data_ov002_022cf08c.players[side & 1].slots[slot].flags;
            if (status & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                switch (Ov002_GetSlotCardId(side, slot)) {
                case 0x13cd:
                    if (Ov002_IsFieldSpell(0x10f4) != 0) return 0;
                    break;
                case 0x164e: return 0;
                }
            }
        }
        return 1;
    case 0x1908:
        if (data_ov002_022cf08c.players[side & 1].slots[slot].value != 0) return 0;
        return Ov002_SlotMatchesCardId(side, slot, 0x18f9);
    case 0x1978:
        if (Ov002_IsNormalMonsterInSlot(side, slot) != 0) return Ov002_GetSlotLevel(side, slot) <= 2;
        return 0;
    case 0x1402:
        if (Ov002_GetSlotCardId(side, slot) != 0x13c7) return 0;
        if (gOv002_Battle[1] == side && gOv002_Battle[8] == slot) return 0;
        return 1;
    case 0x143b:
        if (Ov002_GetSlotCardId(side, slot) != 0x1439) return 0;
        if (gOv002_Battle[1] == side && gOv002_Battle[8] == slot) return 0;
        return 1;
    case 0x1aa6:
        if (Ov002_GetSlotType(side, slot) != 9) return 0;
        return Ov002_GetSlotLevel(side, slot) >= 5;
    }
    return 1;
}
