#include "../game/ov002_chain.h"

extern int Ov002_GetFittingSlots(void *effect);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);
extern int Card_HasSameName(int first, int second);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, Ov002CardWord *card, int flags);
extern void Ov002_QueueRemoveFromPlayByDeckId(int player, int cardId, int all, int opposing);
extern int Card_IsToken(int id);
extern int Card_IsFusion(int id);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_QueueDeckShuffle(int player);

/* Removes the fitting cards from play, and all cards of the same names in the other player's hand,
 * Deck and Fusion Deck. */
int Ov002_ResolveChainDisappearance(Ov002Effect *effect) {
    int slot, i;
    int handIndex;
    int shuffle = 0;
    int other = 1 - effect->player;
    int mask = Ov002_GetFittingSlots(effect);
    Ov002Player *otherState;

    Ov002_BeginEventGroup();
    Ov002_RemoveSlotsFromPlay(effect, mask, 0);
    otherState = &DUEL.players[other & 1];
    for (i = 0; i < 2; i++) {
        int player = DUEL.turnPlayer ^ i;
        int bit = player * 16;
        Ov002Slot *entry = DUEL.players[player & 1].slots;

        for (slot = 0; slot <= FIELD_SLOT; bit++, entry++, slot++) {
            if (mask & (1 << bit)) {
                int id = entry->card.id;

                for (handIndex = otherState->handCount - 1; handIndex >= 0; handIndex--) {
                    if (Card_HasSameName(otherState->hand[handIndex].id, id)) {
                        void *card = Ov002_GetCardWord(other, HAND, handIndex);

                        Ov002_QueueRemoveFromPlayByHandCopy(other, card,
                                other != effect->player ? 1 : 0);
                    }
                }
                Ov002_QueueRemoveFromPlayByDeckId(other, id, 1, other != effect->player ? 1 : 0);
                if (Card_IsToken(id) == 0) {
                    if (Card_IsFusion(id) == 0) {
                        shuffle = 1;
                    }
                }
            }
        }
    }
    Ov002_EndEventGroup();
    if (shuffle) {
        Ov002_QueueWait(15);
        Ov002_QueueDeckShuffle(other);
    }
    return 0;
}
