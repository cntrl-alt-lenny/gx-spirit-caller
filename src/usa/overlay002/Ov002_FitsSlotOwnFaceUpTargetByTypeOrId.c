#include "../game/ov002_effect_steps.h"

extern int gOv002_Battle[];
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_IsFieldSpell(int cardId);
extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern int Ov002_IsNormalMonsterInSlot(int player, int slot);

int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(Ov002Effect *effect, int player, int slot) {
    int id = SLOT(player, slot).card.id;

    if (player != effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->id) {
    case MACHINE_DUPLICATION:
        if (Ov002_GetSlotType(player, slot) == 7) {
            if (Ov002_GetSlotAttack(player, slot) <= 500) {
                return 1;
            }
        }
        return 0;
    case STAUNCH_DEFENDER: {
        unsigned int status = SLOT(player, slot).faceUp;
        unsigned int flags = SLOT(player, slot).flags;
        if (status & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) {
            switch (Ov002_GetSlotCardId(player, slot)) {
            case THE_LEGENDARY_FISHERMAN:
                if (Ov002_IsFieldSpell(UMI) != 0) {
                    return 0;
                }
                break;
            case 0x164e:
                return 0;
            }
        }
    }
        return 1;
    case BUBBLE_SHUFFLE:
        if (SLOT(player, slot).value != 0) {
            return 0;
        }
        return Ov002_SlotMatchesCardId(player, slot, ELEMENTAL_HERO_BUBBLEMAN);
    case THE_LEAGUE_OF_UNIFORM_NOMENCLATURE:
        if (Ov002_IsNormalMonsterInSlot(player, slot) != 0) {
            return Ov002_GetSlotLevel(player, slot) <= 2;
        }
        return 0;
    case JAM_DEFENDER:
        if (Ov002_GetSlotCardId(player, slot) != REVIVAL_JAM) {
            return 0;
        }
        if (gOv002_Battle[1] == player && gOv002_Battle[8] == slot) {
            return 0;
        }
        return 1;
    case 0x143b:
        if (Ov002_GetSlotCardId(player, slot) != 0x1439) {
            return 0;
        }
        if (gOv002_Battle[1] == player && gOv002_Battle[8] == slot) {
            return 0;
        }
        return 1;
    case TAIL_SWIPE:
        if (Ov002_GetSlotType(player, slot) != 9) {
            return 0;
        }
        return Ov002_GetSlotLevel(player, slot) >= 5;
    }
    return 1;
}
