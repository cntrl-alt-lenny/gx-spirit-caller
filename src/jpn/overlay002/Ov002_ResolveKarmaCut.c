#include "../game/ov002_effect_steps.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

/* Removes the target from play, then every card of that name in the other player's graveyard.
 * targets[2] keeps the id of the removed card for that search. */
int Ov002_ResolveKarmaCut(Ov002Effect *effect) {
    int step = EFFECTS.resolveResult;

    switch (step) {
    case RESOLVE_BEGIN: {
        int target, player, slot;

        if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
            goto done;
        }
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
            goto done;
        }
        if (Ov002_RemoveSlotFromPlay(effect, player, slot, 0) == 0) {
            goto done;
        }
        effect->targets[2] = DUEL.players[player & 1].slots[slot].card.id;
        return 0x7f;
done:
        return 0;
    }
    case 0x7f: {
        int player = effect->player;
        int other = 1 - player;

        if (Ov002_CanRemoveFromGrave(player, other) == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        return 0x7e;
    }
    case 0x7e: {
        int index = Ov002_FindLastInGraveById(1 - effect->player, effect->targets[2]);
        int other;

        if (index < 0) {
            return 0x7d;
        }
        other = 1 - effect->player;
        Ov002_QueueRemoveFromPlayByGraveCopy(other, &DUEL.players[other & 1].grave[index], 1);
        return 0x7e;
    }
    case 0x7d:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
