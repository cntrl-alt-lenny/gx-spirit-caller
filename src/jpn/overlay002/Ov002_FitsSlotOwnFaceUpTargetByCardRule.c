#include "../game/ov002_effect_steps.h"

extern int Card_IsToken(int id);
extern int Card_IsUnion(int id);
extern int Card_IsArchfiend(int id);
extern int Card_IsNinja(int id);
extern int Card_IsElementalHero(int id);
extern int Card_IsAncientGear(int id);
extern int Ov002_IsNormalMonsterInSlot(int player, int slot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);
extern int Ov002_PassesDirectAttackRestrictions(int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FitsSlotOwnFaceUpTargetByCardRule(Ov002Effect *effect, int player, int slot) {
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
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case MAKIU:
        if (Ov002_SlotMatchesCardId(player, slot, SUMMONED_SKULL) != 0) {
            return 1;
        }
        if (Ov002_GetSlotType(player, slot) == 0x13) {
            return 1;
        }
        break;
    case GRADIUS_OPTION:
        return Ov002_SlotMatchesCardId(player, slot, GRADIUS);
    case FORMATION_UNION:
        return Card_IsUnion(id);
    case DIFFUSION_WAVE_MOTION:
        if (Ov002_GetSlotType(player, slot) == 0x12 && Ov002_GetSlotLevel(player, slot) >= 7 &&
                Ov002_PassesAttackRestrictions(player, slot, 1) != 0) {
            return 1;
        }
        return 0;
    case 0x169b:
        return Ov002_SlotMatchesCardId(player, slot, 0x1691);
    case BATTLE_SCARRED:
        return Card_IsArchfiend(Ov002_GetSlotCardId(player, slot));
    case WEAPON_CHANGE: {
        int type = Ov002_GetSlotType(player, slot);
        switch (type) {
        case 7:
        case 15:
            return 1;
        }
        return 0;
    }
    case ORDER_TO_CHARGE:
        if (Ov002_IsNormalMonsterInSlot(player, slot) != 0 && Card_IsToken(id) == 0 &&
                Ov002_CanTribute(player, player, slot) != 0) {
            return 1;
        }
        return 0;
    case ORDER_TO_SMASH:
        if (Ov002_IsNormalMonsterInSlot(player, slot) != 0 && Ov002_GetSlotLevel(player,
                slot) <= 2 && Card_IsToken(id) == 0 && Ov002_CanTribute(player, player,
                slot) != 0) {
            return 1;
        }
        return 0;
    case INFERNO_FIRE_BLAST:
        return Ov002_SlotMatchesCardId(player, slot, RED_EYES_B_DRAGON);
    case NINJITSU_ART_OF_DECOY:
        return Card_IsNinja(Ov002_GetSlotCardId(player, slot));
    case MAGICIANS_UNITE:
        if (SLOT(player, slot).value != 0) {
            return 0;
        }
        return Ov002_GetSlotType(player, slot) == 0x12;
    case BEAST_SOUL_SWAP:
        return Ov002_GetSlotType(player, slot) == 0xb;
    case UNION_ATTACK: {
        int i;
        for (i = 0; i <= 4; i++) {
            if (i == slot) {
                continue;
            }
            if (SLOT(player, i).card.id != 0 && SLOT(player, i).faceUp != 0 && SLOT(player,
                    i).value == 0) {
                return 1;
            }
        }
        return 0;
    }
    case OVERPOWERING_EYE:
        if (Ov002_PassesDirectAttackRestrictions(player, slot) == 0) {
            return 0;
        }
        if (effect->choiceOK) {
            return 1;
        }
        if (Ov002_GetSlotType(player, slot) == 2 && Ov002_GetSlotAttack(player, slot) <= 2000) {
            return 1;
        }
        return 0;
    case DOUBLE_ATTACK:
        return Ov002_GetSlotLevel(player, slot) < effect->targets[2];
    case FEATHER_SHOT:
        return Ov002_SlotMatchesCardId(player, slot, ELEMENTAL_HERO_AVIAN);
    case HERO_HEART:
        return Card_IsElementalHero(Ov002_GetSlotCardId(player, slot));
    case NEXT_TO_BE_LOST:
        return Card_IsToken(id) == 0;
    case 0x1a32:
        return Ov002_SlotMatchesCardId(player, slot, 0x1a1c);
    case ANCIENT_GEAR_EXPLOSIVE:
        return Card_IsAncientGear(Ov002_GetSlotCardId(player, slot));
    }
    return 0;
}
