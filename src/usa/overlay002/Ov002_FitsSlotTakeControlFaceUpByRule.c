#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsSlotTakeControlTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Card_IsUnion(int id);

int Ov002_FitsSlotTakeControlFaceUpByRule(Ov002Effect *effect, int player, int targetSlot) {
    int slotOffset, type;
    char *row;

    if (Ov002_FitsSlotTakeControlTarget(effect, player, targetSlot) == 0) {
        return 0;
    }
    slotOffset = targetSlot * (int)sizeof(Ov002Slot);
    if (SLOT(player, targetSlot).faceUp == 0) {
        return 0;
    }
    type = Ov002_GetSlotType(player, targetSlot);
    switch (effect->id) {
    case ELECTROMAGNETIC_BAGWORM:
        return type == 7;
    case 0x14cd:
        return type == 3;
    case 0x14ce:
        return type == 1;
    case 0x15d8: {
        row = (char *)&DUEL.players[player & 1];
        row += slotOffset;
        return Card_IsUnion(((Ov002Player *)row)->slots[0].card.id);
    }
    case 0x1ad6:
        return Ov002_GetSlotLevel(player, targetSlot) <= 3;
    case 0x1ad7:
        return Ov002_GetSlotLevel(player, targetSlot) <= 5;
    case 0x1b41:
        return type == 7 || type == 1;
    case 0x1b42:
        return type == 15 || type == 18;
    case 0x1b43:
        return type == 3 || type == 2;
    }
    return 1;
}
