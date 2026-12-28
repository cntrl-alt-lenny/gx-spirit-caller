#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotDefense(int player, int slot);
extern int Card_GetAttack(int id);
extern int Card_IsFusion(int id);
extern int Card_IsRitualMonster(int id);

int Ov002_FitsSlotDestroyFaceUpTargetByRule(Ov002Effect *effect, int player, int targetSlot) {
    int id;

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
    if (Ov002_CanEffectDestroySlot(effect, player, targetSlot, 0) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, targetSlot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case DRAGON_SEEKER:
        return Ov002_GetSlotType(player, targetSlot) == 1;
    case 0x14c5: {
        int side = effect->player;
        int slot = effect->slot;
        int tag = effect->copy;
        Ov002Slot *s = &SLOT(side, slot);
        int value;
        if (tag != COPY(s->card)) {
            value = Card_GetAttack(DUEL.records[tag].id);
        } else {
            value = Ov002_GetSlotAttack(side, slot);
        }
        return Ov002_GetSlotDefense(player, targetSlot) <= value;
    }
    case 0x1b63:
        return Card_IsFusion(id);
    case 0x1b64:
        return Card_IsRitualMonster(id);
    }
    return 1;
}
