#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotAttribute(int player, int slot);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_RequestAttribute(int player, int effectId, int count, int allowedAttributes);

/* The player picks a new attribute for this monster; it is kept in the slot's counter. */
int Ov002_ResolveSelectNewAttribute(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (effect->copy !=
                DUEL.players[effect->player & 1].slots[effect->slot].card.index * 2 +
                        DUEL.players[effect->player & 1].slots[effect->slot].card.player) {
            return 0;
        }
        if (DUEL.players[effect->player & 1].slots[effect->slot].active == 0) {
            return 0;
        }
        Ov002_RequestAttribute(effect->player, effect->id, 1,
                (1 << Ov002_GetSlotAttribute(effect->player, effect->slot)) ^ 0xff);
        return 0x7f;
    case 0x7f:
        Ov002_QueueSetSlotCounter(effect->player, effect->slot, DUEL.replyValues[1]);
        Ov002_QueueAddSlotEffect(
                effect->player, effect->slot, effect->id, 3, (u16)DUEL.serial);
        return 0;
    }
    return 0;
}
