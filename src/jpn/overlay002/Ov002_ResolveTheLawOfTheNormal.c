#include "../game/ov002_effect_steps.h"

extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_GetFittingSlots(void *effect);

/* Discard the player's hand and then the opponent's, one card a call. Then request destruction of
 * all slots that do not fit Ov002_FitsSlotTheLawOfTheNormal, except this card's own slot. */
int Ov002_ResolveTheLawOfTheNormal(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int player = effect->player;

        if (DUEL.players[player & 1].handCount == 0) {
            return 0x7f;
        }
        Ov002_DiscardHandCard(player, 0, 0);
        return RESOLVE_BEGIN;
    }
    case 0x7f: {
        int opponent = 1 - effect->player;

        if (DUEL.players[opponent & 1].handCount == 0) {
            return 0x7e;
        }
        Ov002_DiscardHandCard(opponent, 0, 1);
        return 0x7f;
    }
    case 0x7e: {
        /* The plain ~ gives other code. */
        int slotMask = Ov002_GetFittingSlots(effect) ^ 0xffffffff;

        Ov002_DestroySlots(effect, slotMask ^ (1 << (effect->player * 16 + effect->slot)));
        return 0;
    }
    default:
        return 0;
    }
}
