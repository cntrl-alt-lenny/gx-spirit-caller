#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern int Ov002_QueueDrawCards(int player, int count, int reason);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* The other player draws three cards. Effects under this card's id on that player then hold the
 * copies to discard: one is discarded, and its effect cleared, at each call. */
int Ov002_ResolveHirosShadowScout(Ov002Effect *effect) {
    int copy, handIndex, marked;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_QueueDrawCards(1 - effect->player, 3, effect->id);
        return 0x7f;
    case 0x7f:
        marked = Ov002_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, effect->id);
        if (!marked) {
            return 0;
        }
        Ov002_BeginEventGroup();
        return 0x7e;
    case 0x7e:
        copy = Ov002_GetSlotEffectValue(1 - effect->player, PLAYER_EFFECTS, effect->id);
        handIndex = Ov002_FindInHand(1 - effect->player, copy);
        if (copy > 0 && handIndex >= 0) {
            Ov002_DiscardHandCard(1 - effect->player, handIndex, 1);
            Ov002_QueueUpdateEffectNodeToClear(1 - effect->player, PLAYER_EFFECTS, effect->id,
                    copy);
            return 0x7e;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
