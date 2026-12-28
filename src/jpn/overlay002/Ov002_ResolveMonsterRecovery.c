#include "../game/ov002_effect_steps.h"

extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_DrawCards(int player, int count);

/* Two chain fields that other effects use for other things keep these between the steps. */
#define DRAW_COUNT EFFECTS.targetIndex
#define SHUFFLE_OTHER_DECK EFFECTS.dieAttempt

/* Returns the target to the Deck (a Fusion Monster to the Extra Deck) and then the hand, one card
 * per step. After the shuffle the player draws as many cards as were in the hand. The other Deck
 * is shuffled too if a card in the hand belonged to the other player. */
int Ov002_ResolveMonsterRecovery(Ov002Effect *effect) {
    int target;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            target = Ov002_GetTargetSlot(effect, 0);
            if (!Ov002_ReturnSlotToDeck(effect, (u8)target, (u8)((u16)target >> 8))) {
                return 0;
            }
            DRAW_COUNT = DUEL.players[effect->player & 1].handCount;
            SHUFFLE_OTHER_DECK = 0;
            return 0x7f;
        }
        return 0;
    case 0x7f:
        if (DUEL.players[effect->player & 1].handCount) {
            if (effect->player != DUEL.players[effect->player & 1].hand[0].player) {
                SHUFFLE_OTHER_DECK = 1;
            }
            Ov002_QueueMoveCopyHandToDeck(effect->player, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(effect->player);
        if (SHUFFLE_OTHER_DECK) {
            Ov002_QueueDeckShuffle(1 - effect->player);
        }
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(effect->player, DRAW_COUNT);
        return 0x7c;
    default:
        return 0;
    }
}
