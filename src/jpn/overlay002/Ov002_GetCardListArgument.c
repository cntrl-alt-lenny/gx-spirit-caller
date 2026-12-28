#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "../game/ov002_duel.h"


extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
int Ov002_GetCardListArgument(Ov002Effect *self) {
    switch (self->id) {
    case 0x140b: case 0x15a3: case 0x1768: case 0x1a8d:
        return self->targets[0];
    case 0x164a: case 0x16bc: case 0x1745: case 0x1a03:
        return self->slot;
    case 0x169f:
        return Card_GetLevel(gOv002_Duel.records[self->eventCopy].id);
    case 0x17f5: case INFERNO_RECKLESS_SUMMON: case 0x19dc: case 0x19dd:
        return self->targets[1];
    case 0x179a: case 0x18c5:
        return self->copy;
    case 0x187f:
        return gOv002_Duel.records[self->eventCopy].id;
    case 0x1927:
        return self->targets[1];
    case 0x1971:
        return self->eventCopy;
    case 0x197c: {
        int v = Ov002_GetEquippedSlot(self->player, self->slot);
        return Ov002_GetSlotAttack((unsigned char)v, (unsigned char)((u16)v >> 8)) | 0x10000000;
    }
    case 0x19b6:
        if (self->event == 15) return (u16)self->value;
        break;
    case 0x19d8: {
        int v;
        if (self->targets[0] != 0) return self->targets[0];
        v = Ov002_GetEquippedSlot(self->player, self->slot);
        return Ov002_GetSlotCardId((unsigned char)v, (unsigned char)((u16)v >> 8));
    }
    case 0x1a16:
        return Card_GetLevel(gOv002_Duel.records[self->eventCopy].id);
    case 0x1a98:
        return self->targets[2];
    case 0x1b27:
        if (!self->choiceOK) return 0;
        return Card_GetLevel(gOv002_Duel.records[Ov002_GetTargetCopy(self, 0)].id);
    }
    return 0;
}
