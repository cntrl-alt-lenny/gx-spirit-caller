#include "../game/ov002_effect_steps.h"
#include "game/ov002_core.h"

extern int Ov002_GetSlotDefense(int player, int slot);
extern unsigned short Ov002_FindAttachedUnion(int player, int slot, int requireActive);
extern int Card_IsArchfiend(int id);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);
extern int Card_IsEffectMonster(int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Card_IsLvMonster(int id);

int Ov002_FitsSlotFaceUpTargetByCardRule(Ov002Effect *effect, int player, int targetSlot) {
    int id;
    int type;

    id = SLOT(player, targetSlot).card.id;
    if (targetSlot >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (SLOT(player, targetSlot).faceUp == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, targetSlot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, targetSlot) != 0) {
        return 0;
    }
    type = Ov002_GetSlotType(player, targetSlot);
    switch (effect->id) {
    case 0x14b9:
        if (SLOT(player, targetSlot).card.index * 2 + SLOT(player,
                targetSlot).card.player == effect->copy) {
            return 0;
        }
        return type == 3;
    case READY_FOR_INTERCEPTING:
        return type == 15 || type == 18;
    case DRAGONS_GUNFIRE:
        return Ov002_GetSlotDefense(player, targetSlot) <= 800;
    case COMBINATION_ATTACK: {
        int result = 0;
        unsigned int flags = SLOT(player, targetSlot).flags;
        if (((flags >> 22) & 1) + ((flags >> 23) & 1)) {
            if (Ov002_FindAttachedUnion(player, targetSlot, 0) != 0xffff) {
                result = 1;
            }
        }
        return result;
    }
    case 0x1690:
        return Card_IsArchfiend(Ov002_GetSlotCardId(player, targetSlot));
    case 0x16c0: {
        int slot = effect->slot;
        int side = effect->player;
        int tag = effect->copy;
        Ov002Slot *s = &SLOT(side, slot);
        int value;
        if (COPY(s->card) != tag) {
            break;
        }
        if (SLOT(side, slot).faceUp == 0) {
            break;
        }
        value = Ov002_GetSlotAttack(player, targetSlot);
        return value > Ov002_GetSlotAttack(side, slot);
    }
    case WILD_NATURE_S_RELEASE:
        return type == 11 || type == 12;
    case 0x186a:
        return Ov002_GetSlotAttack(player, targetSlot) <= effect->targets[2] * 700;
    case ELEMENTAL_HERO_THUNDER_GIANT: {
        int slot = effect->slot;
        int side = effect->player;
        int tag = effect->copy;
        Ov002Slot *s = &SLOT(side, slot);
        int value;
        if (COPY(s->card) != tag) {
            break;
        }
        if (SLOT(side, slot).faceUp == 0) {
            break;
        }
        value = Ov002_GetSlotBaseAttack(player, targetSlot);
        return value < Ov002_GetSlotAttack(side, slot);
    }
    case 0x190e:
        return Ov002_GetSlotAttack(player, targetSlot) != 2000;
    case OJAMUSCLE:
        return Ov002_SlotMatchesCardId(player, targetSlot, OJAMA_KING);
    case CYBER_LASER_DRAGON: {
        int slot = effect->slot;
        int side = effect->player;
        int tag = effect->copy;
        Ov002Slot *s = &SLOT(side, slot);
        int value;
        int buf[11];
        if (COPY(s->card) != tag) {
            break;
        }
        if (SLOT(side, slot).faceUp == 0) {
            break;
        }
        value = Ov002_GetSlotAttack(side, slot);
        Ov002_ComputeCardStats(player, targetSlot, (Ov002CardStats *)buf);
        return buf[5] >= value || buf[6] >= value;
    }
    case 0x19f1:
        return Ov002_SlotHasAttribute(player, targetSlot, 5);
    case 0x1a6d:
        if (SLOT(player, targetSlot).card.index * 2 + SLOT(player,
                targetSlot).card.player == effect->copy) {
            return 0;
        }
        return Card_IsEffectMonster(id);
    case COMMON_SOUL:
        return Ov002_CountFreeMonsterZones(player) != 0;
    case LEVEL_DOWN:
        if (Card_IsLvMonster(id) == 0) {
            return 0;
        }
        if (effect->choiceOK == 0) {
            if (Ov002_CountListableCards(effect->player, effect->id, (unsigned short)id |
                    ((unsigned short)SLOT(player, targetSlot).card.player << 16)) == 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
