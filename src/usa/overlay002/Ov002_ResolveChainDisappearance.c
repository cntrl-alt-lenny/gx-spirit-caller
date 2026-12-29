#include "../game/ov002_chain.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue_moves.h"

extern int Card_HasSameName(int first, int second);
extern int Card_IsToken(int id);
extern int Card_IsFusion(int id);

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
                Ov002_QueueRemoveFromPlayByNameInDecks(other, id, 1, other != effect->player ? 1 : 0);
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
