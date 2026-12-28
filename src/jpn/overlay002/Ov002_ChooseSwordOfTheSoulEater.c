#include "../game/ov002_effect_steps.h"

enum { TARGET_CHOSEN = 10 };

extern int Card_IsToken(int id);
extern int Ov002_IsNormalMonsterInSlot(int player, int slot);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_TributeOwnSlot(int player, int slot);
extern int Ov002_ChooseEquipTarget(Ov002Effect *effect, Ov002Effect *previous);

static inline int highByte(int packed) {
    return (u8)((u16)packed >> 8);
}

/* After the equip target, tribute every other Normal Monster of the player that the effect can reach and
 * that is no token. The counter of this card keeps their number. */
int Ov002_ChooseSwordOfTheSoulEater(Ov002Effect *effect, Ov002Effect *previous) {
    int slot, count;
    int offset;
    int targetSlot;

    if (EFFECTS.choiceState != TARGET_CHOSEN) {
        if (Ov002_ChooseEquipTarget(effect, previous) != 0) {
            EFFECTS.choiceState = TARGET_CHOSEN;
        }
        return 0;
    }
    targetSlot = highByte(Ov002_GetTargetSlot(effect, 0));
    count = 0;
    for (slot = 0, offset = 0; slot <= LAST_MONSTER_SLOT; slot++, offset += sizeof(Ov002Slot)) {
        int id = ((Ov002Slot *)((char *)DUEL.players[effect->player & 1].slots + offset))->card.id;
        if (slot != targetSlot && id != 0 && Card_IsToken(id) == 0 &&
                Ov002_IsNormalMonsterInSlot(effect->player, slot) != 0 &&
                Ov002_IsSlotUnaffectedByEffect(effect, effect->player, slot) == 0) {
            Ov002_TributeOwnSlot(effect->player, slot);
            count++;
        }
    }
    Ov002_QueueSetSlotCounter(effect->player, effect->slot, count);
    return 1;
}
