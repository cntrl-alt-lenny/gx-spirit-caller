#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotAttribute(int, int);
extern int Ov002_CountOccupiedAttachments(int player, int targetSlot);
extern int Ov002_GetSlotDefense(int, int);
extern int Card_IsOjama(int id);
extern int Ov002_SlotHasAttribute(int, int, int bit);
extern unsigned int Card_GetAttribute(int id);

int Ov002_FitsSlotFaceUpMonsterForMassDestruction(Ov002Effect *effect, int player, int slot) {
    int type;
    unsigned short id;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(effect, player, slot) != 0) {
        return 0;
    }
    if (func_ov002_021c1fa4(effect, player, slot, 0) == 0) {
        return 0;
    }
    type = Ov002_GetSlotType(player, slot);
    id = effect->id;
    switch (id) {
    case NEEDLE_CEILING:
        return 1;
    case ETERNAL_REST:
    case REALLY_ETERNAL_REST:
        return Ov002_CountOccupiedAttachments(player, slot) > 0;
    case BURST_BREATH:
        return Ov002_GetSlotDefense(player, slot) <= * (unsigned short *)((char *)effect + 8);
    case WARRIOR_ELIMINATION:
        return type == 15;
    case ACID_RAIN:
        return type == 7;
    case ERADICATING_AEROSOL:
        return type == 10;
    case BREATH_OF_LIGHT:
        return type == 6;
    case ETERNAL_DRAUGHT:
        return type == 8;
    case LAST_DAY_OF_WITCH:
        return type == 18;
    case EXILE_OF_THE_WICKED:
        return type == 3;
    case TRIBE_INFECTING_VIRUS:
        return type == effect->targets[0];
    case OJAMUSCLE:
        if (Card_IsOjama(Ov002_GetSlotCardId(player, slot)) != 0) {
            if ((unsigned short)((unsigned char)player | ((unsigned char)slot <<
                    8)) != Ov002_GetTargetSlot(effect, 0)) {
                return 1;
            }
        }
        return 0;
    case WEED_OUT:
        if (SLOT(player, slot).value != 0) {
            return 0;
        }
        return Ov002_GetSlotLevel(player, slot) == 3;
    case 0x197d:
        return Ov002_SlotHasAttribute(player, slot, effect->targets[0]);
    case 0x1b45:
    case 0x1b46:
    case 0x1b47:
    case 0x1b48:
    case 0x1b49:
    case 0x1b4a: {
        int value = Ov002_GetSlotAttribute(player, slot);
        return value != Card_GetAttribute(id);
    }
    }
    return 0;
}
