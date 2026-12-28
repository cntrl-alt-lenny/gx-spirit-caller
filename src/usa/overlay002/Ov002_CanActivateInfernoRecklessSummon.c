#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Card_IsToken(int id);
extern int Ov002_GetSlotAttack(int player, int slot);

/* Only one Special Summon may be in the group. Its copy must still be face up. */
int Ov002_CanActivateInfernoRecklessSummon(Ov002Effect *effect, Ov002Effect *previous) {
    u32 i, count;
    int eventCount;
    int player, slot, id;
    Ov002SummonEvent *summon = (Ov002SummonEvent *)&effect->value;

    if (Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0) == 0) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }

    eventCount = EFFECTS.eventCount;
    count = 0;
    for (i = 0; i < eventCount; i++) {
        if (EFFECTS.events[i] == EVENT_SPECIAL_SUMMON) {
            count++;
        }
    }
    if (count != 1) {
        return 0;
    }
    if (effect->event == EVENT_SPECIAL_SUMMON) {
        player = summon->player;
        slot = summon->slot;
        id = Ov002_GetSlotCardId(player, slot);
        if (player != effect->player) {
            return 0;
        }
        if (!summon->faceUp) {
            return 0;
        }
        if (SLOT(player, slot).faceUp == 0) {
            return 0;
        }
        if (summon->copy != COPY(SLOT(player, slot).card)) {
            return 0;
        }
        if (Card_IsToken(id) != 0) {
            return 0;
        }
        if (Ov002_GetSlotAttack(player, slot) > 1500) {
            return 0;
        }

        effect->targets[1] = id;
        if (DUEL.players[effect->player & 1].deckCount == 0) {
            int filter = Ov002_GetCardListArgument(effect);
            if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
